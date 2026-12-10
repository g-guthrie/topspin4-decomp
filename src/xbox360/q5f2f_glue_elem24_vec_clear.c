/* Swing_DLL.xex 0x88871198: clear a vector of 24-byte elements {float x, y, z; vector<40-byte> list}.
 * Each element's inner list is emptied in place (last = copy(last, last, first)), then the whole range
 * [first, last) is erased. Codegen note: the end pointer is read once into a local and the inner list is
 * addressed through a block-scoped member pointer (gives the `subi r30,r31,8` / `stwu r3,0x18(r30)` induction). */
typedef struct Q5f2fF10 Q5f2fF10;
typedef struct Q5f2fVec40 { Q5f2fF10 *first; Q5f2fF10 *last; Q5f2fF10 *end; } Q5f2fVec40;
typedef struct Q5f2fElem24 { float x, y, z; Q5f2fVec40 list; } Q5f2fElem24;
typedef struct Q5f2fElem24Vec { Q5f2fElem24 *first; Q5f2fElem24 *last; } Q5f2fElem24Vec;
extern Q5f2fF10 *ts4_f10_copy_881AA340(Q5f2fF10 *first, Q5f2fF10 *last, Q5f2fF10 *result);
extern Q5f2fElem24 *ts4_elem24_vec_erase_881A7998(Q5f2fElem24Vec *v, Q5f2fElem24 *dst, Q5f2fElem24 *src);
void ts4_elem24_vec_clear_88871198(Q5f2fElem24Vec *v);

void ts4_elem24_vec_clear_88871198(Q5f2fElem24Vec *v)
{
    Q5f2fElem24 *it = v->first, *last = v->last;
    for (; it != last; ++it) {
        Q5f2fVec40 *l = &it->list;
        l->last = ts4_f10_copy_881AA340(l->last, l->last, l->first);
    }
    ts4_elem24_vec_erase_881A7998(v, v->first, v->last);
}
