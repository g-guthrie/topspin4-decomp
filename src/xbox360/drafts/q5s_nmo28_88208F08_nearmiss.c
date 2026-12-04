/* q5s_nmo28 near miss: 0x88208F08 (size 0x100), highlight-style refresh of a
   grid item; 13 instructions off, register allocation only.
   Check: TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py
          src/xbox360/drafts/q5s_nmo28_88208F08_nearmiss.c fn_88208F08=0x88208F08 --flags /Oc
   Blocker: the target keeps col (r4) in r28, row (r5) in r29 (shared with the
   result r) and item (r6) in r30; this form gives col r29, row r30, item r28.
   Control flow, frame and every load/store already match.
   Tried without success (nmo28): C++ RAII text temporary; the guarded part as
   a static __forceinline helper with the vt calls in the caller; reusing row
   for the result; local copies of item, or of col/row; `active != 0`. */
typedef unsigned int u32;
typedef struct Q5sNmo28HlItem { u32 f0; u32 f4; u32 key; int result; } Q5sNmo28HlItem;
typedef struct Q5sNmo28HlList Q5sNmo28HlList;
typedef struct Q5sNmo28HlListVt { void *s0[10]; u32 (*size)(Q5sNmo28HlList *l); } Q5sNmo28HlListVt;
struct Q5sNmo28HlList { Q5sNmo28HlListVt *vt; };
typedef struct Q5sNmo28HlSelf Q5sNmo28HlSelf;
typedef struct Q5sNmo28HlSelfVt {
    void *s0[24];
    void (*apply_a)(Q5sNmo28HlSelf *s, Q5sNmo28HlItem *it);
    void (*apply_b)(Q5sNmo28HlSelf *s, Q5sNmo28HlItem *it);
} Q5sNmo28HlSelfVt;
struct Q5sNmo28HlSelf {
    Q5sNmo28HlSelfVt *vt;
    unsigned char pad[0x20];
    Q5sNmo28HlList *list;     /* +0x24 */
    unsigned char pad2[0x3a];
    unsigned char active;     /* +0x62 */
    unsigned char pad3[0x19];
    u32 row;                  /* +0x7c */
    u32 col;                  /* +0x80 */
    unsigned char pad4[0x30];
    u32 min_size;             /* +0xb4 */
};
extern const char lbl_880E84D8[];
extern const char lbl_880E9DA4[];
extern const char lbl_880E9DB0[];
extern void *ts4_assign_text_from_c_string(char **out, const char *s);
extern void ts4_call_seq_u32_off0_8819AD80(char **s);
extern int fn_88209008(Q5sNmo28HlSelf *self, u32 key, char **style);

int fn_88208F08(Q5sNmo28HlSelf *self, u32 col, u32 row, Q5sNmo28HlItem *item)
{
    if (self->active && self->list->vt->size(self->list) > self->min_size) {
        const char *s;
        char *name;
        int r;
        if (row == self->row && col == self->col)
            s = lbl_880E84D8;
        else if (row == self->row)
            s = lbl_880E9DA4;
        else if (col == self->col)
            s = lbl_880E9DB0;
        else
            goto done;
        ts4_assign_text_from_c_string(&name, s);
        r = fn_88209008(self, item->key, &name);
        ts4_call_seq_u32_off0_8819AD80(&name);
        if (r != 0)
            item->result = r;
    }
done:
    self->vt->apply_a(self, item);
    self->vt->apply_b(self, item);
    return 1;
}
