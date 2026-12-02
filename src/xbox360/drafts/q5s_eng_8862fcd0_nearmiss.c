/* nmo4 2026-12-02: still 2 off (plain and LTCG /Oc + pp1). Tried query(dev, full.p) without the local (17), fp via a pointer to full.p (lever A+), fp assigned inside the call, arg copy local, casts, local device pointer: all 2; full.p = fp write-back (13), struct copy of full (21). */
/* nearmiss: 2 off; regalloc copy direction only: target loads full.p into r31 then mr r4,r31, ours lwz r4 then mr r31,r4. Insensitive to C vs C++ (dtor + virtual Query), local scoping/decl order, void* types; perm_auto 80 candidates baseline. Retry with a matched sister (0x8862FD80 family) that shows the original local form. */
/* File-system mount: build "<root><path>" as an engine string and pass it to the device
 * (eng subsystem, Q5S round 3; string helpers from me_ts4_text_construct_cstr_88152D58.c and cl2_c.c). */
typedef struct Ts4Text { char *p; char *last; char *end; } Ts4Text;

extern Ts4Text *ts4_assign_formatted_text(Ts4Text *t, const char *s);                       /* string(const char *) */
extern void fn_8816CAA0(Ts4Text *t, const char *s);                                          /* assign */
extern Ts4Text *ts4_bstr_concat_rev_881640A8(Ts4Text *self, const char *s, const Ts4Text *a); /* s + a */
extern void *ts4_if_call_seq_u32_off0_8816D140(Ts4Text *self, const Ts4Text *src);          /* copy */
extern void ts4_destroy_owned_object(void *p);

struct Ts4FsDevice2;
typedef struct Ts4FsDevice2Vtbl {
    void *slots[19];
    int (*query)(struct Ts4FsDevice2 *self, const char *path);   /* +0x4C */
} Ts4FsDevice2Vtbl;
typedef struct Ts4FsDevice2 { const Ts4FsDevice2Vtbl *vt; } Ts4FsDevice2;

typedef struct Ts4FsMount2 {
    char pad_000[0x24];
    char root[0x200];                            /* +0x24 */
    Ts4FsDevice2 *dev;                           /* +0x224 */
} Ts4FsMount2;

/* 0x8862FCD0: like 0x88613DF8 but with engine strings; a drive-qualified path loses "X:\" when a root is set. */
int ts4_fs_mount_query_8862FCD0(Ts4FsMount2 *m, const char **path)
{
    Ts4Text s;
    Ts4Text tmp;
    Ts4Text full;
    char *fp;
    int r;
    ts4_assign_formatted_text(&s, *path);
    if (m->root[0] && (*path)[1] == ':')
        fn_8816CAA0(&s, *path + 3);
    ts4_if_call_seq_u32_off0_8816D140(&full, ts4_bstr_concat_rev_881640A8(&tmp, m->root, &s));
    ts4_destroy_owned_object(tmp.p);
    fp = full.p;
    r = m->dev->vt->query(m->dev, fp);
    ts4_destroy_owned_object(fp);
    ts4_destroy_owned_object(s.p);
    return r;
}
