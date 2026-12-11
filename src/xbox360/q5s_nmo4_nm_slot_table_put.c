/* 0x88869008: store five words in the first unused 0x18-byte slot of record table 0x5621DE55 (found through the global
 * hash table lbl_88D458F0 with the null handle {0, 0xFFFFF, 0}) and mark it used; nothing happens when the table is
 * missing or every slot is taken. Sister of ts4_slot_table_reset_888692D0 (q5s_rules_xdata_lookup.c).
 * Match (nmo4 2026-12-02, plain /Oc; LTCG /Oc with pp1_pool_primer.c also matches): the used flag is stored through a
 * pointer to the field (lever N), which puts `li 1` first and the stb between the a and b stores. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct SlotPut_Handle { u32 a, b, c; } SlotPut_Handle;
typedef struct SlotPut_RelArray { int offset; int count; } SlotPut_RelArray;
typedef struct SlotPut_Slot { u32 a, b, c, d, e; u8 used; u8 pad[3]; } SlotPut_Slot;
typedef struct SlotPut_Table { SlotPut_RelArray recs; u32 pad08; SlotPut_RelArray slots; } SlotPut_Table;
extern void *lbl_88D458F0;
extern SlotPut_Table *ts4_hash_find_881AB900(void *table, u32 hash, SlotPut_Handle h);

void ts4_slot_table_put_88869008(u32 a, u32 b, u32 c, u32 d, u32 e)
{
    SlotPut_Handle h;
    SlotPut_Table *t;
    SlotPut_RelArray *s;
    SlotPut_Slot *end;
    SlotPut_Slot *cur;
    h.a = 0;
    h.b = 0xFFFFF;
    h.c = 0;
    t = ts4_hash_find_881AB900(lbl_88D458F0, 0x5621DE55, h);
    if (t) {
        s = &t->slots;
        end = 0;
        if (s->offset != -1)
            end = (SlotPut_Slot *)((char *)s + s->offset) + s->count;
        cur = 0;
        if (s->offset != -1)
            cur = (SlotPut_Slot *)((char *)s + s->offset);
        for (; cur != end; cur++) {
            if (!cur->used) {
                u8 *pu = &cur->used;
                cur->a = a;
                *pu = 1;
                cur->b = b;
                cur->c = c;
                cur->d = d;
                cur->e = e;
                return;
            }
        }
    }
}
