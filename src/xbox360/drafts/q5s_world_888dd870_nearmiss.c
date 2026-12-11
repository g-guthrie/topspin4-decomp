/* nmo6 2026-12-02: still 2 (check: --flags /Oc /DV=1 as one --flags list; the quoted "/Oc /DV=1" gives 64 off). Grid of self->archive store via pointer/address-taken copy x W variants (0-9: file local, zero args via address-taken local or memset array) and /O1 /Os /Ot /Ob1: no gain. */
/* nearmiss: 2 off with /Oc /DV=1 (LTCG; context pr3_file_io.c cx41_b.c pp1_pool_primer.c); blocker: scheduler places `li r6,0` before the sub.vt->reset slot load (target: lwz fn; li r6); C/C++ virtual/local-fnptr/arg-type variants and perm_auto (102 candidates) give the same */
/* 0x888DD870: open a world package: remember path and file system, create the archive for the path,
 * mount it, and when its index file opens, reset the sub-object, notify the index owner and visit the table. */
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Q5sWorldPkg_Fs Q5sWorldPkg_Fs;
typedef struct Q5sWorldPkg_Sub Q5sWorldPkg_Sub;
typedef struct Q5sWorldPkg_Owner Q5sWorldPkg_Owner;
typedef struct Q5sWorldPkg_File Q5sWorldPkg_File;
typedef struct Q5sWorldPkg_Ref { Q5sWorldPkg_File *file; } Q5sWorldPkg_Ref;

typedef struct Q5sWorldPkg_FsVt {
    void (*destroy)(Q5sWorldPkg_Fs *self, int flags);                                             /* +0x00 */
    void *s1[4];
    void (*close)(Q5sWorldPkg_Fs *self);                                                          /* +0x14 */
    void *s6[4];
    Q5sWorldPkg_Ref *(*open)(Q5sWorldPkg_Ref *out, Q5sWorldPkg_Fs *self, const char *path, int mode, int flags); /* +0x28 */
    void *s11[12];
    void (*mount)(Q5sWorldPkg_Fs *self, Q5sWorldPkg_File *file, const char *path, u8 flag);       /* +0x5C */
} Q5sWorldPkg_FsVt;
struct Q5sWorldPkg_Fs {
    const Q5sWorldPkg_FsVt *vt;
    char pad4[0x20];
    u8 is_default;       /* +0x24 */
};

typedef struct Q5sWorldPkg_OwnerVt {
    void *s0[22];
    void (*on_open)(Q5sWorldPkg_Owner *self, Q5sWorldPkg_Ref *ref);   /* +0x58 */
} Q5sWorldPkg_OwnerVt;
struct Q5sWorldPkg_Owner { const Q5sWorldPkg_OwnerVt *vt; };
struct Q5sWorldPkg_File {
    void *unk0;
    Q5sWorldPkg_Owner *owner;
};

typedef struct Q5sWorldPkg_SubVt {
    void *s0[15];
    void (*reset)(Q5sWorldPkg_Sub *self, Q5sWorldPkg_File *file, u32 a, int b, int c, int d);   /* +0x3C */
} Q5sWorldPkg_SubVt;
struct Q5sWorldPkg_Sub { const Q5sWorldPkg_SubVt *vt; };

typedef struct Q5sWorldPkg_Self {
    char pad0[8];
    Q5sWorldPkg_Sub sub;          /* +0x08 */
    char padC[0x50];
    Q5sWorldPkg_Fs *archive;      /* +0x5C */
    Q5sWorldPkg_Fs *fs;           /* +0x60 */
    char path[0x200];             /* +0x64 */
    u8 flag264;                   /* +0x264 */
} Q5sWorldPkg_Self;

typedef struct Q5sWorldPkg_Globals {
    char pad0[0x220];
    Q5sWorldPkg_Fs *default_fs;   /* +0x220 */
    char pad224[0x98];
    u32 unk2BC;                   /* +0x2BC */
} Q5sWorldPkg_Globals;

