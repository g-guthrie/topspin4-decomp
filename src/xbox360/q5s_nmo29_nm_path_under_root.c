/*
 * 0x887CB978: true when the object is in mode 1 (+0x370) and the path is an absolute drive path
 * ("X:\...", checked with strchr ':' then the next char '\\') that starts with the object's root
 * string [+0x364, +0x368) (strncmp-style compare over the root length). fn_ name kept: cx38_b.c,
 * fk2_006.c and d2e_generated_calls_886FC0A8.c call fn_887CB978.
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo29_nm_path_under_root.c
 *          fn_887CB978=0x887CB978 --flags /Oc   -> MATCH (ltcg)
 * Shape: the return type is u8 and the compare is `0 == f(...)`; that gives the target's
 * `addi rX, r3, 0` + cntlzw + extrwi. An int return drops the addi (14 off).
 */
typedef unsigned char u8;
extern char *fn_88563500(const char *s, int c);
extern int fn_885630C0(const char *a, const char *b, int n);
typedef struct Q5sNmo29CbSelf {
    u8 pad0[0x364];
    char *root_begin;   /* 0x364 */
    char *root_end;     /* 0x368 */
    u8 pad1[4];
    u8 mode;            /* 0x370 */
} Q5sNmo29CbSelf;

u8 fn_887CB978(Q5sNmo29CbSelf *self, const char *path)
{
    if (self->mode == 1) {
        const char *c = fn_88563500(path, ':');
        if (c != 0 && c[1] == '\\')
            return 0 == fn_885630C0(path, self->root_begin, self->root_end - self->root_begin);
    }
    return 0;
}
