/* Swing_DLL.xex 0x88210450-0x882104BC: destructor of an object (vtable lbl_880EA150)
 * holding a u32 vector at +4 and an allocator shell at +0x10 (vtable lbl_880D19F0).
 * Body clears the vector (inline erase(begin,end) via the fn_88562DC0 copy helper),
 * then the shell dtor stores its vtable, then the vector storage is released.
 * Matched (nmo10): LTCG /Oc, context pp1_pool_primer.c; memcpy for the vector end store
 * and the shell vtable store (lever D) fixes register numbering and lis scheduling. */
typedef unsigned int u32;
#ifdef _MSC_VER
#define INL static __forceinline
#else
#define INL static inline
#endif
typedef struct Q5sNmo10VcVec { u32 *first; u32 *last; u32 *cap; } Q5sNmo10VcVec;
typedef struct Q5sNmo10VcObj { const void *vt; Q5sNmo10VcVec v; const void *shell; } Q5sNmo10VcObj;
extern const char lbl_880EA150[];
extern const char lbl_880D19F0[];
extern void *fn_88562DC0(void *dst, const void *src, u32 n);
extern void ts4_destroy_owned_object(void *p);
INL u32 *q5s_nmo10_vc_copy(u32 *first, u32 *last, u32 *dest)
{
    if (first == last) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (u32 *)fn_88562DC0(dest, first, n);
        return (u32 *)((char *)dest + n);
    }
}
#ifdef _MSC_VER
void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif
INL void q5s_nmo10_vc_vdtor(Q5sNmo10VcVec *v)
{
    if (v->first != 0) {
        ts4_destroy_owned_object(v->first);
    }
}
INL void q5s_nmo10_vc_clear(Q5sNmo10VcVec *v)
{
    u32 *e = q5s_nmo10_vc_copy(v->last, v->last, v->first);
    memcpy(&v->last, &e, 4);
}
void ts4_vec_owner_dtor_88210450(Q5sNmo10VcObj *self)
{
    Q5sNmo10VcVec *v = &self->v;
    self->vt = lbl_880EA150;
    q5s_nmo10_vc_clear(v);
    {
        const void *t = lbl_880D19F0;
        memcpy(&self->shell, &t, 4);
    }
    q5s_nmo10_vc_vdtor(v);
}
