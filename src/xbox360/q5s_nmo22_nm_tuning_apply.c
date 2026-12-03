/* 0x881CC8C0: save the five published tuning floats (lbl_88D45A34,
 * lbl_88C69CB4..CC0) into +0x38..+0x48, then republish them advanced by the
 * object's rates at +0x24..+0x34 (first one added, the rest multiplied),
 * returning 1. The inverse of ts4_publish_tuning_floats_881CC958. The new
 * values must be computed from the saved copies (o->s*), not the globals.
 * LTCG, /Oc. */
extern float lbl_88D45A34, lbl_88C69CB4, lbl_88C69CB8, lbl_88C69CBC, lbl_88C69CC0;
typedef struct Q5sNmo22TaObj {
    char pad[0x24];
    float r0, r1, r2, r3, r4;   /* +0x24 */
    float s0, s1, s2, s3, s4;   /* +0x38 */
} Q5sNmo22TaObj;
int ts4_apply_tuning_floats_881CC8C0(Q5sNmo22TaObj *o)
{
    o->s0 = lbl_88D45A34;
    o->s1 = lbl_88C69CB4;
    o->s2 = lbl_88C69CB8;
    o->s3 = lbl_88C69CBC;
    o->s4 = lbl_88C69CC0;
    lbl_88D45A34 = o->r0 + o->s0;
    lbl_88C69CB4 = o->r1 * o->s1;
    lbl_88C69CB8 = o->r2 * o->s2;
    lbl_88C69CBC = o->r3 * o->s3;
    lbl_88C69CC0 = o->r4 * o->s4;
    return 1;
}
