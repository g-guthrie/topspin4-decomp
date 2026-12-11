/* Swing_DLL.xex 0x888CCFF0 (world): build "<descriptor name><kind name><4-char suffix lbl_880D3BA0>" in a
 * fixed string (name is the self-relative string at descriptor +0x2C, default lbl_880C1320), open it
 * through the context's file system (+0x5C, vslot 10); when found, load the embedded body (+0x10, vslot
 * 15) from it, register the body under descriptor +0x20, create the class 0x0C95326E object from the
 * registry, bind it to the descriptor (vslot 3), push it on the manager list (lbl_88D4592C+0x28) and
 * release the file through its owner. Plain route.
 * Codegen note: the registry create helper is `f == 0 ? 0 : f->create()` (null arm first). */
#ifndef _MSC_VER
#define __forceinline inline
#include <string.h>
#else
extern unsigned int strlen(const char *);
#pragma intrinsic(strlen)
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct SBuf { char *p; u32 w[0x45]; } SBuf;
typedef struct File File;
typedef struct FileRef { File *file; u32 pad[3]; } FileRef;
typedef struct Owner Owner;
typedef struct OwnerVt { void *slot[22]; void (*release)(Owner *o, FileRef *ref); } OwnerVt;
struct Owner { OwnerVt *vt; };
struct File { void *vt; Owner *owner; };
typedef struct Fs Fs;
typedef struct FsVt { void *slot[10]; FileRef *(*open)(FileRef *out, Fs *fs, const char *name, u32 a, u32 b); } FsVt;
struct Fs { FsVt *vt; };
typedef struct Ctx { char p0[0x5c]; Fs *fs; } Ctx;
typedef struct Desc { char p0[0x20]; void *f20; char p24[8]; int name_rel; } Desc;
typedef struct Body Body;
typedef struct BodyVt { void *slot[15]; void (*load)(Body *b, File *f, void *a, u32 c, u32 d, u32 e); } BodyVt;
struct Body { BodyVt *vt; };
typedef struct Self { u32 p0[2]; Desc *desc; Ctx *ctx; Body body; } Self;
typedef struct Obj Obj;
typedef struct ObjVt { void *s0; Obj *(*create)(Obj *); void *s2; void (*bind)(Obj *, Desc *); } ObjVt;
struct Obj { ObjVt *vt; };
typedef struct Root { char p0[0x2bc]; void *f2bc; } Root;
typedef struct Mgr { char p0[0x28]; void *list; } Mgr;
extern Root *lbl_88D45B1C;
extern void *lbl_88D45B20;
extern Mgr *lbl_88D4592C;
extern const char lbl_880C1320[];
extern const char lbl_880D3BA0[];
void ts4_sbuf_ctor_88180008(void *s, const char *src);
void ts4_fixed_string_append_8816CF48(void *s, const char *b, const char *e);
Obj *ts4_find_by_key_or_default_8816D220(void *reg, u32 key);
const char *fn_888C70F8(void);
void ts4_module_register_88617788(Body *b, void *a);
void ts4_vector_push_back_u32_8817E508(void *list, Obj *o);
void ts4_world_load_kind_resource_888CCFF0(Self *self);
static __forceinline const char *rel_str(const int *rel)
{
    return *rel != -1 ? (const char *)rel + *rel : lbl_880C1320;
}
static __forceinline void append_cstr(SBuf *s, const char *str)
{
    const char *end = str + strlen(str);
    if (str != end)
        ts4_fixed_string_append_8816CF48(s, str, end);
}
static __forceinline Obj *create(u32 key)
{
    Obj *f = ts4_find_by_key_or_default_8816D220(lbl_88D45B20, key);
    return f == 0 ? 0 : f->vt->create(f);
}
void ts4_world_load_kind_resource_888CCFF0(Self *self)
{
    SBuf s;
    FileRef ref;
    Fs *fs;
    ts4_sbuf_ctor_88180008(&s, rel_str(&self->desc->name_rel));
    append_cstr(&s, fn_888C70F8());
    ts4_fixed_string_append_8816CF48(&s, lbl_880D3BA0, lbl_880D3BA0 + 4);
    fs = self->ctx->fs;
    fs->vt->open(&ref, fs, s.p, 1, 0);
    if (ref.file) {
        Obj *o;
        self->body.vt->load(&self->body, ref.file, lbl_88D45B1C->f2bc, 0, 0, 0);
        ts4_module_register_88617788(&self->body, self->desc->f20);
        o = create(0x0C95326E);
        o->vt->bind(o, self->desc);
        ts4_vector_push_back_u32_8817E508(lbl_88D4592C->list, o);
        ref.file->owner->vt->release(ref.file->owner, &ref);
    }
}
