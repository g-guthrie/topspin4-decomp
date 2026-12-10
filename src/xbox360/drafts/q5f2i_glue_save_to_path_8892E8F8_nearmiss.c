/* nearmiss: 1 off (no perm run). The original keeps an unsigned null test of the stack directory buffer
 * (addi r11,r1,0x80; cmplwi cr6,r11,0; beq) around the make-directory block. Every pointer/unsigned
 * spelling tried folds away (3 instructions short): plain, != 0, (u32), inline predicate, wrapper struct
 * member, identity accessor, pointer local written through its address, copy helper return value.
 * The `(int)dir` cast below is only a placeholder: it keeps the test, but as cmpwi (the 1 differing word).
 * Solved: text objects are 12 bytes (16 moves the slots by 8); file refs come back through a hidden
 * out pointer and are copied to the kept ref.
 * Swing_DLL.xex 0x8892E8F8 (glue): save a container to a path. fs defaults to lbl_88D45B1C+0x224. If the
 * file system does not report the path as flat (vslot 17), copy the directory part (up to the last '\\')
 * into a 0x200 buffer, create it (vslot 16 with a text object) and open through vslot 13 with a text
 * path; else open through vslot 10. Mode 2. With a file: write (88925640), release via owner, return
 * the write result; else 0. Plain route. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct File File;
typedef struct FileRef { File *file; } FileRef;
typedef struct Owner Owner;
typedef struct OwnerVt { void *slot[22]; void (*release)(Owner *o, FileRef *ref); } OwnerVt;
struct Owner { OwnerVt *vt; };
struct File { void *vt; Owner *owner; };
typedef struct Text { char *p; u32 w[2]; } Text;
typedef struct Fs Fs;
typedef struct FsVt {
    void *slot[10];
    FileRef *(*open)(FileRef *out, Fs *fs, const char *name, u32 mode, u32 a);
    void *slot11[2];
    FileRef *(*open_text)(FileRef *out, Fs *fs, Text *name, u32 mode, u32 a);
    void *slot14[2];
    void (*make_dir)(Fs *fs, Text *dir);
    u8 (*is_flat)(Fs *fs, const char *name);
} FsVt;
struct Fs { FsVt *vt; };
typedef struct Root { char p0[0x224]; Fs *fs; } Root;
extern Root *lbl_88D45B1C;
char *fn_885647D0(const char *s, int ch);
void ts4_assign_formatted_text(Text *t, const char *s);
void ts4_destroy_owned_object(void *p);
int fn_88925640(void *self, File *file);
int fn_8892E8F8(void *self, const char *path, Fs *fs);
static __forceinline u8 nonnull(const char *p) { return p != 0; }
static __inline int nn2(const char *p) { if (p) return 1; return 0; }
static __forceinline char *copy_n(char *dst, const char *src, u32 n)
{
    char *d = dst;
    char *e = dst + n;
    while (d != e && *src != 0)
        *d++ = *src++;
    *d = 0;
    return dst;
}
int fn_8892E8F8(void *self, const char *path, Fs *fs)
{
    FileRef ref;
    FileRef tmp;
    if (fs == 0)
        fs = lbl_88D45B1C->fs;
    ref.file = 0;
    if (!fs->vt->is_flat(fs, path)) {
        char dir[0x200];
        Text t;
        Text u;
        copy_n(dir, path, fn_885647D0(path, '\\') - path);
        if ((int)dir) {
            ts4_assign_formatted_text(&t, dir);
            fs->vt->make_dir(fs, &t);
            ts4_destroy_owned_object(t.p);
        }
        ts4_assign_formatted_text(&u, path);
        ref = *fs->vt->open_text(&tmp, fs, &u, 2, 0);
        ts4_destroy_owned_object(u.p);
    } else {
        ref = *fs->vt->open(&tmp, fs, path, 2, 0);
    }
    if (ref.file) {
        int r = fn_88925640(self, ref.file);
        ref.file->owner->vt->release(ref.file->owner, &ref);
        return r;
    }
    return 0;
}
