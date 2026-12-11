/* Swing_DLL.xex 0x887EFAE8 (0x168, LTCG /Oc): check whether the pad's save file belongs to this profile. Needs a nonzero id at +0x1bc and the sub-object at +0x1dc reporting ready (slot 0x30); the pad record of +0x1d4 (ts4_pad_record_find on lbl_88D45B1C+0x234) must exist with its present byte +0x1a set. Then formats the save entry name (lbl_880D1CE0) into a 0x200 buffer, opens it through the save file system (slot 0x28, 0xC00 bytes), and when a file comes back reads it with a 0x60-byte reader (ctor 0x8892AFF0, attach 0x8892FE20, header slot 0x4c) comparing header+0xcc with +0x1bc, closes the reader (ts4_glue_owner_clear_88929E70), releases the file through its owner (slot 0x58) and destroys the reader. Single exit with ok = 0; the header must go through a named local (the mr r9,r3) and the compare is written self->id == h->id. Same save API as q5s_world_r4_save.c. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo34SvFile Q5sNmo34SvFile;
typedef struct Q5sNmo34SvOwner Q5sNmo34SvOwner;
typedef struct Q5sNmo34SvRef { Q5sNmo34SvFile *file; u32 w4; } Q5sNmo34SvRef;
struct Q5sNmo34SvFile { void *vt; Q5sNmo34SvOwner *owner; };
typedef struct Q5sNmo34SvOwnerVt { void *slot[0x16]; void (*release)(Q5sNmo34SvOwner *o, Q5sNmo34SvRef *r); } Q5sNmo34SvOwnerVt;
struct Q5sNmo34SvOwner { Q5sNmo34SvOwnerVt *vt; };
typedef struct Q5sNmo34SvFs Q5sNmo34SvFs;
typedef struct Q5sNmo34SvFsVt { void *slot[0xa]; void (*open)(Q5sNmo34SvRef *out, Q5sNmo34SvFs *fs, const char *name, u32 size, u32 a); } Q5sNmo34SvFsVt;
struct Q5sNmo34SvFs { Q5sNmo34SvFsVt *vt; };
typedef struct Q5sNmo34SvHdr { char pad[0xcc]; u32 id; } Q5sNmo34SvHdr;
typedef struct Q5sNmo34SvRd Q5sNmo34SvRd;
typedef struct Q5sNmo34SvRdVt { void *slot[0x13]; Q5sNmo34SvHdr *(*header)(Q5sNmo34SvRd *r, u32 a); } Q5sNmo34SvRdVt;
struct Q5sNmo34SvRd { Q5sNmo34SvRdVt *vt; u32 w[0x5c / 4]; };
typedef struct Q5sNmo34SvSub Q5sNmo34SvSub;
typedef struct Q5sNmo34SvSubVt { void *slot[0xc]; u8 (*ready)(Q5sNmo34SvSub *s); } Q5sNmo34SvSubVt;
struct Q5sNmo34SvSub { Q5sNmo34SvSubVt *vt; };
typedef struct Q5sNmo34SvPadRec { char pad[0x1a]; u8 present; } Q5sNmo34SvPadRec;
typedef struct Q5sNmo34SvGlob { char pad[0x234]; void *pads; } Q5sNmo34SvGlob;
typedef struct Q5sNmo34SvSelf {
    char pad[0x1bc];
    u32 id;                     /* +0x1bc */
    char pad1c0[0x14];
    u32 pad_id;                 /* +0x1d4 */
    u32 f1d8;
    Q5sNmo34SvSub sub;          /* +0x1dc */
} Q5sNmo34SvSelf;
extern Q5sNmo34SvGlob *lbl_88D45B1C;
extern const char lbl_880D1CE0[];
extern Q5sNmo34SvPadRec *ts4_pad_record_find_88614938(void *pads, u32 id);
extern Q5sNmo34SvFs *ts4_if_call_seq_u32_lbl_88D459E4_8883F238(void);
extern void ts4_format_save_entry_8886B1B0(u32 pad, char *buf, u32 size, const char *name, u32 a);
extern void ts4_call_seq_fn_88617D88_8892AFF0(Q5sNmo34SvRd *r);
extern void ts4_if_get_u32_off0_8892FE20(Q5sNmo34SvRd *r, Q5sNmo34SvFile *f, u32 a, u32 b, u32 c, u32 d);
extern void ts4_glue_owner_clear_88929E70(Q5sNmo34SvRd *r);
extern void ts4_loop_call_seq_lbl_880D6268_8892AF80(Q5sNmo34SvRd *r);
u8 ts4_save_matches_id_887EFAE8(Q5sNmo34SvSelf *self)
{
    u8 ok = 0;
    Q5sNmo34SvPadRec *rec;
    Q5sNmo34SvFs *fs;
    Q5sNmo34SvRef ref;
    Q5sNmo34SvRd rd;
    char buf[0x200];
    u8 live = self->id && self->sub.vt->ready(&self->sub);
    if (live) {
        rec = ts4_pad_record_find_88614938(lbl_88D45B1C->pads, self->pad_id);
        if (rec && rec->present) {
            fs = ts4_if_call_seq_u32_lbl_88D459E4_8883F238();
            ts4_format_save_entry_8886B1B0(self->pad_id, buf, 0x200, lbl_880D1CE0, 1);
            fs->vt->open(&ref, fs, buf, 0xc00, 0);
            if (ref.file) {
                ts4_call_seq_fn_88617D88_8892AFF0(&rd);
                ts4_if_get_u32_off0_8892FE20(&rd, ref.file, 0, 0, 0, 0);
                { Q5sNmo34SvHdr *h = rd.vt->header(&rd, 0); ok = self->id == h->id; }
                ts4_glue_owner_clear_88929E70(&rd);
                ref.file->owner->vt->release(ref.file->owner, &ref);
                ts4_loop_call_seq_lbl_880D6268_8892AF80(&rd);
            }
        }
    }
    return ok;
}
