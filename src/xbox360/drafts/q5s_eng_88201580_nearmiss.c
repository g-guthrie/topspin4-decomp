/* nmo5 2026-12-02: still 13 off; lever N on each of the 8 zero stores (singletons): 13; global read via ?:, forceinline getter, pointer to the global: 13-15; a = global then if(!a) form and moving pn: size changes; LTCG auto-context: 15. */
/* nearmiss: 13 off; only the prologue schedule differs: target places the lbl_88D3E418 load after the 0x10 zero store and interleaves mr r31/r30 with the first stores; C, C++ ctor (member init + EngStr ctor/operator=) and perm_auto (180 candidates, best 11) give the earlier load. Candidate link also resolves lbl_88D3E418 to a different section (lis 0x8802 / +0x10), which may be the scheduling cause. */
/* 0x88201580: copy-construct the 0x44-byte list payload used by ts4_dlist_insert_before_88204538: default-init
 * (zero words, +0x2c string set to the shared empty rep from the string allocator lbl_88D3E418, slot 4), then
 * field-wise assignment from src with the string assigned through ts4_if_call_seq_u32_off0_8819B0C8. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct EngStrAlloc EngStrAlloc;
typedef struct EngStrAllocVt { void *s[4]; char *(*empty_rep)(EngStrAlloc *); } EngStrAllocVt;
struct EngStrAlloc { EngStrAllocVt *vt; };
extern EngStrAlloc *lbl_88D3E418;
extern EngStrAlloc *ts4_if_get_u32_lbl_88D45B38_8819A938(void);
extern void ts4_if_call_seq_u32_off0_8819B0C8(char **dst, char **src);

typedef struct EngRec44 {
    u32 k0, k4, k8, kc, k10, k14, k18, k1c, k20, k24, k28;
    char *name;
    u32 k30;
    u8 b34, b35, b36, b37;
    u32 k38, k3c;
    u8 b40;
} EngRec44;

EngRec44 *ts4_rec44_copy_88201580(EngRec44 *self, const EngRec44 *src)
{
    EngStrAlloc *a;
    char **pn;
    self->k0 = 0;
    self->k4 = 0;
    self->k8 = 0;
    pn = &self->name;
    self->k10 = 0;
    self->k14 = 0;
    self->k18 = 0;
    self->k1c = 0;
    self->k24 = 0;
    if (lbl_88D3E418 != 0) a = lbl_88D3E418;
    else a = ts4_if_get_u32_lbl_88D45B38_8819A938();
    *pn = a->vt->empty_rep(a) + 0x10;
    self->k0 = src->k0;
    self->k4 = src->k4;
    self->k8 = src->k8;
    self->kc = src->kc;
    self->k10 = src->k10;
    self->k20 = src->k20;
    self->k24 = src->k24;
    self->k28 = src->k28;
    ts4_if_call_seq_u32_off0_8819B0C8(pn, (char **)&src->name);
    self->b35 = src->b35;
    self->b36 = src->b36;
    self->b34 = src->b34;
    self->k30 = src->k30;
    self->k38 = src->k38;
    self->k3c = src->k3c;
    self->k14 = src->k14;
    self->k18 = src->k18;
    self->k1c = src->k1c;
    self->b40 = src->b40;
    return self;
}
