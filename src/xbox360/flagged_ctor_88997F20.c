/* 0x88997F20: Initialize the flagged object with the byte at +0x42c cleared. */
#include "flagged_ctor.h"

extern char lbl_880D2A90[];

void ts4_flagged_object_ctor_b_88997F20(Cx36Flagged *o)
{
    CX36_COMMON(0)
    o->vtbl = lbl_880D2A90;
    o->x42c.b42c = 0;
    lbl_88C6B4AC = 7;
}
