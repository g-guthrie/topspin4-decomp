/* nmo32 near miss 0x887E0848 (size 0xc4): 17 off. Frame/table part matches (volatile off + sibling helpers from q5s_nmo32_nm_slot_mark_ids.c).
 * Residue: target loads it->slot once into r4 (index-first add r11,r4,self; lbz 0x1c) and forwards the second read as clrrwi r11,r4,0
 * for the a[]/b[] indices; every C/C++ (member, inline accessor, per-slot helper) form tried either reloads it->slot or uses one register.
 * Check: fn_check_ltcg.py <this> fn_887E0848=0x887E0848 --flags /Oc */
typedef unsigned int u32;
typedef unsigned char u8;
struct NmoSp_Hdr { volatile int off; u32 count; };
struct NmoSp_Def { char pad[0x1c0]; struct NmoSp_Hdr hdr; };
struct NmoSp_Ent { char pad[0x60]; u32 slot; char pad64[0xb4 - 0x64]; };
struct NmoSp_Self {
    char pad0[0x1c]; u8 active[4]; int a[4]; int b[4]; char pad40[0x64 - 0x40]; u32 c;
    char pad68[0xa8 - 0x68]; struct NmoSp_Def *def; char *sink;
};
extern u32 ts4_set_slot_pair_888F0650(char *self, u32 idx, int a, int b, u32 c);
static __forceinline char *nmosp_begin(struct NmoSp_Hdr *h)
{
    int off = h->off;
    char *p = 0;
    if (off != -1)
        p = (char *)h + off;
    return p;
}
static __forceinline char *nmosp_end(struct NmoSp_Hdr *h, u32 stride)
{
    int off = h->off;
    char *p = 0;
    if (off != -1)
        p = (char *)h + off + h->count * stride;
    return p;
}
static __forceinline struct NmoSp_Ent *nmosp_get(struct NmoSp_Ent *e) { return e; }
u8 fn_887E0848(struct NmoSp_Self *self)
{
    u8 changed = 0;
    struct NmoSp_Hdr *h;
    struct NmoSp_Ent *it, *end;
    h = &self->def->hdr;
    it = (struct NmoSp_Ent *)nmosp_begin(h);
    end = (struct NmoSp_Ent *)nmosp_end(h, 0xb4);
    for (; it != end; it++) {
        if (self->active[it->slot]) {
            if ((u8)ts4_set_slot_pair_888F0650(self->sink, it->slot, self->a[it->slot], self->b[it->slot], self->c))
                changed = 1;
        }
    }
    return changed;
}
