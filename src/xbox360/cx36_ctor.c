/* CX36: in-place constructors of the 0x42C-0x440 byte flagged object family (Swing_DLL.xex 0x8893xxxx).
   Same shape as cx33_ctor.c: embedded sub-object at +4, flags at +0x414.. */
#include "flagged_ctor.h"

#if 0 /* near miss, not byte-identical */
/* 0x88935018 */
void ts4_flagged_object_ctor_n_88935018(Cx36Flagged *o)
{
    CX36_COMMON(0)
    o->vtbl = lbl_880D5B7C;
    lbl_88C6B4AC = 7;
}
#endif
/* 0x88936370: byte at +0x42c */
void ts4_flagged_object_ctor_b_88936370(Cx36Flagged *o)
{
    CX36_COMMON(0)
    o->vtbl = lbl_880D5CDC;
    o->x42c.b42c = 0;
    lbl_88C6B4AC = 7;
}
#if 0 /* near miss, not byte-identical */
/* 0x88936538: word at +0x42c */
void ts4_flagged_object_ctor_w_88936538(Cx36Flagged *o)
{
    CX36_COMMON(0)
    o->x42c.w42c = 0;
    o->vtbl = lbl_880D5CCC;
    lbl_88C6B4AC = 7;
}
#endif
/* 0x889363E0: word at +0x42c and byte at +0x430 */
void ts4_flagged_object_ctor_wb_889363E0(Cx36Flagged *o)
{
    CX36_COMMON(0)
    o->vtbl = lbl_880D5EC8;
    o->x42c.w42c = 0;
    o->x430.b430 = 0;
    lbl_88C6B4AC = 7;
}
#if 0 /* near miss, not byte-identical */
/* 0x88936668: word at +0x42c and halfword at +0x430 */
void ts4_flagged_object_ctor_wh_88936668(Cx36Flagged *o)
{
    CX36_COMMON(0)
    o->x42c.w42c = 0;
    o->x430.h430 = 0;
    o->vtbl = lbl_880D5B8C;
    lbl_88C6B4AC = 7;
}
#endif
#if 0 /* near miss, not byte-identical */
/* 0x889370D0: pointer to a shared table at +0x42c */
void ts4_flagged_object_ctor_p_889370D0(Cx36Flagged *o)
{
    CX36_COMMON(0)
    o->vtbl = lbl_880D5C40;
    o->x42c.p42c = lbl_880D5C04;
    lbl_88C6B4AC = 7;
}
#endif
