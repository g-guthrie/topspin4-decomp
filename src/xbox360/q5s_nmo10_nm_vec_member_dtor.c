/* Swing_DLL.xex 0x88280570-0x882805D4: destructor of a class (vtable lbl_880F8B0C) with
 * a u32 vector member at +0x2c: inline clear() (erase(begin,end) via the fn_88562DC0 copy
 * helper), vector storage release, then the base destructor ts4_rec_owner_dtor_88636CF0.
 * Matched (nmo10): LTCG /Oc, context pp1_pool_primer.c. */
typedef unsigned int u32;
#ifdef _MSC_VER
#define INL static __forceinline
#else
#define INL static inline
#endif
typedef struct Q5sNmo10VmVec { u32 *first; u32 *last; u32 *cap; } Q5sNmo10VmVec;
typedef struct Q5sNmo10VmObj { const void *vt; char pad[0x28]; Q5sNmo10VmVec v; } Q5sNmo10VmObj;
extern void ts4_rec_owner_dtor_88636CF0(Q5sNmo10VmObj *self);
extern const char lbl_880F8B0C[];
extern void *fn_88562DC0(void *dst, const void *src, u32 n);
extern void ts4_destroy_owned_object(void *p);
INL u32 *q5s_nmo10_vm_copy(u32 *first, u32 *last, u32 *dest)
{
    if (first == last) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (u32 *)fn_88562DC0(dest, first, n);
        return (u32 *)((char *)dest + n);
    }
}
INL void q5s_nmo10_vm_vdtor(Q5sNmo10VmVec *v)
{
    if (v->first != 0) {
        ts4_destroy_owned_object(v->first);
    }
}
INL void q5s_nmo10_vm_clear(Q5sNmo10VmVec *v)
{
    v->last = q5s_nmo10_vm_copy(v->last, v->last, v->first);
}
void ts4_vec_member_dtor_88280570(Q5sNmo10VmObj *self)
{
    self->vt = lbl_880F8B0C;
    q5s_nmo10_vm_clear(&self->v);
    q5s_nmo10_vm_vdtor(&self->v);
    ts4_rec_owner_dtor_88636CF0(self);
}
