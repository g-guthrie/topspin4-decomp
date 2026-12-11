/* Two destructors (vtable-reset bodies called from fc_dtor_then_conditional_delete.c):
 *  - 0x881F0730: a packed set of variable-sized polymorphic elements; each
 *    element reports its size through vt[0]()->size and is destroyed in place.
 *  - 0x881DDF90: a node with a name string, two ref-pointer vectors and a free list.
 * Route: ltcg, /Oc.
 * Names stay fn_: fc_dtor_then_conditional_delete.c calls both by these names.
 * fn_881F26C0 (release a ref-pointer array) is matched by q5s_nmo24_nm_refarr_release.c. */
#include "fam4_refstr.h"

typedef unsigned int q5s_nmo25_dm_u32;

#ifdef _MSC_VER
#define Q5S_NMO25_DM_INL static __forceinline
#else
#define Q5S_NMO25_DM_INL static inline __attribute__((unused))
#endif

typedef struct Q5sNmo25DmInfo { char pad[0xc]; q5s_nmo25_dm_u32 size; } Q5sNmo25DmInfo;
typedef struct Q5sNmo25DmElem Q5sNmo25DmElem;
typedef struct Q5sNmo25DmElemVt {
    Q5sNmo25DmInfo *(*info)(Q5sNmo25DmElem *e);
    void (*dtor)(Q5sNmo25DmElem *e, int del);
} Q5sNmo25DmElemVt;
struct Q5sNmo25DmElem { Q5sNmo25DmElemVt *vt; };
typedef struct Q5sNmo25DmSet {
    const void *vt;
    q5s_nmo25_dm_u32 pad4;
    char *name;                         /* +0x08 */
    q5s_nmo25_dm_u32 padc;
    q5s_nmo25_dm_u32 count;             /* +0x10 */
    char items[4];                      /* +0x14, packed elements */
} Q5sNmo25DmSet;

typedef struct Q5sNmo25DmRef Q5sNmo25DmRef;
typedef struct Q5sNmo25DmVec {
    q5s_nmo25_dm_u32 cap;
    Q5sNmo25DmRef **data;               /* +0x04 */
    q5s_nmo25_dm_u32 count;             /* +0x08 */
    q5s_nmo25_dm_u32 padc;
} Q5sNmo25DmVec;
typedef struct Q5sNmo25DmNode {
    const void *vt;
    char pad4[0x24 - 4];
    char flist[0x44 - 0x24];            /* +0x24 */
    Q5sNmo25DmVec v44;                  /* +0x44 */
    Q5sNmo25DmVec v54;                  /* +0x54 */
    void *p64;                          /* +0x64 */
    char pad68[0x70 - 0x68];
    char *name;                         /* +0x70 */
} Q5sNmo25DmNode;

extern const char lbl_880E9388[];
extern const char lbl_880DD088[];
extern const char lbl_880E8B50[];
extern void fn_881F26C0(Q5sNmo25DmRef **p, q5s_nmo25_dm_u32 n);
extern void ts4_handler_run_node_881992A8(void *a, void *p);
extern void ts4_free_list_release_881E1D70(void *fl);
extern void ts4_call_seq_lbl_880E9660_881F41E8(Q5sNmo25DmNode *self);

/* 0x881F0730 */
void fn_881F0730(Q5sNmo25DmSet *self)
{
    q5s_nmo25_dm_u32 n;
    char *cur;
    self->vt = lbl_880E9388;
    n = self->count;
    cur = self->items;
    if (n) {
        do {
            Q5sNmo25DmElem *e = (Q5sNmo25DmElem *)cur;
            cur += e->vt->info(e)->size;
            e->vt->dtor(e, 0);
        } while (--n);
    }
    ts4_str_release(self->name);
    self->vt = lbl_880DD088;
}

Q5S_NMO25_DM_INL void q5s_nmo25_dm_vec_dtor(Q5sNmo25DmVec *v)
{
    if (v->data) {
        fn_881F26C0(v->data, v->count);
        if (v->data) ts4_handler_run_node_881992A8(0, v->data);
    }
}

/* 0x881DDF90 */
void fn_881DDF90(Q5sNmo25DmNode *self)
{
    self->vt = lbl_880E8B50;
    ts4_str_release(self->name);
    self->p64 = 0;
    q5s_nmo25_dm_vec_dtor(&self->v54);
    q5s_nmo25_dm_vec_dtor(&self->v44);
    ts4_free_list_release_881E1D70(self->flist);
    ts4_call_seq_lbl_880E9660_881F41E8(self);
}
