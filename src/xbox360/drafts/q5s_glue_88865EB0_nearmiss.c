/* nmo4 2026-12-02: MATCHED in src/xbox360/q5s_nmo4_nm_dlc_archive.c (LTCG /Oc, context q5s_eng_format_text.c + pool primer only: index, owner, f8, then memcpy of id; lever D); this draft can go. */
/* nearmiss: 2 off (0x88865EB0, LTCG /Oc, contexts q5s_eng_format_text.c + flags(/Ob1):q5s_eng_crc.c + pool primer).
 * Open: target stores owner (r7) second and id (r5) late through r31; every order of the four stores (24) and
 * argument-store, id copy, C++ member forms keep the id store second. perm_auto: no gain in 103 candidates. */
/*
 * glue: DLC archive descriptor (Swing_DLL.xex 0x88865EB0).
 */
typedef unsigned int u32;

/* DLC archive descriptor: ids, the archive file name and its CRC. */
typedef struct Q5sGlueDlcArchive {
    u32 owner;                    /* +0x00 88865EB0 */
    int index;                    /* +0x04 88865EB0 (%d of the name) */
    u32 f8;                       /* +0x08 88865EB0 */
    u32 id;                       /* +0x0C 88865EB0 (%x of the name) */
    u32 f10;                      /* +0x10 88865EB0 cleared */
    u32 name_crc;                 /* +0x14 88865EB0 */
    char f18;                     /* +0x18 */
    char name[0x1f];              /* +0x19 88865EB0 "DLCArchive%d_%x.arc" */
} Q5sGlueDlcArchive;

extern int ts4_format_text(char *dst, int size, const char *fmt, ...);
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
extern const char lbl_880E05CC[]; /* "DLCArchive%d_%x.arc" */

/* 0x88865EB0: fill the descriptor, build "DLCArchive<index>_<id>.arc" and store the name's CRC. */
void ts4_dlc_archive_init_88865EB0(Q5sGlueDlcArchive *self, int index, u32 id, u32 f8, u32 owner)
{
    self->index = index;
    self->f8 = f8;
    self->id = id;
    self->owner = owner;
    ts4_format_text(self->name, 0x1f, lbl_880E05CC, index, id);
    self->name_crc = ts4_crc32_cstr_seed_88608590(0, self->name);
    self->f10 = 0;
}
