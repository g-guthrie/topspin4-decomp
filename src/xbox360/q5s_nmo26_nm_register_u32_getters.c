/* fn_887BFBA0: registers two named callbacks (fn_887BF7B8, fn_8879C2A0) with
 * the shared manager via fn_881E9B28, each with the u32 getter
 * ts4_get_u32_off0_881D3FD0 in the 24-byte by-value block (see
 * q5s_nmo19_nm_getter_arg_call.c). fn_ name kept: fk_022.c calls it.
 * Lever: the helper needs __forceinline; with it, the plain
 * ts4_str_release(t) gives the lwz r4 release form (the volatile read form
 * gives lwz r11 / subi r4,r11 here, 4 off).
 * Check: work/q5/tmp_nm/nmo26/chk.sh <src> fn_887BFBA0=0x887BFBA0 --flags "/Oc"
 */
#include "fam4_refstr.h"
typedef unsigned int u32;
#ifdef _MSC_VER
typedef unsigned int q5s_nmo26_rg_uptr;
#else
typedef unsigned long q5s_nmo26_rg_uptr;
#define __forceinline inline
#endif
typedef struct Q5sNmo26RgArg {
    q5s_nmo26_rg_uptr id;
    u32 pad[3];
    u32 ctx;
    u32 (*fn)(void *);
} Q5sNmo26RgArg;
extern u32 ts4_get_u32_off0_881D3FD0(void *p);
extern void fn_881E9B28(void *a, void *b, Q5sNmo26RgArg arg);
extern void ts4_assign_text_from_c_string(char **dst, const char *src);
extern void *lbl_88D41FC4;
extern const char lbl_880EECB8[];
extern const char lbl_880EECD0[];
extern void fn_887BF7B8(void);
extern void fn_8879C2A0(void);

static __forceinline void q5s_nmo26_rg_register(const char *name, void (*f)(void))
{
    char *t;
    Q5sNmo26RgArg arg;
    ts4_assign_text_from_c_string(&t, name);
    arg.id = (q5s_nmo26_rg_uptr)f;
    arg.ctx = 0;
    arg.fn = ts4_get_u32_off0_881D3FD0;
    fn_881E9B28(lbl_88D41FC4, &t, arg);
    ts4_str_release(t);
}

void fn_887BFBA0(void)
{
    q5s_nmo26_rg_register(lbl_880EECB8, fn_887BF7B8);
    q5s_nmo26_rg_register(lbl_880EECD0, fn_8879C2A0);
}
