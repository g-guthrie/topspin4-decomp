/* Swing_DLL.xex 0x884B5700. The diagnostic at 0x880892F8 identifies
   the child pivot. Compare both transformed pivots before moving body A. */
#include "ts4_vector.h"
typedef unsigned long Word;
typedef void (*Report)(Word, Word, Word, void *, const char *, Word);
typedef void (*SetVector)(Word, Word);

extern float lbl_880038E4;
extern __vector4 lbl_8803E670;
extern char lbl_8808925C[], lbl_880892F8[];
extern Word lbl_88CAD340;
int fn_884B5508(Word, void *, void *);
void fn_8841CBF8(void *, char *, Word);
Word ts4_if_get_u32_off8_8841D058(Word, Word);
struct Obj;
void ts4_ref_holder_dtor_8841D638(struct Obj *);
void ts4_transform_point_88420E00(__vector4 *, const __vector4 *, const __vector4 *);
Word ts4_get_u32_offd0_88473638(Word, Word);
void fn_88474120(Word);

Word fn_884B5700(Word result, Word constraint, float distance, float blend)
{
    Word localB[4], localA[4];
    float length[2];
    char message[512];
    Word holder[3], worldB[4], position[4], worldA[4];
    Word a, b, reporter;
    __vector4 pivot, delta, target, scale, remainder;
    float tolerance;

    if (fn_884B5508(constraint, localA, localB) == 0) {
        pivot = *(__vector4 *)localA;
        __stvewx(__vmsum3fp(pivot, pivot), length, 0);
        tolerance = lbl_880038E4;
        if (length[0] > tolerance) {
            fn_8841CBF8(holder, message, 512);
            ts4_if_get_u32_off8_8841D058((Word)holder, (Word)lbl_880892F8);
            reporter = lbl_88CAD340;
            (*(Report **)reporter)[3](reporter, 1, 2881093632UL | 24063, message, lbl_8808925C, 261);
            ts4_ref_holder_dtor_8841D638((struct Obj *)holder);
        }
        b = *(Word *)(constraint + 24);
        a = *(Word *)(constraint + 20);
        ts4_transform_point_88420E00((__vector4 *)worldB, (const __vector4 *)(b + 224), (const __vector4 *)localB);
        ts4_transform_point_88420E00((__vector4 *)worldA, (const __vector4 *)(a + 224), (const __vector4 *)localA);
        target = *(__vector4 *)worldB;
        delta = __vsubfp(target, *(__vector4 *)worldA);
        __stvewx(__vmsum3fp(delta, delta), length, 0);
        if (length[0] > distance * distance) {
            scale = __vspltw(__lvlx(&blend, 0), 0);
            scale = __vspltw(scale, 0);
            remainder = __vsubfp(lbl_8803E670, scale);
            *(__vector4 *)position = __vmaddfp(scale, *(__vector4 *)(b + 272), __vmulfp(remainder, target));
            ts4_get_u32_offd0_88473638(a, (Word)position);
            fn_88474120(a);
            (*(SetVector **)(a + 208))[16](a + 208, b + 416);
            fn_88474120(a);
            (*(SetVector **)(a + 208))[17](a + 208, b + 432);
            *(unsigned char *)result = 1;
            return result;
        }
    }
    *(unsigned char *)result = 0;
    return result;
}
