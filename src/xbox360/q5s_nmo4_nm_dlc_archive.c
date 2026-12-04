/* Swing_DLL.xex 0x88865EB0: fill a DLC archive descriptor.
 * Stores index, owner and f8, then the id, builds the file name "DLCArchive<index>_<id hex>.arc" into +0x19
 * (at most 0x1f bytes), stores the name's CRC32 (seed 0) at +0x14 and clears +0x10.
 * LTCG route, /Oc, context q5s_eng_format_text.c + pool primer. The id is written with memcpy after the other three
 * stores (lever D): plain stores in any order put the id store second (2 off). The CRC callee stays out of the
 * context: with q5s_eng_crc.c LTCG drops its constant seed argument and the call sequence changes. */
typedef unsigned int u32;

#ifdef _MSC_VER
extern void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif

typedef struct Q5sDlcArc_Desc {
    u32 owner;       /* +0x00 */
    int index;       /* +0x04 (%d of the name) */
    u32 f8;          /* +0x08 */
    u32 id;          /* +0x0C (%x of the name) */
    u32 f10;         /* +0x10 cleared */
    u32 name_crc;    /* +0x14 */
    char f18;        /* +0x18 */
    char name[0x1f]; /* +0x19 "DLCArchive%d_%x.arc" */
} Q5sDlcArc_Desc;

extern int ts4_format_text(char *dst, int size, const char *fmt, ...);
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
extern const char lbl_880E05CC[]; /* "DLCArchive%d_%x.arc" */

/* 0x88865EB0 */
void ts4_dlc_archive_init_88865EB0(Q5sDlcArc_Desc *self, int index, u32 id, u32 f8, u32 owner)
{
    self->index = index;
    self->owner = owner;
    self->f8 = f8;
    memcpy(&self->id, &id, 4);
    ts4_format_text(self->name, 0x1f, lbl_880E05CC, index, id);
    self->name_crc = ts4_crc32_cstr_seed_88608590(0, self->name);
    self->f10 = 0;
}
