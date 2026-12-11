/* Swing_DLL.xex 0x88482E88: if *item is non-zero and fn_88478548 does not already account for it, append the item pointer
 * to the list at +0x150 (grows through fn_8841C678 when size == capacity). Same family as 0x88477DC8.
 * Matched nmo4 2026-12-02 (fn_check /Oc): the slot pointer is taken before size++ and the store goes through it,
 * which gives the target's in-place addi r11 and index-first stwx. */
typedef struct Q5sListAppend_Vec { int *base; int size; int cap; } Q5sListAppend_Vec;
typedef struct Q5sListAppend_Obj { char pad[0x150]; Q5sListAppend_Vec list; } Q5sListAppend_Obj;
void fn_8841C678(Q5sListAppend_Vec *v, int elem_size);
int fn_88478548(Q5sListAppend_Obj *o, int value);

void ts4_list_append_item_unless_known_88482E88(Q5sListAppend_Obj *o, int *item)
{
    Q5sListAppend_Vec *v;
    if (*item == 0)
        return;
    if (fn_88478548(o, (int)(unsigned long)item) != 0)
        return;
    v = &o->list;
    if (v->size == (v->cap & 0x3fffffff))
        fn_8841C678(v, 4);
    {
        int *slot = &v->base[v->size];
        v->size++;
        *slot = (int)(unsigned long)item;
    }
}
