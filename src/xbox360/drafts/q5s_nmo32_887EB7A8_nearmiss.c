/* nmo32 near-miss: Swing_DLL.xex 0x887EB7A8 (size 0x84): if (!contains(self, id)) self->ids(+0x40).push_back(id).
 * 2 instructions off: target emits `mr r8,r3` before the param-home spill `stw r4,0x7c(r1)`; every form here
 * spills first. Needs contains as LTCG context: --context "flags(/Ob1):src/xbox360/cx40_e.c" (self kept in r8).
 * Tried: C++ member + vector::push_back(const&), early return, u8 local, &id pointer local, one-word struct id,
 * const/volatile params, noalias / u32 / char* callee decls, /Ob0 context.
 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct NmoAu_Vec { u32 *first; u32 *last; u32 *end; } NmoAu_Vec;
typedef struct NmoAu_Obj { char pad[0x40]; NmoAu_Vec ids; } NmoAu_Obj;
extern u8 ts4_vec_contains_887E9C10(NmoAu_Obj *self, u32 v);
extern void ts4_vector_realloc_insert_88263908(void *vec, void *where, void *item, int count, int flag);
static void nmoau_push(NmoAu_Vec *v, u32 *val)
{
    u32 *p = v->last;
    if (p != v->end) {
        if (p) *p = *val;
        v->last++;
    } else
        ts4_vector_realloc_insert_88263908(v, p, val, 1, 1);
}
void fn_887EB7A8(NmoAu_Obj *self, u32 id)
{
    if (!ts4_vec_contains_887E9C10(self, id))
        nmoau_push(&self->ids, &id);
}
