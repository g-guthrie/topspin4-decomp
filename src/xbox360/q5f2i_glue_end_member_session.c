/* Swing_DLL.xex 0x8879FF30 (glue): end the active member session (flag byte +0x4C). Reads the member's
 * state word (88838BB8) and the u32 at the handle named lbl_880D41AC; unless that is 0xCFC05A31 or id is 0,
 * formats a path (lbl_880EC43C for state 0xF5BF4F97, else lbl_880EC474) and closes it through service
 * 0x403EAA1C. If the value is (now) 0xCFC05A31, or `force`, the member with +0x180 == id is looked up in
 * the owner's pointer vector (+0x20/+0x24) and released (88848698, 8878BEF0, 8886BEC8). Then the flag is
 * cleared, the record's +0x22C is reset from +0x230 and the two entry lists are reset. Plain route.
 * Frame note: the original reserves 0x20 untouched bytes below the locals (state word at r1+0x70, frame
 * 0x2C0) and 0xC between the handle and the 512-byte text. Only the frame layout shows them; they are
 * modelled as untouched `head` / `gap` members of one local object (matching-tips "Stack locals" rule).
 * Codegen notes: the path pick is an if/else with two format calls (tail-merged; a ternary reorders the
 * argument setup); the vector end is cached before the loop (end loaded before begin). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2iEsHandle { u32 a, b, c; } Q5f2iEsHandle;
typedef struct Q5f2iEsMember { char p0[0x180]; int id; } Q5f2iEsMember;
typedef struct Q5f2iEsOwner { char p0[0x20]; Q5f2iEsMember **first; Q5f2iEsMember **last; } Q5f2iEsOwner;
typedef struct Q5f2iEsRec { char p0[0x22c]; u32 f22c; u32 f230; } Q5f2iEsRec;
typedef struct Q5f2iEsSelf { char p0[0x4c]; u8 active; } Q5f2iEsSelf;
extern Q5f2iEsOwner *lbl_88D459E0;
extern void *lbl_88D45AF4, *lbl_88D45AF8;
extern const char lbl_880D41AC[], lbl_880EC43C[], lbl_880EC474[];
extern u32 *ts4_member_state_word_88838BB8(u32 *out, Q5f2iEsOwner *self, int key);
extern void ts4_if_set_u32_off0_8862BE08(Q5f2iEsHandle *out, const char *path);
extern void ts4_xdata_get_u32_88169350(u32 *out, Q5f2iEsHandle *in);
extern int ts4_format_text(char *dst, u32 size, const char *fmt, ...);
extern void *ts4_find_service(u32 id);
extern void ts4_session_close_path_8861A278(void *svc, const char *s);
extern void ts4_if_get_fn_8883F238_88848698(Q5f2iEsMember *m, int flag);
extern void ts4_glue_release_dna_files_8878BEF0(void);
extern void ts4_register_hash_list16_8886BEC8(void);
extern Q5f2iEsRec *ts4_if_call_seq_u32_off50_88793A78(Q5f2iEsSelf *self);
extern void ts4_reset_entries_886E0E60(void *p);
void ts4_glue_end_member_session_8879FF30(Q5f2iEsSelf *self, int id, u8 force);

void ts4_glue_end_member_session_8879FF30(Q5f2iEsSelf *self, int id, u8 force)
{
    struct { char head[0x20]; u32 kind, cur; Q5f2iEsHandle h; char gap[0xc]; char text[0x200]; } l;
    Q5f2iEsRec *rec;
    if (!self->active) return;
    ts4_member_state_word_88838BB8(&l.kind, lbl_88D459E0, id);
    ts4_if_set_u32_off0_8862BE08(&l.h, lbl_880D41AC);
    ts4_xdata_get_u32_88169350(&l.cur, &l.h);
    if (l.cur != 0xCFC05A31 && id != 0) {
        if (l.kind == 0xF5BF4F97) ts4_format_text(l.text, 0x200, lbl_880EC43C, 1);
        else ts4_format_text(l.text, 0x200, lbl_880EC474, 1);
        ts4_session_close_path_8861A278(ts4_find_service(0x403EAA1C), l.text);
    }
    ts4_xdata_get_u32_88169350(&l.kind, &l.h);
    if (l.kind == 0xCFC05A31 || force) {
        Q5f2iEsOwner *o = lbl_88D459E0;
        Q5f2iEsMember *found = 0;
        Q5f2iEsMember **last = o->last;
        Q5f2iEsMember **it;
        for (it = o->first; it != last; ++it) {
            if ((*it)->id == id) { found = *it; break; }
        }
        ts4_if_get_fn_8883F238_88848698(found, 0);
        ts4_glue_release_dna_files_8878BEF0();
        ts4_register_hash_list16_8886BEC8();
    }
    self->active = 0;
    rec = ts4_if_call_seq_u32_off50_88793A78(self);
    if (rec) rec->f22c = rec->f230;
    if (lbl_88D45AF4) ts4_reset_entries_886E0E60(lbl_88D45AF4);
    if (lbl_88D45AF8) ts4_reset_entries_886E0E60(lbl_88D45AF8);
}
