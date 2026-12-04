/* nearmiss: 35 off (2 real: one extra instruction shifts the tail); blocker: (1) the 4x-unrolled loop's induction
 * base. Target `addi r11,r4,0x20` (= &rules[i+2].uses); indexed `rules[i]` gives r4+8, any named element pointer
 * (`r = rules + i`, inline helper parameter) gives r4+0x14; no form tried gives 0x20. (2) the remainder loop alone
 * has `clrrwi r10,r10,0` before the decrement (late-removed reload); an inline accessor on the decrement puts it
 * in all five bodies, no accessor in none. About 40 forms tried (index/pointer/inline helpers, C and C++, /Oc or not). */
/* Swing_DLL.xex 0x88922D08: for each rule {from, to, uses}: when *value equals `from`, optionally (mode 1) use up one
 * remaining use, and when no uses remain replace *value with `to`. */
typedef unsigned int u32;
typedef struct Q5sGlueRemap_Rule { float from; float to; int uses; } Q5sGlueRemap_Rule;
static __inline int *q5s_glue_remap_uses(Q5sGlueRemap_Rule *r) { return &r->uses; }
static __inline Q5sGlueRemap_Rule *q5s_at(Q5sGlueRemap_Rule *r, u32 i) { return &r[i]; }
static __inline void q5s_apply(float *value, Q5sGlueRemap_Rule *r, int mode) {
    if (*value == r->from) {
        if (mode == 1 && r->uses > 0) r->uses--;
        if (r->uses == 0) *value = r->to;
    }
}
void ts4_glue_remap_value_88922D08(float *value, Q5sGlueRemap_Rule *rules, int count, int mode)
{
    u32 i;
    if (rules == 0) return;
    for (i = 0; i < (u32)count; i++) {
        if (*value == rules[i].from) {
            if (mode == 1 && rules[i].uses > 0) rules[i].uses--;
            if (rules[i].uses == 0) *value = rules[i].to;
        }
    }
}
