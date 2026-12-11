/* Swing_DLL.xex 0x888F3220 (pub) ts4_profile_internal_activate: open the pad's save entry (name from
 * 8886B1B0 with lbl_880D1CE0, file-system vslot 10, size 0xC00); when the file exists, load it into a
 * stack container (ctor 8892AFF0, load 8892FE20), summarise the records at root(0)+0x80 into self
 * (888CF488), rewind the file (vslot 7: 0, 2), write the container back (88925640), clear it (88929E70),
 * release the file through its owner (+4, vslot 22), set the active byte +0x20 and destroy the container.
 * Plain route.
 * Codegen note: the root pointer is held in a local before the call (`mr r11,r3; mr r3,r31; addi r4,r11`);
 * passing `root(...) + 0x80` directly folds the addi onto r3. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2iPaFile Q5f2iPaFile;
typedef struct Q5f2iPaFileRef { Q5f2iPaFile *file; } Q5f2iPaFileRef;
typedef struct Q5f2iPaOwner Q5f2iPaOwner;
struct Q5f2iPaOwnerVt { void *s[22]; void (*release)(Q5f2iPaOwner *, Q5f2iPaFileRef *); };
struct Q5f2iPaOwner { struct Q5f2iPaOwnerVt *vt; };
struct Q5f2iPaFileVt { void *s[7]; void (*seek)(Q5f2iPaFile *, u32, u32); };
struct Q5f2iPaFile { struct Q5f2iPaFileVt *vt; Q5f2iPaOwner *owner; };
typedef struct Q5f2iPaFs Q5f2iPaFs;
struct Q5f2iPaFsVt { void *s[10]; Q5f2iPaFileRef *(*open)(Q5f2iPaFileRef *out, Q5f2iPaFs *fs, const char *name, u32 size, u32 a); };
struct Q5f2iPaFs { struct Q5f2iPaFsVt *vt; };
typedef struct Q5f2iPaRoot { char p0[0x80]; char records[4]; } Q5f2iPaRoot;
typedef struct Q5f2iPaBox Q5f2iPaBox;
struct Q5f2iPaBoxVt { void *s[19]; struct Q5f2iPaRoot *(*root)(Q5f2iPaBox *, u32 index); };
struct Q5f2iPaBox { struct Q5f2iPaBoxVt *vt; char body[0x5c]; };
typedef struct Q5f2iPaSelf { char p0[0x20]; u8 active; } Q5f2iPaSelf;
extern const char lbl_880D1CE0[];
extern Q5f2iPaFs *ts4_if_call_seq_u32_lbl_88D459E4_8883F238(void);
extern void ts4_format_save_entry_8886B1B0(int pad, char *buf, u32 size, const char *name, u32 a);
extern void ts4_call_seq_fn_88617D88_8892AFF0(Q5f2iPaBox *box);
extern void ts4_if_get_u32_off0_8892FE20(Q5f2iPaBox *box, Q5f2iPaFile *file, u32 a, u32 b, u32 c, u32 d);
extern void ts4_world_summarise_records_888CF488(Q5f2iPaSelf *self, char *data);
extern void ts4_svc_gate_save_88925640(Q5f2iPaBox *box, Q5f2iPaFile *file);
extern void ts4_glue_owner_clear_88929E70(Q5f2iPaBox *box);
extern void ts4_loop_call_seq_lbl_880D6268_8892AF80(Q5f2iPaBox *box);
void ts4_profile_internal_activate(Q5f2iPaSelf *self, int pad);

void ts4_profile_internal_activate(Q5f2iPaSelf *self, int pad)
{
    char name[0x200];
    Q5f2iPaBox box;
    Q5f2iPaFileRef ref;
    Q5f2iPaFs *fs = ts4_if_call_seq_u32_lbl_88D459E4_8883F238();
    ts4_format_save_entry_8886B1B0(pad, name, 0x200, lbl_880D1CE0, 1);
    fs->vt->open(&ref, fs, name, 0xc00, 0);
    if (ref.file) {
        ts4_call_seq_fn_88617D88_8892AFF0(&box);
        ts4_if_get_u32_off0_8892FE20(&box, ref.file, 0, 0, 0, 0);
        { Q5f2iPaRoot *root = box.vt->root(&box, 0); ts4_world_summarise_records_888CF488(self, root->records); }
        ref.file->vt->seek(ref.file, 0, 2);
        ts4_svc_gate_save_88925640(&box, ref.file);
        ts4_glue_owner_clear_88929E70(&box);
        ref.file->owner->vt->release(ref.file->owner, &ref);
        self->active = 1;
        ts4_loop_call_seq_lbl_880D6268_8892AF80(&box);
    }
}
