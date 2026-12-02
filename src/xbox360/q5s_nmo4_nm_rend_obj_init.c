/* 0x88747E58: initialiser of an object in the render code range (role not yet known): runs the base initialiser 0x88222D28, sets the two indices at
 * +0x3C/+0x40 to -1, clears the word at +0x114 and the 8-byte value at +0x118 (whose low word +0x11C is cleared first,
 * as a separate word store), then initialises the sub-object at +0x120 (0x88744C70).
 * Match (nmo4 2026-12-02, plain /Oc; LTCG /Oc with pp1_pool_primer.c also matches): indices first, then the +0x114
 * clear stored through a pointer to the field (lever N). The best plain statement order was 4 off. */
#ifndef _MSC_VER
#define __int64 long long
#endif
typedef struct RendObj_Value {
    union {
        __int64 q;
        struct { int hi; int lo; } w;
    } u;
} RendObj_Value;
typedef struct RendObj {
    char base[0x3c];
    int index0;               /* +0x03C */
    int index1;               /* +0x040 */
    char pad044[0x114 - 0x44];
    int f114;                 /* +0x114 */
    RendObj_Value value;      /* +0x118 */
    char tail[1];             /* +0x120 */
} RendObj;

extern void fn_88222D28(void *self);   /* base initialiser, not matched yet */
extern void fn_88744C70(void *tail);   /* sub-object initialiser, not matched yet */

RendObj *ts4_rend_obj_init_88747E58(RendObj *o)
{
    fn_88222D28(o);
    o->index0 = -1;
    o->index1 = -1;
    {
        int *p = &o->f114;
        *p = 0;
    }
    o->value.u.w.lo = 0;
    o->value.u.q = 0;
    fn_88744C70(o->tail);
    return o;
}
