/* Q5S r7 rules: push a pad's player label to its script entry (Swing_DLL.xex 0x8886B970). */
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Q5sR7Text { char *p; char *last; char *end; } Q5sR7Text;
typedef struct Q5sR7Range { u32 a, b, c; } Q5sR7Range;
typedef struct Q5sR7EntrySub { char pad_00[0xC]; u32 count; } Q5sR7EntrySub;
typedef struct Q5sR7PadEntry {
    char pad_000[0x40];
    Q5sR7EntrySub sub;          /* +0x040 */
    char pad_050[0x130];
    int pad;                    /* +0x180 */
} Q5sR7PadEntry;
typedef struct Q5sR7PadTable {
    char pad_00[0x20];
    Q5sR7PadEntry **first;      /* +0x20 */
    Q5sR7PadEntry **last;       /* +0x24 */
} Q5sR7PadTable;

extern u8 ts4_pad_signed_in_not_flagged_88867310(int pad);
extern Q5sR7Range *ts4_glue_front_handle_88923380(Q5sR7Range *out, Q5sR7EntrySub *src);
extern Q5sR7Text *ts4_assign_formatted_text(Q5sR7Text *t, const char *s);
extern void ts4_call_seq_lbl_880D91F4_8886B4D0(int pad, Q5sR7Text *t);
extern void ts4_if_get_fn_8883F238_88844310(u32 obj, char *text);
extern void ts4_destroy_owned_object(void *p);
extern char lbl_880C1320[];

static __inline int q5s_r7_sub_live(Q5sR7EntrySub *s) { return s != 0 && s->count != 0; }

/* Swing_DLL.xex 0x8886B970 */
void ts4_rules_pad_label_push_8886B970(Q5sR7PadTable *self, int pad)
{
    Q5sR7PadEntry **it;
    Q5sR7PadEntry **end;
    Q5sR7PadEntry *e = 0;
    if (!ts4_pad_signed_in_not_flagged_88867310(pad))
        return;
    end = self->last;
    for (it = self->first; it != end; it++) {
        if ((*it)->pad == pad) {
            e = *it;
            break;
        }
    }
    if (e != 0 && q5s_r7_sub_live(&e->sub)) {
        Q5sR7Range r;
        Q5sR7Range *rp = ts4_glue_front_handle_88923380(&r, &e->sub);
        Q5sR7Text t;
        u32 obj = rp->c;
        ts4_assign_formatted_text(&t, lbl_880C1320);
        ts4_call_seq_lbl_880D91F4_8886B4D0(pad, &t);
        ts4_if_get_fn_8883F238_88844310(obj, t.p);
        ts4_destroy_owned_object(t.p);
    }
}
