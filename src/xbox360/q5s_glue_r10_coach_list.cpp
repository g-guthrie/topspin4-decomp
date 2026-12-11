/*
 * glue: load the coach list database (Swing_DLL.xex 0x8884BAB8).
 */
typedef unsigned int u32;

/* 12-byte XData handle; the null handle is {0, 0xFFFFF, 0}. */
struct Q5sGlueClHandle { u32 a, b, c; };

struct Q5sGlueClFile;
struct Q5sGlueClFileRef;

/* Owner of an open file: virtual slot 22 (+0x58) closes it. */
struct Q5sGlueClFileOwner {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual void Close(Q5sGlueClFileRef *ref);   /* +0x58 8884BAB8 */
};
struct Q5sGlueClFile {
    char pad00[4];
    Q5sGlueClFileOwner *owner;    /* +0x04 8884BAB8 */
};
struct Q5sGlueClFileRef {
    Q5sGlueClFile *file;          /* +0x00 8884BAB8 */
};

/* File system of the engine singleton (+0x224): virtual slot 10 (+0x28) opens a file by path. */
struct Q5sGlueClFs {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
    virtual Q5sGlueClFileRef Open(const char *path, int mode, int flags); /* +0x28 8884BAB8 */
};
struct Q5sGlueClEngine {
    char pad000[0x224];
    Q5sGlueClFs *fs;              /* +0x224 8884BAB8 */
};

/* Database object held by the record: virtual slot 19 (+0x4C) returns a table by index. */
struct Q5sGlueClDb {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual void *GetTable(int index);           /* +0x4C 8884BAB8 */
};
/* Record 0x6DD09F08 of the global hash table. */
struct Q5sGlueClRecord {
    char pad00[0xc];
    Q5sGlueClDb *db;              /* +0x0C 8884BAB8 */
};

struct Q5sGlueClOwner {
    char pad00[0x1c];
    u32 f1c;                      /* +0x1C 8884BAB8 */
    char pad20[0x28];
    void *coach_table;            /* +0x48 8884BAB8 */
};

extern "C" {
extern void *lbl_88D458F0;
extern Q5sGlueClEngine *lbl_88D45B1C;
extern const char lbl_880E11E8[]; /* "Media\\BinData\\GameDB\\CoachList.bin" */
Q5sGlueClRecord *ts4_hash_find_881AB900(void *table, u32 hash, Q5sGlueClHandle h);
void ts4_glue_release_current_889254C8(Q5sGlueClRecord *rec, int flag);
void ts4_if_get_u32_offc_889271D8(Q5sGlueClRecord *rec, u32 arg, Q5sGlueClFile *file);

/* 0x8884BAB8: release the record's current database, load CoachList.bin into it and cache table 0. */
void ts4_coach_list_load_8884BAB8(Q5sGlueClOwner *self)
{
    Q5sGlueClHandle h;
    Q5sGlueClRecord *rec;
    h.a = 0;
    h.b = 0xFFFFF;
    h.c = 0;
    rec = ts4_hash_find_881AB900(lbl_88D458F0, 0x6DD09F08u, h);
    if (rec->db)
        ts4_glue_release_current_889254C8(rec, 1);
    {
        Q5sGlueClFileRef ref = lbl_88D45B1C->fs->Open(lbl_880E11E8, 1, 0);
        if (ref.file) {
            ts4_if_get_u32_offc_889271D8(rec, self->f1c, ref.file);
            ref.file->owner->Close(&ref);
        }
    }
    self->coach_table = rec->db->GetTable(0);
}
}
