/* nearmiss: 12 off (perm not run); frame only. Target frame is 0xd0 with the handle at 0x70 and the two
 * text objects at 0x78/0x88: 0x20 bytes of never-touched small locals sit below the handle (probably four
 * dead 8-byte handle temporaries). This draft has frame 0xb0 (handle 0x50, texts 0x58/0x68); every
 * instruction other than the 12 stack offsets and the stwu/addi frame size matches (plain route, /Oc).
 * Tried: dead arrays, dead struct copies, inline sinks, empty C++ tag temporaries (all removed);
 * a {pad[8]; handle} struct gets the frame size right but is sorted after the 12-byte texts.
 * Swing_DLL.xex 0x888DEE50 (world): save a table to `path` (or to the first unused numbered name),
 * removing an existing file first. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Str { char *first, *last, *cap; } Str;
typedef struct Fs Fs;
typedef struct Res Res;
typedef struct Owner Owner;
typedef struct Handle { Res *p; } Handle;
typedef struct OwnerVt {
    void *s00[22];
    void (*release)(Owner *self, Handle *h);   /* +0x58 */
} OwnerVt;
struct Owner { OwnerVt *vt; };
struct Res { u32 w0; Owner *owner; };
typedef struct FsVt {
    void *s00[13];
    Handle *(*open)(Handle *out, Fs *self, Str *path, u32 mode, u32 flag); /* +0x34 */
    void *s38;
    void (*remove)(Fs *self, Str *path);       /* +0x3c */
    void *s40;
    u8 (*exists)(Fs *self, const char *path);  /* +0x44 */
} FsVt;
struct Fs { FsVt *vt; };
typedef struct Engine { char pad[0x224]; Fs *fs; } Engine;
typedef struct Self { char pad[0x1c]; void *table; } Self;
extern Engine *lbl_88D45B1C;
extern char lbl_88D4C3E8[];
extern const char lbl_880D8E4C[];
extern int ts4_format_text(char *out, u32 size, const char *fmt, ...);
extern void ts4_assign_formatted_text(Str *dst, const char *text);
extern void ts4_destroy_owned_object(void *p);
extern u32 ts4_glue_table_save_88871040(void *table, Res *res);

u32 fn_888DEE50(Self *self, const char *path)
{
    Fs *fs = lbl_88D45B1C->fs;
    u32 r = 0;
    Handle h;
    Str s1;
    Str s2;
    if (path == 0) {
        const char *fmt = lbl_880D8E4C;
        char *buf = lbl_88D4C3E8;
        int i = 0;
        do {
            ts4_format_text(buf, 0x400, fmt, i);
            i++;
        } while (fs->vt->exists(fs, buf));
        path = buf;
    }
    if (fs->vt->exists(fs, path)) {
        ts4_assign_formatted_text(&s1, path);
        fs->vt->remove(fs, &s1);
        ts4_destroy_owned_object(s1.first);
    }
    ts4_assign_formatted_text(&s2, path);
    fs->vt->open(&h, fs, &s2, 2, 0);
    ts4_destroy_owned_object(s2.first);
    if (h.p)
        r = ts4_glue_table_save_88871040(self->table, h.p);
    h.p->owner->vt->release(h.p->owner, &h);
    return r;
}
