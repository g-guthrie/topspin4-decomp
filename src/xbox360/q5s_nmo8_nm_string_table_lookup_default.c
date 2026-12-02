/* Swing_DLL.xex 0x881EB2B0 (0xC0). Copies the key string (fn_8818EB10). When the copy is empty, assigns
 * lbl_880E90C0 to it (ts4_loop_call_seq_u8_off0_8819B148). Then it looks the copy up in the string table at
 * self->sub + 0x2CC (ts4_string_table_find_881EED78) and drops the copy's reference (inline interlocked
 * release through the owner's slot 2). Returns the found node's value at +4, with no null check.
 * Siblings: 0x881C5598 in q5s_nmo8_nm_string_table_lookup.c, finders in dg1_string_table_find.c.
 * Match (nmo8 2026-12-02, plain /Oc):
 *   - the string pointer is held in a local `p`, read again only after the default assign, because the target
 *     never reloads it after the find call;
 *   - the table address goes in a named local `t`. Passed inline, its `addi r3` is scheduled after the other
 *     argument addis (3 off). */
typedef unsigned int u32;
typedef unsigned char u8;
extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
typedef struct Q5sNmo8SdRep Q5sNmo8SdRep;
typedef struct Q5sNmo8SdOwner { void (**vt)(struct Q5sNmo8SdOwner *o, Q5sNmo8SdRep *r); } Q5sNmo8SdOwner;
/* header 0x10 bytes before the string data */
struct Q5sNmo8SdRep { Q5sNmo8SdOwner *owner; int length; int capacity; volatile long refs; };
typedef struct Q5sNmo8SdStr { char *p; } Q5sNmo8SdStr;
typedef struct Q5sNmo8SdNode { u32 key; u8 value[4]; } Q5sNmo8SdNode;
typedef struct Q5sNmo8SdSub { u8 pad[0x2cc]; u8 table[4]; } Q5sNmo8SdSub;
typedef struct Q5sNmo8SdSelf { u32 f0; Q5sNmo8SdSub *sub; } Q5sNmo8SdSelf;

extern const char lbl_880E90C0[];
extern void fn_8818EB10(Q5sNmo8SdStr *out, const Q5sNmo8SdStr *src);
extern void ts4_loop_call_seq_u8_off0_8819B148(Q5sNmo8SdStr *s, const char *text);
extern Q5sNmo8SdNode *ts4_string_table_find_881EED78(void *table, Q5sNmo8SdStr *key, u32 *a, u32 *b, u32 *c);

void *ts4_string_table_lookup_or_default_881EB2B0(Q5sNmo8SdSelf *self, const Q5sNmo8SdStr *key)
{
    Q5sNmo8SdStr s;
    u32 a, b, c;
    Q5sNmo8SdRep *r;
    void *res;
    char *p;
    fn_8818EB10(&s, key);
    p = s.p;
    if (((Q5sNmo8SdRep *)(p - 0x10))->length == 0) {
        ts4_loop_call_seq_u8_off0_8819B148(&s, lbl_880E90C0);
        p = s.p;
    }
    {
        void *t = self->sub->table;
        res = ts4_string_table_find_881EED78(t, &s, &a, &b, &c)->value;
    }
    r = (Q5sNmo8SdRep *)(p - 0x10);
    if (_InterlockedDecrement(&r->refs) == 0) {
        r->owner->vt[2](r->owner, r);
    }
    return res;
}
