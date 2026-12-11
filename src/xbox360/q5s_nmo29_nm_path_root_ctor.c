/*
 * 0x887CC248: constructor of the path-root object (the one fn_887CB978 tests): base ctor fn_8861B128,
 * clears +0x24, intermediate vtable lbl_880F84F0 with +0x224 copied from lbl_88D45B1C->+0x2a4, final
 * vtable lbl_880EA2B0, clears +0x35c/+0x360, constructs the pooled string at +0x364, clears +0x370 and
 * +0x374, and zeroes the 0x134-byte block at +0x228. fn_ name kept: fk_003.c and fk_003_1.c call
 * fn_887CC248.
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo29_nm_path_root_ctor.c
 *          fn_887CC248=0x887CC248 --flags /Oc   -> MATCH (ltcg)
 */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef unsigned int q5s_size_t;
void *memset(void *, int, q5s_size_t);
#pragma intrinsic(memset)
#else
#include <string.h>
#endif
typedef struct Q5sNmo29CcStr { u32 w[2]; } Q5sNmo29CcStr;
typedef struct Q5sNmo29CcSelf {
    const void *vt;             /* 0x000 */
    u8 pad04[0x24 - 4];
    u8 b24;                     /* 0x024 */
    u8 pad25[0x224 - 0x25];
    u32 f224;                   /* 0x224 */
    u8 block[0x134];            /* 0x228 */
    u32 f35c, f360;             /* 0x35c */
    Q5sNmo29CcStr root;         /* 0x364 */
    u32 pad36c;
    u8 b370;                    /* 0x370 */
    u8 pad371[3];
    u32 f374;                   /* 0x374 */
} Q5sNmo29CcSelf;
typedef struct Q5sNmo29CcGlob { u8 pad[0x2a4]; u32 f2a4; } Q5sNmo29CcGlob;
extern Q5sNmo29CcGlob *lbl_88D45B1C;
extern const void *lbl_880F84F0[];
extern const void *lbl_880EA2B0[];
extern void fn_8861B128(void *self);
extern void ts4_pool_str8_ctor_8816D1A8(Q5sNmo29CcStr *s);

Q5sNmo29CcSelf *fn_887CC248(Q5sNmo29CcSelf *self)
{
    fn_8861B128(self);
    self->b24 = 0;
    self->vt = lbl_880F84F0;
    self->f224 = lbl_88D45B1C->f2a4;
    self->vt = lbl_880EA2B0;
    self->f35c = 0;
    self->f360 = 0;
    ts4_pool_str8_ctor_8816D1A8(&self->root);
    self->b370 = 0;
    self->f374 = 0;
    memset(self->block, 0, sizeof(self->block));
    return self;
}
