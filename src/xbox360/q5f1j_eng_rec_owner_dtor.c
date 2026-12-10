/* 0x88636CF0: destructor of a service-registered object holding a vector of
 * 16-byte {string, flag} records at +0x20. Sets its vtable, unregisters from
 * the global service slot (+0x21c), clears and destroys the vector, then runs
 * the base destructor. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f1jRec16 {
    void *text; /* 0x0 */
    u32 pad4;
    u32 pad8;
    u8 flag;    /* 0xc */
} Q5f1jRec16;
typedef struct Q5f1jRec16Vec {
    Q5f1jRec16 *first;
    Q5f1jRec16 *last;
    Q5f1jRec16 *end;
} Q5f1jRec16Vec;
typedef struct Q5f1jRecOwner {
    void *vt;
    char pad04[0x1c];
    Q5f1jRec16Vec vec; /* 0x20 */
} Q5f1jRecOwner;
typedef struct Q5f1jService {
    char pad000[0x21c];
    Q5f1jRecOwner *current; /* 0x21c */
} Q5f1jService;
extern Q5f1jService *lbl_88D45B1C;
extern char lbl_880F7BDC[];
extern void ts4_string_assign_string_88150600(void *dst, void *src);
extern void ts4_destroy_owned_object(void *p);
extern void ts4_owned_ptr_free_881A6A00(void *o);
extern void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *self);

static __forceinline void q5f1j_destroy(Q5f1jRec16 *first, Q5f1jRec16 *last)
{
    for (; first != last; ++first) ts4_destroy_owned_object(first->text);
}
static __forceinline Q5f1jRec16 *q5f1j_copy(Q5f1jRec16 *first, Q5f1jRec16 *last, Q5f1jRec16 *result)
{
    int n;
    for (n = last - first; n > 0; --n) {
        ts4_string_assign_string_88150600(result, first);
        result->flag = first->flag;
        ++first;
        ++result;
    }
    return result;
}
static __forceinline void q5f1j_erase(Q5f1jRec16Vec *v, Q5f1jRec16 *first, Q5f1jRec16 *last)
{
    Q5f1jRec16 *i = q5f1j_copy(last, v->last, first);
    q5f1j_destroy(i, v->last);
    v->last = i;
}
static __forceinline void q5f1j_vec_dtor(Q5f1jRec16Vec *v)
{
    q5f1j_destroy(v->first, v->last);
    ts4_owned_ptr_free_881A6A00(v);
}

void ts4_rec_owner_dtor_88636CF0(Q5f1jRecOwner *self)
{
    Q5f1jService *svc = lbl_88D45B1C;
    self->vt = lbl_880F7BDC;
    if (self == svc->current) svc->current = 0;
    { Q5f1jRec16Vec *v = &self->vec; q5f1j_erase(v, v->first, v->last); }
    q5f1j_vec_dtor(&self->vec);
    ts4_if_call_seq_lbl_880F7EE4_88617D28(self);
}
