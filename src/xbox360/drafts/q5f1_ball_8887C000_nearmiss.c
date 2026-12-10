/* nearmiss: 12 off = 1 real (perm best 12, earlier run); blocker: after the third inlined vector clear the target saves the copy result (`mr r11,r3`), sets up `addi r3,r31,0x5c` for the next call and only then stores +0x48; ours stores first (size 0x94 vs 0x98). Everything else is identical. Tried (F1 2026-12-10): erase/clear helper forms (5), C++ member vector with begin()/end()/erase()/clear(), function as a real member (?reset@Tables@@QAAXXZ), list argument in a local before/after the copy call, lists as a 2-array loop / p,p+1, list address derived from the vector pointer. Check: fn_check_ltcg --flags /Oc --include ts4_copy_mtx_rows_88186110 --include ts4_vec48_clear_881A6728 --include ts4_object_finalize --context src/xbox360/q5s_math_copy.c --context "flags(/Ob1):src/xbox360/q5s_eng_vector_copy.c" --context "flags(/Ob1):src/xbox360/me_ts4_object_finalize_881B4590.c" --context src/xbox360/pp1_pool_primer.c */
#include "include/ts4/ts4.h"
typedef struct Q5sMtxRows { __vector4 r0, r1, r2, r3; } Q5sMtxRows;
typedef struct Vec { Q5sMtxRows *begin; Q5sMtxRows *end; void *cap; } Vec;
typedef struct Tables { char pad[0x10]; unsigned int count; unsigned int index; char pad18[0x20]; Vec b38; Vec b44; Vec b50; char list5c[0xc]; char list68[0xc]; char obj74[4]; } Tables;
Q5sMtxRows *ts4_copy_mtx_rows_88186110(Q5sMtxRows *first, Q5sMtxRows *last, Q5sMtxRows *dest);
void ts4_vec48_clear_881A6728(void *list);
void ts4_object_finalize(void *o);
static __inline void erase(Vec *v, Q5sMtxRows *first, Q5sMtxRows *last) { v->end = ts4_copy_mtx_rows_88186110(last, v->end, first); }
static __inline void clear(Vec *v) { erase(v, v->begin, v->end); }
void fn_8887C000(Tables *self)
{
    self->count = 0;
    self->index = 0;
    clear(&self->b50);
    clear(&self->b38);
    clear(&self->b44);
    ts4_vec48_clear_881A6728(self->list5c);
    ts4_vec48_clear_881A6728(self->list68);
    ts4_object_finalize(self->obj74);
}
