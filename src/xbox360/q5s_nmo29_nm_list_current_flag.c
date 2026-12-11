/*
 * 0x887CFBB8: flag byte (+2) of the current 0x24-byte entry of the list at +0xf8 (entries [+0x58,
 * +0x5c), current index +0x64), or 0 when the index is out of range. No other source calls it by its
 * fn_ name.
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo29_nm_list_current_flag.c
 *          ts4_list_current_flag_887CFBB8=0x887CFBB8 --flags /Oc   -> MATCH (ltcg)
 * Shape: the inline current() accessor is called twice, `if (cur(l) != 0) return cur(l)->flag;
 * return 0;`, with the count written as `(end - begin)` in both places (no count local) and the list
 * read from self each time; a count local lets the two calls fold (34 off), and the `== 0` early
 * return puts the zero exit in the middle (21 off).
 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo29CgEnt { u8 b0, b1, flag; u8 body[0x24 - 3]; } Q5sNmo29CgEnt;
typedef struct Q5sNmo29CgList { u8 pad[0x58]; Q5sNmo29CgEnt *begin; Q5sNmo29CgEnt *end; u32 pad60; u32 cur; } Q5sNmo29CgList;
typedef struct Q5sNmo29CgSelf { u8 pad[0xf8]; Q5sNmo29CgList *list; } Q5sNmo29CgSelf;

static Q5sNmo29CgEnt *q5s_nmo29_cg_current(Q5sNmo29CgList *l)
{
    if ((l->end - l->begin) != 0 && l->cur < (u32)(l->end - l->begin))
        return &l->begin[l->cur];
    return 0;
}

u8 ts4_list_current_flag_887CFBB8(Q5sNmo29CgSelf *self)
{
    if (q5s_nmo29_cg_current(self->list) != 0)
        return q5s_nmo29_cg_current(self->list)->flag;
    return 0;
}
