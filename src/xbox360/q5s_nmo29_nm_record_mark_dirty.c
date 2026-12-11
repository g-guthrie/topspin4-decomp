/*
 * 0x887B6240: find the 0x98-byte record (array +0xa4, count +0xa8) whose id (+0x74) equals the byte
 * id, mark it dirty (+0x8d = 1), clear +0x84, and when the +0x1b8 link is set forward (link, id, arg)
 * to fn_887B60F8 as a tail call. No other source calls it by its fn_ name.
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo29_nm_record_mark_dirty.c
 *          ts4_record_mark_dirty_887B6240=0x887B6240 --flags /Oc   -> MATCH (ltcg)
 * Shape: the link is tested with a signed compare (cmpwi), so it is typed int here (and passed as
 * int to fn_887B60F8, which reads it as an object pointer); a pointer type gives cmplwi (1 off).
 * The id compare is `id == rec.id` (operand order of the cmplw). arg is u8: the caller fn_887B62B8
 * (q5s_nmo29_nm_record_refresh.c) passes its u8 flag through without a clrlwi.
 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo29CnRec { u8 pad0[0x74]; u32 id; u8 pad78[0x84 - 0x78]; u32 f84; u8 pad88[5]; u8 dirty; u8 pad8e[0x98 - 0x8e]; } Q5sNmo29CnRec;
typedef struct Q5sNmo29CnSelf { u8 pad0[0xa4]; Q5sNmo29CnRec *recs; u32 count; u8 padac[0x1b8 - 0xac]; int notify; } Q5sNmo29CnSelf;
extern void fn_887B60F8(int h, u8 id, u8 arg);

void ts4_record_mark_dirty_887B6240(Q5sNmo29CnSelf *self, u8 id, u8 arg)
{
    u32 i;
    for (i = 0; i < self->count; i++) {
        if (id == self->recs[i].id) {
            self->recs[i].dirty = 1;
            self->recs[i].f84 = 0;
            if (self->notify != 0)
                fn_887B60F8(self->notify, id, arg);
            return;
        }
    }
}
