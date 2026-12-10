/* nearmiss: 3 off (2 off with 7 pad locals) on the LTCG route, 0x198 bytes; blocker: operand order of
 * `lwzx r23,r27,r10` (words.first[i]) and `add r8,r31,r8` (third entry add). Tried pads 0-7, helper forms,
 * statement orders, 900 s random search. Context: --include ts4_event_alloc_88181240
 * --include ts4_loop_get_u32_off8_8861DDB0 --context flags(/Ob1):src/xbox360/q5s_cont_r6_event_alloc.cpp
 * --context src/xbox360/cx11_core_b.c --context flags(/Ob1):src/xbox360/fk2_004.c --context src/xbox360/pp1_pool_primer.c */
/* Movement key tracker: post one event per pending key and clear the lists (Swing_DLL.xex 0x88683E10,
 * 0x198 bytes). For every pending key (+0x14 vector) and every 16-byte entry of the definition's
 * self-relative table (+0x30 -> +0x150, count at +0x154) with that key, allocates a 0x40ec437f event on the
 * queue (+0) carrying the entry's target, argument and value plus the key's parallel word (+0x20 vector),
 * and posts it. Both vectors are then cleared (end collapsed onto begin). */
typedef unsigned int u32;
typedef struct Q5f1cKeyPay { u32 name; u32 target; u32 word; int zero; int arg; float value; } Q5f1cKeyPay;
typedef struct Q5f1cKeyRec { u32 name; u32 size; Q5f1cKeyPay *pay; } Q5f1cKeyRec;
typedef struct Q5f1cKeyPair { int first; int second; } Q5f1cKeyPair;
typedef struct Q5f1cKeyEntry { u32 key; u32 target; int arg; float value; } Q5f1cKeyEntry;
typedef struct Q5f1cKeyTable { int rel; u32 count; } Q5f1cKeyTable;
typedef struct Q5f1cKeyDef { char pad0[0x150]; Q5f1cKeyTable table; } Q5f1cKeyDef;
typedef struct Q5f1cKeyVec { u32 *first; u32 *last; u32 *end; } Q5f1cKeyVec;
typedef struct Q5f1cKeyTracker {
    void *queue;
    char pad4[0x10];
    Q5f1cKeyVec keys;
    Q5f1cKeyVec words;
    char pad2c[4];
    Q5f1cKeyDef *def;
} Q5f1cKeyTracker;
extern Q5f1cKeyRec *ts4_event_alloc_88181240(void *q, u32 name, Q5f1cKeyPair extra);
extern void ts4_loop_get_u32_off8_8861DDB0(void *q, Q5f1cKeyRec *e);
extern void *fn_88562DC0(void *dst, void *src, u32 n);

static __inline Q5f1cKeyEntry *q5f1c_key_entry(Q5f1cKeyTable *t, u32 i)
{
    return (Q5f1cKeyEntry *)((char *)t + t->rel) + i;
}
static __inline u32 q5f1c_key_count(Q5f1cKeyVec *v) { return (u32)(v->last - v->first); }
static __inline u32 *q5f1c_key_copy(u32 *first, u32 *last, u32 *dest)
{
    if (first == last) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (u32 *)fn_88562DC0(dest, first, n);
        return (u32 *)((char *)dest + n);
    }
}

void ts4_move_flush_key_events_88683E10(Q5f1cKeyTracker *s)
{
    Q5f1cKeyVec *keys = &s->keys;
    u32 i, j;
    for (i = 0; i < q5f1c_key_count(keys); ++i) {
        for (j = 0; j < s->def->table.count; ++j) {
            if (q5f1c_key_entry(&s->def->table, j)->key == keys->first[i]) {
                u32 word = s->words.first[i];
                Q5f1cKeyPair z;
                Q5f1cKeyRec *e;
                Q5f1cKeyPay *p;
                float *vp;
                float value;
                int arg;
                u32 target;
                z.first = 0;
                z.second = 0;
                value = q5f1c_key_entry(&s->def->table, j)->value;
                arg = q5f1c_key_entry(&s->def->table, j)->arg;
                target = q5f1c_key_entry(&s->def->table, j)->target;
                e = ts4_event_alloc_88181240(s->queue, 0x40ec437f, z);
                p = e->pay;
                vp = &p->value;
                p->name = 0x40ec437f;
                p->target = target;
                *vp = value;
                p->word = word;
                p->zero = 0;
                p->arg = arg;
                ts4_loop_get_u32_off8_8861DDB0(s->queue, e);
            }
        }
    }
    keys->last = q5f1c_key_copy(keys->last, keys->last, keys->first);
    {
        Q5f1cKeyVec *words = &s->words;
        words->last = q5f1c_key_copy(words->last, words->last, words->first);
    }
}
