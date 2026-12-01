/* q5s eng: name lookup over the 0x50-byte records of every source in a pointer vector (LTCG, /Oc).
 * Each source hands out its record block through vtable slot 0x4C; a record's name is a self-relative
 * string at +0x24 (-1 = empty). The last match over all sources wins. */
typedef unsigned int u32;
typedef unsigned char u8;

#ifdef _MSC_VER
int strcmp(const char *, const char *);
#pragma intrinsic(strcmp)
#else
#include <string.h>
#endif

extern char lbl_880C1320[];

typedef struct EngRel { int rel; } EngRel;
typedef struct EngRec50 { u8 pad0[0x24]; EngRel name; u8 pad28[0x28]; } EngRec50;
typedef struct EngRec50Block { int off; u32 count; } EngRec50Block;
struct EngRecSrc;
typedef struct EngRecSrcVt { void *slots[19]; EngRec50Block *(*records)(struct EngRecSrc *, int); } EngRecSrcVt;
typedef struct EngRecSrc { EngRecSrcVt *vt; } EngRecSrc;
typedef struct EngRecOwner { u8 pad0[0x3D8]; EngRecSrc **first; EngRecSrc **last; } EngRecOwner;

EngRec50 *ts4_rec50_find_by_name_8863A8F0(EngRecOwner *self, const char *name)
{
    EngRec50 *result = 0;
    if (name) {
        EngRecSrc **end = self->last;
        EngRecSrc **it;
        it = self->first;
        if (end != it)
        for (; it != end; it++) {
            EngRecSrc *src = *it;
            EngRec50Block *b = src->vt->records(src, 0);
            u32 n = b->count;
            u32 i;
            for (i = 0; n > i; i++) {
                EngRec50 *e = (EngRec50 *)((char *)b + (b->off + i * 0x50));
                EngRel *r = &e->name;
                const char *s = (r->rel != -1) ? (char *)r + r->rel : lbl_880C1320;
                if (strcmp(name, s) == 0) {
                    result = e;
                    break;
                }
            }
        }
    }
    return result;
}
