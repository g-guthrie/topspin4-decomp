/* 0x881E1BB0: registers three named property delegates through fn_881ED178.
 * Each delegate is an 8-byte {fn, ctx} pair passed by value (ld r4/r5/r6);
 * the three per-call temporaries live in one block-scoped struct so they get
 * contiguous slots 0x60/0x68/0x70 (frame 0x90). The middle delegate is left
 * uninitialized in the original (C4700 is expected). */
#include "fam4_refstr.h"

typedef union Q5sNmo27RpDelegate {
    struct { void *fn; void *ctx; } s;
    unsigned long long q;
} Q5sNmo27RpDelegate;

extern const char lbl_880E8B1C[];
extern const char lbl_880E8B2C[];
extern const char lbl_880E8B38[];
extern void ts4_call_seq_fn_881E19C0_881E1B18(void);
extern void ts4_call_seq_fn_881E19C0_881E1B40(void);
extern void ts4_if_get_u32_off10_881E1B68(void);
extern void ts4_get_u32_off0_881D3FD0(void);
extern void ts4_assign_text_from_c_string(char **dst, const char *src);
extern void fn_881ED178(char **name, Q5sNmo27RpDelegate get,
                        Q5sNmo27RpDelegate set, Q5sNmo27RpDelegate extra);

#define Q5S_NMO27_RP_REG(lbl, getter)                                      \
    ts4_assign_text_from_c_string(&name, lbl);                             \
    {                                                                      \
        struct { Q5sNmo27RpDelegate get, set, extra; } d;                  \
        d.get.s.fn = (void *)getter;                                       \
        d.extra.s.fn = 0;                                                  \
        d.extra.s.ctx = (void *)ts4_get_u32_off0_881D3FD0;                 \
        fn_881ED178(&name, d.get, d.set, d.extra);                         \
    }                                                                      \
    ts4_str_release(name)

void ts4_register_three_props_881E1BB0(void)
{
    char *name;
    Q5S_NMO27_RP_REG(lbl_880E8B1C, ts4_call_seq_fn_881E19C0_881E1B18);
    Q5S_NMO27_RP_REG(lbl_880E8B2C, ts4_call_seq_fn_881E19C0_881E1B40);
    Q5S_NMO27_RP_REG(lbl_880E8B38, ts4_if_get_u32_off10_881E1B68);
}
