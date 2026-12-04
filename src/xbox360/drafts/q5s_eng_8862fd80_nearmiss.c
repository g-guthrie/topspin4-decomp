/* nmo8 2026-12-02: still 7 off. Tried AH: a volatile read of full.p and a volatile full struct give 11 (the load goes to r31 and is scheduled late); an early volatile read gives 11; volatile tmp.p or s.p gives 7; char *volatile fp gives 21. */
/* nearmiss: 7 off; same blocker as drafts/q5s_eng_8862fcd0_nearmiss.c: target loads full.p into a saved reg (lwz r29) then mr r6,r29, ours lwz r6 then mr r31,r6 (plus arg-move order). Insensitive to inline helper param, local scoping, direct full.p. Both sisters share it, so one source idiom fixes both. */
/* File-system mount: look up "<root><path>" through the device (eng subsystem, Q5S round 3;
 * string helpers from me_ts4_text_construct_cstr_88152D58.c and cl2_c.c, lookup 0x8861AB10 from fk_018.c). */
typedef unsigned int u32;
typedef struct Ts4Text { char *p; char *last; char *end; } Ts4Text;
typedef struct Ts4MountHandle { u32 h; } Ts4MountHandle;

extern Ts4Text *ts4_assign_formatted_text(Ts4Text *t, const char *s);                       /* string(const char *) */
extern void fn_8816CAA0(Ts4Text *t, const char *s);                                          /* assign */
extern Ts4Text *ts4_bstr_concat_rev_881640A8(Ts4Text *self, const char *s, const Ts4Text *a); /* s + a */
extern void *ts4_if_call_seq_u32_off0_8816D140(Ts4Text *self, const Ts4Text *src);          /* copy */
extern void ts4_destroy_owned_object(void *p);

typedef struct Ts4FsMount3 {
    char pad_000[0x24];
    char root[0x200];                            /* +0x24 */
    void *dev;                                   /* +0x224 */
} Ts4FsMount3;

extern Ts4MountHandle *ts4_if_get_u32_off0_8861AB10(Ts4MountHandle *out, void *dev, Ts4FsMount3 *m, const char *name,
                                                     u32 a, u32 b);

/* 0x8862FD80: a drive-qualified path loses "X:\" when a root is set; argument `unused` is not read. */
Ts4MountHandle *ts4_fs_mount_lookup_8862FD80(Ts4MountHandle *ret, Ts4FsMount3 *m, const char **path, u32 a, u32 unused,
                                             u32 b)
{
    Ts4Text s;
    Ts4Text tmp;
    Ts4Text full;
    char *fp;
    (void)unused;
    ts4_assign_formatted_text(&s, *path);
    if (m->root[0] && (*path)[1] == ':')
        fn_8816CAA0(&s, *path + 3);
    ts4_if_call_seq_u32_off0_8816D140(&full, ts4_bstr_concat_rev_881640A8(&tmp, m->root, &s));
    ts4_destroy_owned_object(tmp.p);
    fp = full.p;
    ts4_if_get_u32_off0_8861AB10(ret, m->dev, m, fp, a, b);
    ts4_destroy_owned_object(fp);
    ts4_destroy_owned_object(s.p);
    return ret;
}
