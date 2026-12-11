/* Format a message into a temporary engine string and, when the owner is enabled (+0x2C4), store it into
 * the ref slot of `obj` (q5s_nmo24). Route: LTCG, /Oc, with cw8_ctx_forward_varargs.c as context so the
 * varargs formatter keeps its shape (the callers then reserve the original's larger frame).
 * Names kept as fn_: 88907570 and 889074A8 are called by name from existing sources. */
#include "fam4_refstr.h"
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sNmo24FsMgr Q5sNmo24FsMgr;
typedef struct Q5sNmo24FsMgrVt {
    void *m0, *m4, *m8, *mc;
    struct ts4_str_rep *(*nil)(Q5sNmo24FsMgr *m);   /* slot 4 (+0x10) */
} Q5sNmo24FsMgrVt;
struct Q5sNmo24FsMgr { Q5sNmo24FsMgrVt *vt; };
typedef struct Q5sNmo24FsOwner { u8 pad[0x2C4]; u8 enabled; } Q5sNmo24FsOwner;

extern Q5sNmo24FsMgr *fn_881519D0(void);
extern long ts4_forward_varargs_8819BEF0(long s, long fmt, ...);
extern void *ts4_refslot_get_or_create_881CECD0(void *key);
extern void fn_881C31D0(void *slot, void *text, u32 flags);
extern const char lbl_880D97F4[], lbl_880D97FC[], lbl_880D9808[], lbl_880D9860[];

/* 0x889073D8 */
void fn_889073D8(Q5sNmo24FsOwner *self, void *obj, u32 a, u32 b, u32 c)
{
    char *volatile s;
    Q5sNmo24FsMgr *m = fn_881519D0();
    s = (char *)(m->vt->nil(m) + 1);
    ts4_forward_varargs_8819BEF0((long)&s, (long)lbl_880D9808, lbl_880D9860, a, b, c);
    if (self->enabled)
        fn_881C31D0(ts4_refslot_get_or_create_881CECD0(obj), (void *)&s, 0);
    ts4_str_release(s);
}

/* 0x889074A8 */
void fn_889074A8(Q5sNmo24FsOwner *self, void *obj, u32 a, u32 b, u32 c)
{
    char *volatile s;
    Q5sNmo24FsMgr *m = fn_881519D0();
    s = (char *)(m->vt->nil(m) + 1);
    ts4_forward_varargs_8819BEF0((long)&s, (long)lbl_880D97FC, a, b, c);
    if (self->enabled)
        fn_881C31D0(ts4_refslot_get_or_create_881CECD0(obj), (void *)&s, 0);
    ts4_str_release(s);
}

/* 0x88907570 */
void fn_88907570(Q5sNmo24FsOwner *self, void *obj, u32 a, u32 b)
{
    char *volatile s;
    Q5sNmo24FsMgr *m = fn_881519D0();
    s = (char *)(m->vt->nil(m) + 1);
    ts4_forward_varargs_8819BEF0((long)&s, (long)lbl_880D97F4, a, b);
    if (self->enabled)
        fn_881C31D0(ts4_refslot_get_or_create_881CECD0(obj), (void *)&s, 0);
    ts4_str_release(s);
}
