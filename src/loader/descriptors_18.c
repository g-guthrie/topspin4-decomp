#ifdef _MSC_VER
extern void *memset(void *, int, unsigned);
#pragma intrinsic(memset)
#else
#include <string.h>
#endif
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
#else
typedef unsigned long long ts4_u64;
#endif
typedef struct {
    int f0; int f4; int f8; int fc; void *f10; int f14; int f18; int f1c; int f20; void *f24; ts4_u64 f28;
} Desc;
extern Desc lbl_8352FCC4;
extern unsigned lbl_8352FCF4;
extern char lbl_83001040[];
extern int ts4l_static_singleton_o1_83117FE0(int *p);
struct ts4l_fval;
extern int ts4l_set_float_prop_83103DF0(void *, unsigned, struct ts4l_fval *);
extern Desc lbl_83527DC8;
extern unsigned lbl_835311A4;
extern char lbl_8300288C[];
extern int ts4l_if_call_seq_lbl_835303E0_831095C0(int *p);
extern void fn_83142F58(void);

Desc *fn_83103E58(int *flag)
{
    if ((lbl_8352FCF4 & 1) == 0) {
        lbl_8352FCF4 |= 1;
        lbl_8352FCC4.f4 = 0;
        lbl_8352FCC4.f8 = 0xa8;
        lbl_8352FCC4.fc = 0;
        lbl_8352FCC4.f10 = lbl_83001040;
        lbl_8352FCC4.f14 = 0x4;
        lbl_8352FCC4.f18 = ts4l_static_singleton_o1_83117FE0(flag);
        lbl_8352FCC4.f1c = 0;
        lbl_8352FCC4.f20 = 0;
        lbl_8352FCC4.f24 = (void *)ts4l_set_float_prop_83103DF0;
        memset(&lbl_8352FCC4.f28, 0, 8);
    }
    *flag = 1;
    return &lbl_8352FCC4;
}

Desc *fn_83143510(int *flag)
{
    if ((lbl_835311A4 & 1) == 0) {
        lbl_835311A4 |= 1;
        lbl_83527DC8.f4 = 0;
        lbl_83527DC8.f8 = 0x4;
        lbl_83527DC8.fc = 0;
        lbl_83527DC8.f10 = lbl_8300288C;
        lbl_83527DC8.f14 = 0x5;
        lbl_83527DC8.f18 = ts4l_if_call_seq_lbl_835303E0_831095C0(flag);
        lbl_83527DC8.f1c = 0;
        lbl_83527DC8.f20 = 0;
        lbl_83527DC8.f24 = (void *)fn_83142F58;
        memset(&lbl_83527DC8.f28, 0, 8);
    }
    *flag = 1;
    return &lbl_83527DC8;
}
