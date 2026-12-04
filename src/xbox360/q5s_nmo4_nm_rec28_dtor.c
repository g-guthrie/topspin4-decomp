/* Swing_DLL.xex 0x887D56F0: destructor of the 28-byte record {four words; vector of 20-byte elements}.
 * Erases [first, last) of the element vector (the inlined erase copies the empty tail [last, last) down to first, so
 * the copy loop runs zero times and last becomes first) and frees the element block when there is one.
 * Called per record by ts4 rec28 vector destroy 0x887DA2B8.
 * LTCG route, /Oc. The new end is stored through a pointer to the field (`Elem **pl = &v->last; *pl = p;`): a plain
 * `v->last = p` lets the scheduler hoist the reload of first above the store (2 off). */
#ifndef _MSC_VER
#define __forceinline inline
#endif

typedef struct Q5sRec28_Elem { unsigned int a; unsigned int b; unsigned int c; unsigned int d; unsigned char e; } Q5sRec28_Elem;
typedef struct Q5sRec28_Vec { Q5sRec28_Elem *first; Q5sRec28_Elem *last; Q5sRec28_Elem *end; } Q5sRec28_Vec;
typedef struct Q5sRec28 { unsigned int a; unsigned int b; unsigned int c; unsigned int d; Q5sRec28_Vec items; } Q5sRec28;

void ts4_destroy_owned_object(void *obj);

static __forceinline Q5sRec28_Elem *q5s_rec28_copy(const Q5sRec28_Elem *first, const Q5sRec28_Elem *last, Q5sRec28_Elem *dest)
{
    int n;
    for (n = last - first; 0 < n; --n, ++first, ++dest) {
        dest->a = first->a;
        dest->b = first->b;
        dest->c = first->c;
        dest->d = first->d;
        dest->e = first->e;
    }
    return dest;
}

static __forceinline void q5s_rec28_erase(Q5sRec28_Vec *v, Q5sRec28_Elem *first, Q5sRec28_Elem *last)
{
    Q5sRec28_Elem *p = q5s_rec28_copy(last, v->last, first);
    Q5sRec28_Elem **pl = &v->last;
    *pl = p;
}

static __forceinline void q5s_rec28_vec_dtor(Q5sRec28_Vec *v)
{
    q5s_rec28_erase(v, v->first, v->last);
    if (v->first) ts4_destroy_owned_object(v->first);
}

/* 0x887D56F0 */
void ts4_rec28_dtor_887D56F0(Q5sRec28 *r)
{
    q5s_rec28_vec_dtor(&r->items);
}
