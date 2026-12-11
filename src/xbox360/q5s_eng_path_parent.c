/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): ".." path component handler (q5s eng).
 * Route: LTCG (/Oc). Context: flags(/Ob1):src/xbox360/fam5_nm6_000.c (callee kept as a real call),
 * src/xbox360/pp1_pool_primer.c. Spec: work/specs/Q5S/q5s_eng_path_parent.json.
 *
 * strcmp is the inlined byte loop (#pragma intrinsic). The flag must be an unsigned local returned as
 * unsigned int: an int flag gives cmpwi instead of the target's cmplwi on the `== 1` test.
 */
#ifdef _MSC_VER
extern int strcmp(const char *, const char *);
#pragma intrinsic(strcmp)
#else
#include <string.h>
#endif

extern const char lbl_880DD510[];   /* ".." */
void ts4_if_call_seq_u8_off824_8861B790(void *self, int kind, const char *name);

/* Swing_DLL.xex 0x8861BAA0: on "..", hand the name to the sequence handler with kind 2; returns 1 if it was ".." */
unsigned int ts4_path_handle_parent_ref_8861BAA0(void *self, const char *name)
{
    unsigned int up = strcmp(lbl_880DD510, name) == 0;
    if (up == 1)
        ts4_if_call_seq_u8_off824_8861B790(self, 2, name);
    return up;
}
