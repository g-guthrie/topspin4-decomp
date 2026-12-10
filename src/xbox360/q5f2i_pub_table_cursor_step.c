/* Swing_DLL.xex 0x888E2A38 (pub): step a (row, column) cursor over a self-relative table (+0x24: rows of
 * 16 bytes with a self-relative u32 array, a count and a name at +0xC). For each cell, when a sink (+0x28)
 * is set: look up the 0xE0EC3B8B service, find its entry by the crc of the row name, store the entry id
 * (+0xE0) and the cell value into the sink (+0x10/+0x14) and report 1. The column advances and wraps to
 * the next row (-1 marks "row not started"). Past the last row a text path lbl_880DA578 is opened on the
 * root file system (+0x220, vslot 13, mode 2) and released again. Plain route.
 * Codegen notes: the text object is 12 bytes (a 16-byte one moves the stack slots by 8); the column
 * increment and the row wrap go through an identity accessor, which leaves the late-forwarded reload
 * (`clrrwi r10,r11,0`) and the store-before-load order; table and sink are tested as signed ints. */
#ifdef _MSC_VER
#define PTR_INT(p) ((int)(p))
#else
#define PTR_INT(p) ((int)(long)(p))
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Handle12 { u32 a, b, c; } Handle12;
typedef struct Text { char *p; u32 w[2]; } Text;
typedef struct File File;
typedef struct FileRef { File *file; } FileRef;
typedef struct Owner Owner;
typedef struct OwnerVt { void *slot[22]; void (*release)(Owner *o, FileRef *ref); } OwnerVt;
struct Owner { OwnerVt *vt; };
struct File { void *vt; Owner *owner; };
typedef struct Fs Fs;
typedef struct FsVt { void *slot[13]; FileRef *(*open_text)(FileRef *out, Fs *fs, Text *name, u32 mode, u32 a); } FsVt;
struct Fs { FsVt *vt; };
typedef struct Root { char p0[0x220]; Fs *fs; } Root;
typedef struct Row { int off; int count; u32 w8; char name[4]; } Row;
typedef struct Tab { int off; int count; } Tab;
typedef struct Sink { char p0[0x10]; u32 id; u32 value; } Sink;
typedef struct Entry { char p0[0xe0]; u32 id; } Entry;
typedef struct Self { char p0[0x24]; Tab *tab; Sink *sink; char p2c[0x10]; int row; union { int col; u32 ucol; }; } Self;
extern Root *lbl_88D45B1C;
extern void *lbl_88D458F0;
extern const char lbl_880DA578[];
extern void *ts4_hash_find_881AB900(void *table, u32 hash, Handle12 h);
extern Text *ts4_if_call_seq_u32_off0_8816CB60(Text *out, const char *src);
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
extern Entry *ts4_find_entry_by_id_88866B60(u32 id, void *tab);
extern void ts4_assign_formatted_text(Text *t, const char *s);
extern void ts4_destroy_owned_object(void *p);
int ts4_pub_table_cursor_step_888E2A38(Self *self);
static __inline Self *get(Self *p) { return p; }
int ts4_pub_table_cursor_step_888E2A38(Self *self)
{
    
    Text t;
    int result = 0;
    Tab *tab = self->tab;
    if (PTR_INT(tab) != 0) {
        if (self->row < tab->count) {
            Row *row = (Row *)((char *)tab + tab->off + self->row * 16);
            int n = row->count;
            if (self->col < n && n > 0) {
                if (self->col == -1)
                    self->col = 0;
                if (PTR_INT(self->sink) != 0) {
                    
                    Handle12 h; Text tmp;
                    void *svc;
                    Entry *e;
                    h.a = 0; h.b = 0xFFFFF; h.c = 0;
                    svc = ts4_hash_find_881AB900(lbl_88D458F0, 0xE0EC3B8B, h);
                    e = ts4_find_entry_by_id_88866B60(ts4_crc32_cstr_seed_88608590(0, ts4_if_call_seq_u32_off0_8816CB60(&tmp, row->name)->p), svc);
                    ts4_destroy_owned_object(tmp.p);
                    result = 1;
                    {
                        u32 v = *(u32 *)((char *)row + row->off + self->col * 4);
                        self->sink->id = e->id;
                        self->sink->value = v;
                    }
                }
                get(self)->col++;
                if (get(self)->col >= n) {
                    get(self)->col = -1;
                    get(self)->row++;
                }
            }
        } else {
            Fs *fs = lbl_88D45B1C->fs;
            FileRef ref;
             
            ts4_assign_formatted_text(&t, lbl_880DA578);
            fs->vt->open_text(&ref, fs, &t, 2, 0);
            ts4_destroy_owned_object(t.p);
            if (ref.file)
                ref.file->owner->vt->release(ref.file->owner, &ref);
        }
    }
    return result;
}
