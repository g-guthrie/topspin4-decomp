/*
 * NEAR-MISS draft (q5s_nmo29), 0x887B6190: 2 differing instructions (ltcg, --flags /Oc).
 * Find the 0x98-byte record with id == the byte id, clear dirty (+0x8d), set +0x84 = 1, forward
 * (link, id, arg) to fn_887B6060 when the int link at +0x1b8 is set, then call fn_887B62B8(self, 0).
 * Check: python3 tools/fn_check_ltcg.py src/xbox360/drafts/q5s_nmo29_887B6190_nearmiss.c
 *        fn_887B6190=0x887B6190 --flags /Oc
 * Blocker: add operand order in the record address: target `add r10,r11,r9` / `add r7,r11,r10`,
 * candidate has the operands reversed. Tried: (i + recs)->, i[recs], int i with (u32) compare,
 * return-in-loop with the trailing call duplicated, pads 0-5, u8 arg/flag types, and the
 * q5s_nmo29_nm_record_refresh.c context under flags(/Ob1):. The sibling 0x887B6240 matches with
 * the same body (q5s_nmo29_nm_record_mark_dirty.c).
 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo29CqRec { u8 pad0[0x74]; u32 id; u8 pad78[0x84 - 0x78]; u32 f84; u8 pad88[5]; u8 dirty; u8 pad8e[0x98 - 0x8e]; } Q5sNmo29CqRec;
typedef struct Q5sNmo29CqSelf { u8 pad0[0xa4]; Q5sNmo29CqRec *recs; u32 count; u8 padac[0x1b8 - 0xac]; int notify; } Q5sNmo29CqSelf;
extern void fn_887B6060(int h, u8 id, u8 arg);
extern void fn_887B62B8(Q5sNmo29CqSelf *self, u8 z);

void fn_887B6190(Q5sNmo29CqSelf *self, u8 id, u8 arg)
{
    u32 i;
    for (i = 0; i < self->count; i++) {
        if (id == self->recs[i].id) {
            self->recs[i].dirty = 0;
            self->recs[i].f84 = 1;
            if (self->notify != 0)
                fn_887B6060(self->notify, id, arg);
            break;
        }
    }
    fn_887B62B8(self, 0);
}
