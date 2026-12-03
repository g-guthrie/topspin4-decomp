/* nearmiss: 27 off (LTCG /Oc); nmo22 2026-12-03. 0x881C6D48: guarded singleton (guard lbl_88D45A30,
 * object at &guard - 0x3AA8 through one anchored base) of {u32 f0; Str *str; u32 a:8, b:23, c:1;}, built
 * with str = fn_881DA660()->f14 (str refs++ on the low 16 bits of +0xC), b = 1, c = 0.
 * Residue: the target sets b with rlwimi 1,8,30 and clears c with a separate clrrwi; ours merges both
 * into one insert, which also shifts the schedule (size 0x84 vs 0x80).
 * Tried: all 6 a/b/c store orders, signed fields, C++ function-local static (0x9C, 23 off), whole-word
 * mask/or forms.
 * check: work/q5/tmp_nm/nmo22/chk.sh <this> fn_881C6D48=0x881C6D48 --flags /Oc */
typedef struct Q5sNmo22StStr {
    unsigned char pad[0xc];
    unsigned int hi : 16;
    unsigned int refs : 16;
} Q5sNmo22StStr;
typedef struct Q5sNmo22StMgr { unsigned char pad[0x14]; Q5sNmo22StStr *nil; } Q5sNmo22StMgr;
Q5sNmo22StMgr *fn_881DA660(void);
typedef struct Q5sNmo22StObj {
    unsigned int f0;
    Q5sNmo22StStr *str;
    unsigned int a : 8;
    unsigned int b : 23;
    unsigned int c : 1;
} Q5sNmo22StObj;
extern int lbl_88D45A30;
#define Q5S_NMO22_ST_OBJ ((Q5sNmo22StObj *)((char *)&lbl_88D45A30 - 0x3aa8))
Q5sNmo22StObj *fn_881C6D48(void)
{
    if (!lbl_88D45A30) {
        Q5sNmo22StObj *o = Q5S_NMO22_ST_OBJ;
        Q5sNmo22StMgr *m;
        o->f0 = 0;
        m = fn_881DA660();
        lbl_88D45A30 = 1;
        o->str = m->nil;
        o->str->refs++;
        o->a = 0;
        o->b = 1;
        o->c = 0;
    }
    return Q5S_NMO22_ST_OBJ;
}
