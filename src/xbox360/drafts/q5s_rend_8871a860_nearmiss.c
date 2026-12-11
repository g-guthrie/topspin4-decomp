/* nmo4 2026-12-02: still 2 off (LTCG /Oc, same contexts). Tried pointer-to-field store (pointer taken before or after the call), copy of r before the store, return through the pointer (15), memcpy store (15), early return in the true path (21): all 2 or worse. */
/* nearmiss: 2 off; target's false path is `mr r3,r31; stb r31,0xb8(r4)`, ours stores first then copies
 * (LTCG /Oc, context me_pass_mat_drawable_88714F10.c + d3c_find_typed_entry_887818A0.c + pool primer).
 * No concrete later-improving reason: scheduling of the return copy against the byte store. Tried: return of
 * the assignment, re-read of the field, inline setter/getter/check helpers, pointer/alias locals, int/u32
 * result types (lose the tail duplication), C++ bool and member forms, perm_auto 55 candidates (best 2). */
/* 0x8871A860: virtual slot +0x30 of the pass class at vtable lbl_880F2918. Caches the pass/material
 * drawability test in the material (+0xB8) and returns it. */
typedef unsigned char u8;
typedef struct Pass Pass;
typedef struct { char p0[0xb8]; u8 drawable; u8 lit; } Mat;
u8 ts4_pass_mat_drawable_88714F10(Pass *s, Mat *m);
u8 ts4_rend_pass_cache_drawable_8871A860(Pass *s, Mat *m)
{
    u8 r = 0;
    if (ts4_pass_mat_drawable_88714F10(s, m))
        r = 1;
    m->drawable = r;
    return r;
}