extern Q5sWorldPkg_Globals *lbl_88D45B1C;
extern const char lbl_880D8DD8[];
extern Q5sWorldPkg_Fs *ts4_archive_create_for_path_88623190(const char *path, Q5sWorldPkg_Fs *fs);
extern void ts4_visit_rel_table_888DB010(char *self);

void ts4_world_package_open_888DD870(Q5sWorldPkg_Self *self, const char *path, Q5sWorldPkg_Fs *fs)
{
    Q5sWorldPkg_Ref probe;
    Q5sWorldPkg_Ref index;
    Q5sWorldPkg_Fs *arc;
    void (*mount)(Q5sWorldPkg_Fs *self, Q5sWorldPkg_File *file, const char *path, u8 flag);
    Q5sWorldPkg_Ref *(*open)(Q5sWorldPkg_Ref *out, Q5sWorldPkg_Fs *self, const char *path, int mode, int flags);
    char *d = self->path;
    char *end = d + 0x1FF;
    const char *s = path;

    while (d != end && *s != 0)
        *d++ = *s++;
    *d = 0;
    self->fs = fs;
    fs->vt->open(&probe, fs, path, 1, 0);
    if (probe.file == 0)
        return;
    arc = ts4_archive_create_for_path_88623190(path, fs);
#if V == 1
    mount = arc->vt->mount;
    arc->is_default = fs == lbl_88D45B1C->default_fs;
    mount(arc, probe.file, path, self->flag264);
    open = arc->vt->open;
    open(&index, arc, lbl_880D8DD8, 1, 0);
#else
    arc->is_default = fs == lbl_88D45B1C->default_fs;
    arc->vt->mount(arc, probe.file, path, self->flag264);
    arc->vt->open(&index, arc, lbl_880D8DD8, 1, 0);
#endif
    if (index.file != 0) {
        self->archive = arc;
#if W == 4
        {
            Q5sWorldPkg_Sub *sub = &self->sub;
            const Q5sWorldPkg_SubVt *vt = sub->vt;
            vt->reset(sub, index.file, lbl_88D45B1C->unk2BC, 0, 0, 0);
        }
#elif W == 5
        {
            Q5sWorldPkg_Globals *g;
            const Q5sWorldPkg_SubVt *vt = self->sub.vt;
            g = lbl_88D45B1C;
            vt->reset(&self->sub, index.file, g->unk2BC, 0, 0, 0);
        }
#elif W == 6
        {
            void (*reset)(Q5sWorldPkg_Sub *self, Q5sWorldPkg_File *file, u32 a, int b, int c, int d);
            Q5sWorldPkg_Globals *g = lbl_88D45B1C;
            reset = self->sub.vt->reset;
            reset(&self->sub, index.file, g->unk2BC, 0, 0, 0);
        }
#elif W == 1
        {
            void (*reset)(Q5sWorldPkg_Sub *self, Q5sWorldPkg_File *file, u32 a, int b, int c, int d) = self->sub.vt->reset;
            reset(&self->sub, index.file, lbl_88D45B1C->unk2BC, 0, 0, 0);
        }
#elif W == 2
        {
            Q5sWorldPkg_Sub *sub = &self->sub;
            sub->vt->reset(sub, index.file, lbl_88D45B1C->unk2BC, 0, 0, 0);
        }
#elif W == 3
        {
            const Q5sWorldPkg_SubVt *vt = self->sub.vt;
            u32 a = lbl_88D45B1C->unk2BC;
            vt->reset(&self->sub, index.file, a, 0, 0, 0);
        }
#else
        self->sub.vt->reset(&self->sub, index.file, lbl_88D45B1C->unk2BC, 0, 0, 0);
#endif
        index.file->owner->vt->on_open(index.file->owner, &index);
        ts4_visit_rel_table_888DB010((char *)self);
        arc->vt->close(arc);
        return;
    }
    arc->vt->close(arc);
    arc->vt->destroy(arc, 1);
}
