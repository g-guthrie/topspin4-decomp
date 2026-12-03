/* 0x88209C78: bubble-sort the rows of a table object starting at row `start`.
 * Rows are compared by cmp(get(key,j), get(key,j+1)) (vtable +0x34) and,
 * when it returns > 0, every column cell (refcounted handles at +0x10,
 * row-major, width from vtable +0x2C) of rows j and j+1 is swapped through a
 * temporary handle with ts4_counted_ptr_assign_881C38D0; the temporary is then released inline
 * (interlocked decrement of +4, destroy through vtable +8 at zero).
 * Row count comes from vtable +0x28 and is re-read on every loop test.
 * Route: ltcg, /Oc.
 * Lever: the temporary is copied into the release pointer with a volatile
 * read (p = *(T *volatile *)&tmp); a direct test of tmp, or a plain copy,
 * reloads it after the decrement (+1 instruction, 43-58 off).
 * Check: work/q5/tmp_nm/nmo27/chk.sh <src> ts4_table_sort_rows_88209C78=0x88209C78 --flags /Oc
 */
typedef unsigned int u32;
extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
typedef struct Q5sNmo27TsRef Q5sNmo27TsRef;
typedef struct Q5sNmo27TsRefVt { void *v0; void *v4; void (*destroy)(Q5sNmo27TsRef *r); } Q5sNmo27TsRefVt;
struct Q5sNmo27TsRef { Q5sNmo27TsRefVt *vt; long refs; };
typedef struct Q5sNmo27TsTab Q5sNmo27TsTab;
typedef struct Q5sNmo27TsTabVt {
    char pad[0x28];
    u32 (*rows)(Q5sNmo27TsTab *t);
    u32 (*cols)(Q5sNmo27TsTab *t);
    void *v30;
    void *(*get)(Q5sNmo27TsTab *t, void *key, u32 row);
} Q5sNmo27TsTabVt;
struct Q5sNmo27TsTab { Q5sNmo27TsTabVt *vt; char pad4[0xc]; Q5sNmo27TsRef **cells; };
extern void ts4_counted_ptr_assign_881C38D0(Q5sNmo27TsRef **dst, Q5sNmo27TsRef **src);

void ts4_table_sort_rows_88209C78(Q5sNmo27TsTab *t, void *key, u32 start, int (*cmp)(void *a, void *b))
{
    u32 i, j, k;
    for (i = start; i < t->vt->rows(t) - 1; i++) {
        for (j = start; j < t->vt->rows(t) - 1; j++) {
            void *b = t->vt->get(t, key, j + 1);
            void *a = t->vt->get(t, key, j);
            if (cmp(a, b) > 0) {
                u32 ra = t->vt->cols(t) * j;
                u32 rb = t->vt->cols(t) * (j + 1);
                for (k = 0; k < t->vt->cols(t); k++) {
                    Q5sNmo27TsRef *tmp = 0;
                    ts4_counted_ptr_assign_881C38D0(&tmp, &t->cells[ra + k]);
                    ts4_counted_ptr_assign_881C38D0(&t->cells[ra + k], &t->cells[rb + k]);
                    ts4_counted_ptr_assign_881C38D0(&t->cells[rb + k], &tmp);
                    {
                        Q5sNmo27TsRef *p = *(Q5sNmo27TsRef *volatile *)&tmp;
                        if (p) {
                            if (_InterlockedDecrement(&p->refs) == 0)
                                p->vt->destroy(p);
                        }
                    }
                }
            }
        }
    }
}
