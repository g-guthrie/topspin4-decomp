#include "host_compat.h"
/* Swan clip table: write a text dump of every clip to a file (Swing_DLL.xex 0x886DADB8, 0x17c bytes).
 * Opens the dump file through the engine file service (lbl_88D45B1C + 0x224, slot 0x34, mode 3), writes the
 * header text, one formatted line per 0x8c-byte clip record (the two words at +0x84 and +0x88) of the
 * self-relative table at owner (+0x1c) -> +8 -> +0x50, the footer text, then hands the file back to its
 * device (+4, slot 0x58). */
typedef struct Q5f1cDumpFile Q5f1cDumpFile;
typedef struct Q5f1cDumpDev Q5f1cDumpDev;
typedef struct Q5f1cDumpSvc Q5f1cDumpSvc;
typedef struct Q5f1cDumpText { char *text; int len; int cap; } Q5f1cDumpText;
struct Q5f1cDumpDevVt { void *s00[0x16]; void (*close)(Q5f1cDumpDev *self, Q5f1cDumpFile **file); };
struct Q5f1cDumpDev { struct Q5f1cDumpDevVt *vt; };
struct Q5f1cDumpFileVt { void *s00[4]; void (*write)(Q5f1cDumpFile *self, const char *text, int len); };
struct Q5f1cDumpFile { struct Q5f1cDumpFileVt *vt; Q5f1cDumpDev *dev; };
struct Q5f1cDumpSvcVt { void *s00[0xd]; void (*open)(Q5f1cDumpFile **out, Q5f1cDumpSvc *self, Q5f1cDumpText *name, int mode, int flags); };
struct Q5f1cDumpSvc { struct Q5f1cDumpSvcVt *vt; };
typedef struct Q5f1cDumpEngine { char pad0[0x224]; Q5f1cDumpSvc *files; } Q5f1cDumpEngine;
typedef struct Q5f1cClip { char pad0[0x84]; int f84; int f88; } Q5f1cClip;
typedef struct Q5f1cClipTable { int rel; int count; } Q5f1cClipTable;
typedef struct Q5f1cClipData { char pad0[0x50]; Q5f1cClipTable clips; } Q5f1cClipData;
typedef struct Q5f1cClipOwner { char pad0[8]; Q5f1cClipData *data; } Q5f1cClipOwner;
typedef struct Q5f1cClipUser { char pad0[0x1c]; Q5f1cClipOwner *owner; } Q5f1cClipUser;
extern Q5f1cDumpEngine *lbl_88D45B1C;
extern const char lbl_880F3610[];
extern const char lbl_880F362C[];
extern const char lbl_880F3644[];
extern const char lbl_880F365C[];
extern Q5f1cDumpText *ts4_assign_formatted_text(Q5f1cDumpText *t, const char *s);
extern void ts4_destroy_owned_object(void *p);
extern int ts4_format_text(char *out, int size, const char *fmt, ...);
#ifdef _MSC_VER
extern void *memcpy(void *dst, const void *src, unsigned int n);
#else
extern void *memcpy(void *dst, const void *src, unsigned long n);
#endif

TS4_UNUSED_HELPER static __inline Q5f1cClip *q5f1c_clips_begin(Q5f1cClipTable *t)
{
    return t->rel != -1 ? (Q5f1cClip *)((char *)t + t->rel) : 0;
}
TS4_UNUSED_HELPER static __inline Q5f1cClip *q5f1c_clips_end(Q5f1cClipTable *t)
{
    return t->rel != -1 ? (Q5f1cClip *)((char *)t + t->rel) + t->count : 0;
}

void ts4_swan_dump_clips_886DADB8(Q5f1cClipUser *self)
{
    Q5f1cClipTable *t = &self->owner->data->clips;
    Q5f1cClip *it = 0;
    Q5f1cClip *end;
    Q5f1cDumpSvc *files;
    Q5f1cDumpFile *file;
    Q5f1cDumpText name;
    char head[0x17];
    char foot[0x18];
    char line[0x100];
    if (t->rel != -1)
        it = (Q5f1cClip *)((char *)t + t->rel);
    end = 0;
    if (t->rel != -1)
        end = (Q5f1cClip *)((char *)t + t->rel) + t->count;
    files = lbl_88D45B1C->files;
    ts4_assign_formatted_text(&name, lbl_880F3610);
    files->vt->open(&file, files, &name, 3, 0);
    ts4_destroy_owned_object(name.text);
    if (file != 0) {
        memcpy(head, lbl_880F362C, 0x17);
        memcpy(foot, lbl_880F3644, 0x18);
        file->vt->write(file, head, 0x16);
        for (; it != end; ++it) {
            int a = it->f84;
            int b = it->f88;
            int n = ts4_format_text(line, 0x100, lbl_880F365C, a, b);
            file->vt->write(file, line, n);
        }
        file->vt->write(file, foot, 0x17);
        file->dev->vt->close(file->dev, &file);
    }
}
