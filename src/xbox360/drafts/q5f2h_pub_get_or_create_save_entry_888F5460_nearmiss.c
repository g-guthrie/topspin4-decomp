/* nearmiss: 4 off (perm best 4); schedule of li r8 / stw factory / lwz vt->load / mr r4 around the factory load call. */
#ifndef _MSC_VER
#define __forceinline inline
#include <string.h>
#else
int strcmp(const char *, const char *);
char *strcpy(char *, const char *);
void *memcpy(void *, const void *, unsigned int);
#pragma intrinsic(strcmp, strcpy)
#pragma function(memcpy)
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct File File;
typedef struct FileRef { File *file; } FileRef;
typedef struct Fs Fs;
typedef struct FsVt { void *slot[10]; FileRef *(*open)(FileRef *out, Fs *fs, const char *name, u32 size, u32 a); } FsVt;
struct Fs { FsVt *vt; };
typedef struct Factory Factory;
typedef struct FactoryVt { void *slot[15]; void (*load)(Factory *f, File *file, u32 a, u32 b, u32 c, u32 d); void *slot16[3]; char *(*root)(Factory *f, u32 index); } FactoryVt;
struct Factory { FactoryVt *vt; };
typedef struct Entry { char name[0x200]; File *file; Factory *factory; } Entry;
typedef struct EntryVec { Entry *first, *last, *end; } EntryVec;
typedef struct Self { char p0[0x88]; EntryVec entries; } Self;
extern const char lbl_880D1CE0[];
extern void ts4_format_record_value_88865760(int pad, char *buf, u32 size);
extern void ts4_format_save_entry_8886B1B0(int pad, char *buf, u32 size, const char *name, u32 a);
extern Fs *ts4_if_call_seq_u32_lbl_88D459E4_8883F238(void);
extern Factory *ts4_create_container_factory(void);
extern void ts4_vector_grow_append_8817F048(EntryVec *v, Entry *where, const Entry *value);
char *f(Self *self, int pad);
static __forceinline u32 size(const EntryVec *v) { return v->last - v->first; }
static __forceinline Entry *at(const EntryVec *v, u32 i) { return &v->first[i]; }
static __forceinline void push_back(EntryVec *v, const Entry *value)
{
    if (v->last != v->end) {
        if (v->last) *v->last = *value;
        v->last = v->last + 1;
    } else {
        ts4_vector_grow_append_8817F048(v, v->last, value);
    }
}
char *f(Self *self, int pad)
{
    char name[0x200];
    Entry e;
    FileRef ref;
    u32 i, n;
    Fs *fs;
    File *file;
    if (pad > -1 && pad < 4) {
        ts4_format_record_value_88865760(pad, name, 0x200);
        n = size(&self->entries);
        for (i = 0; i < n; ++i) {
            Entry *x = at(&self->entries, i);
            if (strcmp(x->name, name) == 0)
                return x->factory->vt->root(x->factory, 0) + 0x64;
        }
        e.file = 0;
        strcpy(e.name, name);
        ts4_format_save_entry_8886B1B0(pad, name, 0x200, lbl_880D1CE0, 1);
        fs = ts4_if_call_seq_u32_lbl_88D459E4_8883F238();
        file = fs->vt->open(&ref, fs, name, 0xc00, 0)->file;
        e.file = file;
        if (file) {
            Factory *fac = ts4_create_container_factory();
            FactoryVt *vt = fac->vt;
            e.factory = fac;
            vt->load(fac, file, 0, 0, 0, 0);
            push_back(&self->entries, &e);
            return self->entries.last[-1].factory->vt->root(self->entries.last[-1].factory, 0) + 0x64;
        }
    }
    return 0;
}
