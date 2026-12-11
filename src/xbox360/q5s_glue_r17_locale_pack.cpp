/* q5s glue 0x887E9EC8: load the localized pack for the current language. The language slot
 * (ts4_map_id_to_slot_88883F38 of ts4_if_get_u32_off2b0_887E9E28) picks a code string (slots 2..5 ->
 * lbl_880E4B44..4B50, anything else -> lbl_880E4B40) formatted through lbl_880E4B54 into a 0x100 path. If the
 * file system (g+0x224) has it (slot 17), open it (slot 10, handle returned by value), load it into the pack object
 * at +0x2B0 (slot 15, key g+0x2BC), bind the table at +0x23C to the pack under hash 0x74A8CEBE (slot 10), register
 * the table with service 0xE2AE8939 (slot 15) and release the handle through its owner (rec+4, slot 22).
 * LTCG route, C++, context pp1_pool_primer.c + cw1_ctx_format_text.c (the varargs callee gives the 0x1a0 frame).
 * Codegen: the handle needs a user ctor (sret); the hash goes as a one-word class with a ctor, which schedules
 * the constant before `&self->table` (a plain u32 or local puts it after). */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5sGlueLocHandle;
struct Q5sGlueLocKey { u32 v; Q5sGlueLocKey(u32 x) : v(x) {} };
struct Q5sGlueLocOwner {
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04();
    virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21();
    virtual void Release(Q5sGlueLocHandle *h); /* slot 22 (+0x58) */
};
struct Q5sGlueLocRec {
    u32 pad00;
    Q5sGlueLocOwner *owner; /* +0x04 */
};
struct Q5sGlueLocHandle {
    Q5sGlueLocRec *rec;
    Q5sGlueLocHandle() : rec(0) {}
};
struct Q5sGlueLocFs {
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04();
    virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09();
    virtual Q5sGlueLocHandle Open(const char *path, u32 a, u32 b); /* slot 10 (+0x28) */
    virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16();
    virtual u8 Exists(const char *path); /* slot 17 (+0x44) */
};
struct Q5sGlueLocGlobals {
    char pad000[0x224];
    Q5sGlueLocFs *fs;        /* +0x224 */
    char pad228[0x2bc - 0x228];
    u32 pack_key;            /* +0x2BC */
};
struct Q5sGlueLocPack {
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04();
    virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void Load(Q5sGlueLocRec *rec, u32 key, u32 a, u32 b, u32 c); /* slot 15 (+0x3C) */
};
struct Q5sGlueLocTable {
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04();
    virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09();
    virtual void Bind(Q5sGlueLocPack *pack, Q5sGlueLocKey hash); /* slot 10 (+0x28) */
};
struct Q5sGlueLocService {
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04();
    virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void Add(Q5sGlueLocTable *t); /* slot 15 (+0x3C) */
};
struct Q5sGlueLocSelf {
    char pad000[0x23c];
    Q5sGlueLocTable table;   /* +0x23C */
    char pad240[0x2b0 - 0x240];
    Q5sGlueLocPack pack;     /* +0x2B0 */
};

extern "C" {
extern Q5sGlueLocGlobals *lbl_88D45B1C;
extern char lbl_880E4B40[], lbl_880E4B44[], lbl_880E4B48[], lbl_880E4B4C[], lbl_880E4B50[], lbl_880E4B54[];
u32 ts4_if_get_u32_off2b0_887E9E28(Q5sGlueLocSelf *self);
int ts4_map_id_to_slot_88883F38(u32 id);
int ts4_format_text(char *dst, unsigned size, const char *fmt, ...);
void *ts4_find_service(u32 id);
void ts4_glue_load_locale_pack_887E9EC8(Q5sGlueLocSelf *self);
}

void ts4_glue_load_locale_pack_887E9EC8(Q5sGlueLocSelf *self)
{
    const char *code;
    char path[0x100];
    Q5sGlueLocFs *fs;

    switch (ts4_map_id_to_slot_88883F38(ts4_if_get_u32_off2b0_887E9E28(self))) {
    case 0: code = lbl_880E4B40; break;
    case 1: code = lbl_880E4B40; break;
    case 2: code = lbl_880E4B44; break;
    case 3: code = lbl_880E4B48; break;
    case 4: code = lbl_880E4B4C; break;
    case 5: code = lbl_880E4B50; break;
    default: code = lbl_880E4B40; break;
    }
    ts4_format_text(path, 0x100, lbl_880E4B54, code);
    fs = lbl_88D45B1C->fs;
    if (fs->Exists(path)) {
        Q5sGlueLocHandle h = fs->Open(path, 1, 0);
        if (h.rec) {
            self->pack.Load(h.rec, lbl_88D45B1C->pack_key, 0, 0, 0);
            self->table.Bind(&self->pack, Q5sGlueLocKey(0x74A8CEBE));
            ((Q5sGlueLocService *)ts4_find_service(0xE2AE8939))->Add(&self->table);
            h.rec->owner->Release(&h);
        }
    }
}
