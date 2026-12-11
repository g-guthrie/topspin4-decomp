/* nearmiss: 2 off (perm best 2, 217 candidates), LTCG route: fn_check_ltcg --flags /Oc --auto-context
 * (or --context src/xbox360/pr2_signin.c --context src/xbox360/pp1_pool_primer.c); fn_888F0D28 (pub, load save slot).
 * Remaining: the `stw r10,0(r27)` (rec->handle = h) and the `lwz lbl_88D45A60` load are in swapped order.
 * About 15 textual variants of the store/load statements gave no change.
 * The Key conditional must be a C++ class with a constructor (temp through pointer pattern).
 */
#ifndef _MSC_VER
#define __forceinline inline
#endif
extern "C" {
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct File File;
typedef struct Owner Owner;
typedef struct FileRef { File *file; } FileRef;
typedef struct OwnerVt { void *slot[22]; void (*release)(Owner *o, FileRef *ref); } OwnerVt;
struct Owner { OwnerVt *vt; };
typedef struct FileVt { void *slot[7]; void (*seek)(File *f, u32 a, u32 b); } FileVt;
struct File { FileVt *vt; Owner *owner; };
typedef struct Svc Svc;
typedef struct SvcVt { void *slot[10]; FileRef *(*open)(FileRef *out, Svc *s, const char *name, u32 a, u32 b); } SvcVt;
struct Svc { SvcVt *vt; };
struct Handle { u32 v; };
struct Key {
    u32 v;
    Key(u32 x) : v(x) {}
};
typedef struct Rec { Handle handle; Key key; } Rec;
typedef struct Stream Stream;
typedef struct StreamVt { void *slot[19]; Rec *(*record)(Stream *s, u32 a); } StreamVt;
struct Stream { StreamVt *vt; u32 w[21]; };
typedef struct Blob { int rel; } Blob;
typedef struct Self Self;
typedef struct SelfVt { void *slot[30]; Handle *(*make)(Handle *out, Self *s, u32 a, Handle b); } SelfVt;
struct Self { SelfVt *vt; char p4[0x24]; Blob *blob; };
typedef struct Root { char p0[0x234]; void *f234; } Root;
typedef struct Info { char p0[0x10]; u32 f10; } Info;
typedef struct Mode { char p0[0x1e]; u8 flag; } Mode;
extern Root *lbl_88D45B1C;
extern Mode *lbl_88D45A60;
extern const char lbl_880D1CE0[];
Svc *fn_8883F238(void);
void fn_8886B1B0(u32 idx, char *buf, u32 size, const char *fmt, u32 a);
void fn_8892AFF0(Stream *s);
void fn_8892FE20(Stream *s, File *f, u32 a, u32 b, u32 c, u32 d);
Info *ts4_pad_record_find_88614938(void *p, u32 idx);
void fn_88187900(void *dst, void *src);
void fn_88925640(Stream *s, File *f);
void fn_88929E70(Stream *s);
void fn_8892AF80(Stream *s);
void fn_888F0D28(Self *self, u32 idx);
static __forceinline char *blob_base(Blob *b) { return (char *)b + b->rel; }
static __forceinline void *slot(Self *self, u32 idx)
{
    char *r = 0;
    if (idx < 7)
        r = blob_base(self->blob) + idx * 0x64;
    return r;
}
static __forceinline Key mode_key(void)
{
    if (lbl_88D45A60->flag)
        return Key(0x45BF5377);
    return Key(0xBE5E43D9);
}
void fn_888F0D28(Self *self, u32 idx)
{
    char name[0x200];
    Stream st;
    Handle h;
    FileRef ref;
    Svc *svc = fn_8883F238();
    fn_8886B1B0(idx, name, 0x200, lbl_880D1CE0, 1);
    svc->vt->open(&ref, svc, name, 0xc00, 0);
    if (ref.file) {
        Rec *rec;
        Rec *cur;
        void *dst;
        fn_8892AFF0(&st);
        fn_8892FE20(&st, ref.file, 0, 0, 0, 0);
        rec = st.vt->record(&st, 0);
        cur = (Rec *)(blob_base(self->blob) + 0x1f4);
        self->vt->make(&h, self, ts4_pad_record_find_88614938(lbl_88D45B1C->f234, idx)->f10, cur->handle);
        dst = slot(self, idx);
        fn_88187900(rec, cur);
        rec->handle = h;
        if (lbl_88D45A60) {
            rec->key = lbl_88D45A60->flag ? Key(0x45BF5377) : Key(0xBE5E43D9);
        }
        fn_88187900(dst, rec);
        ref.file->vt->seek(ref.file, 0, 2);
        fn_88925640(&st, ref.file);
        fn_88929E70(&st);
        ref.file->owner->vt->release(ref.file->owner, &ref);
        fn_8892AF80(&st);
    }
}
}
