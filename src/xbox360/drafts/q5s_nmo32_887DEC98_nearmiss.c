/* nearmiss: 3 off (0xcc vs 0xd0); blocker: target keeps sub = blk + 0x190 in r30 (addi before use) and loads
 * sub->w8 and blk->+0x1a0 before the w378 test; every form here folds sub into blk offsets (0x198/0x1b1).
 * nmo32 2026-12-03: 0x887DEC98. Tried: volatile rel offset (fixes addi/lwz 0 rel resolve), values read into locals
 * before the test (both orders), volatile reads, separate blk/sub views, address-taken sub (BG), 8-byte pair struct copy.
 * Check: work/q5/tmp_nm/nmo32/chk.sh <this> fn_887DEC98=0x887DEC98 --flags /Oc */
typedef unsigned int u32;
typedef unsigned char u8;
struct NmoSd_Sub { char pad[8]; u32 w8; char p0[0x10 - 0xc]; u32 w10; char p1[0x21 - 0x14]; u8 b21; };
struct NmoSd_Data { char pad[0x1a4]; volatile int off; char p1[0x6f8 - 0x1a8]; u32 w6f8; u8 b6fc; };
struct NmoSd_Blk { char pad[0x190]; struct NmoSd_Sub sub; };
struct NmoSd_Obj { char pad[0x104]; struct NmoSd_Data *data; char p1[0x378 - 0x108]; u32 w378; u32 w37c; };
extern u8 fn_887D3148(struct NmoSd_Obj *self, u8 *flag);
extern void fn_887DE6C0(struct NmoSd_Obj *self, u32 *a, u32 *b, u32 *c);
void fn_887DEC98(struct NmoSd_Obj *self)
{
    struct NmoSd_Data *d = self->data;
    volatile int *po = &d->off;
    struct NmoSd_Blk *blk = (struct NmoSd_Blk *)((char *)po + *po);
    struct NmoSd_Sub *sub = &blk->sub;
    u8 flag;
    u32 v;
    u8 b;
    u32 a0, a1, a2;
    u32 s8 = sub->w8, s10 = sub->w10;
    if (self->w378 == 0) {
        self->w378 = s8;
        self->w37c = s10;
    }
    flag = 0;
    if (fn_887D3148(self, &flag)) {
        v = self->w37c;
        b = flag == 0;
    } else {
        v = self->w378;
        b = sub->b21;
    }
    a0 = 0xFFFFFFFF;
    a1 = 0xFFFFFFFF;
    a2 = 0xFFFFFFFF;
    self->data->w6f8 = v;
    self->data->b6fc = b;
    fn_887DE6C0(self, &a2, &a0, &a1);
}
