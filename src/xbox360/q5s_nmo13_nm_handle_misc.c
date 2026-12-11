/* nmo13 2026-12-02: small handle/record helpers next to the 16-byte link table (Swing_DLL.xex 0x88615080..0x8861DF38).
 *   0x88615080: fill a message record: kind 7, value from *src (read first), flag byte 1, arg and extra word.
 *               The f4 store goes through a pointer (lever N) to sit before the flag byte as in the target.
 *   0x8861CB90: reset a record: clear the link vector at +0x2c (last = copy(last, last, first)), erase all of the
 *               vector at +0x1c, null the link at +0x28, reset the sub-object at +0x38, clear the byte at +8 and
 *               drop the tail of the vector at +0x10.
 *   0x8861CD70: find the child of handle h with the given key (ts4_ent_find_child_key_8860A2A8) and, when found,
 *               hand it to fn_8861C830. Needs that callee in LTCG context with /Ob0 so the table stays in r6.
 *   0x8861DF38: bind a record from a 12-byte id: resolve it (hash 0x5620C86B), register its module id, then look up
 *               its second word in the id registry lbl_88D45B38 (0 without a registry). The lookup is an inline
 *               helper with a zero-initialised result so the li 0 is hoisted above the registry load.
 * Route: LTCG /Oc with flags(/Ob0):src/xbox360/q5s_nmo3_nm_ent_table.c as context. */
typedef unsigned int u32;
typedef unsigned char u8;

/* ---- 0x88615080 ---- */
typedef struct Q5sNmo13Msg { u32 f0; u32 val; u32 f8; u32 extra; u32 kind; u32 arg; u32 f18; u8 flag; } Q5sNmo13Msg;

void ts4_msg_init_kind7_88615080(Q5sNmo13Msg *m, u32 arg, const u32 *src, u32 extra)
{
    u32 v = *src;
    m->arg = arg;
    m->kind = 7;
    { u32 *q = &m->val; *q = v; }
    m->flag = 1;
    m->extra = extra;
}

/* ---- 0x8861CB90 ---- */
typedef struct Q5sNmo13Vec { char *first; char *last; } Q5sNmo13Vec;
typedef struct Q5sNmo13Rec {
    u32 f0; u32 f4; u8 f8; u8 p9[7];
    u8 tail[0xc];          /* +0x10 */
    Q5sNmo13Vec a;         /* +0x1c */
    u32 f24;
    u32 link;              /* +0x28 */
    Q5sNmo13Vec b;         /* +0x2c */
    u32 f34;
    u8 sub[0x20];          /* +0x38 */
} Q5sNmo13Rec;
extern char *fn_882862E8(char *first, char *last, char *dest);
extern void fn_882808A8(Q5sNmo13Vec *v, char *first, char *last);
extern void ts4_dc0crobj_reset_88616A70(void *o);
extern void ts4_vec204_move_tail_881B9148(void *p);

void ts4_record_reset_8861CB90(Q5sNmo13Rec *s)
{
    Q5sNmo13Vec *b = &s->b;
    b->last = fn_882862E8(b->last, b->last, b->first);
    fn_882808A8(&s->a, s->a.first, s->a.last);
    s->link = 0xfffff;
    ts4_dc0crobj_reset_88616A70(s->sub);
    s->f8 = 0;
    ts4_vec204_move_tail_881B9148(s->tail);
}

/* ---- 0x8861CD70 ---- */
typedef struct Q5sNmo13EntTab Q5sNmo13EntTab;
typedef struct Q5sNmo13HObj { u32 f0; Q5sNmo13EntTab *t; } Q5sNmo13HObj;
typedef struct Q5sNmo13HId { u32 a; u32 id; } Q5sNmo13HId;
extern u32 ts4_ent_find_child_key_8860A2A8(Q5sNmo13EntTab *t, const u32 *key, u32 id);
extern void fn_8861C830(void *, u32);

void ts4_handle_child_key_apply_8861CD70(Q5sNmo13HObj *o, Q5sNmo13HId *h, const u32 *key)
{
    Q5sNmo13EntTab *t = o->t;
    u32 c = ts4_ent_find_child_key_8860A2A8(t, key, h->id);
    if (c != 0xfffff)
        fn_8861C830(t, c);
}

/* ---- 0x8861DF38 ---- */
typedef struct Q5sNmo13Id12 { u32 a; u32 b; u32 c; } Q5sNmo13Id12;
typedef struct Q5sNmo13IdRec { u32 module; u32 reg_id; } Q5sNmo13IdRec;
typedef struct Q5sNmo13Bound { u8 pad[0x2c]; u32 reg; } Q5sNmo13Bound;
extern Q5sNmo13IdRec *ts4_glue_handle_resolve_88923530(u32 c, Q5sNmo13Id12 id, u32 key);
extern void *ts4_module_register_88617788(char *o, u32 id);
extern u32 ts4_id_registry_find_88618998(void *reg, u32 id);
extern void *lbl_88D45B38;

static __inline u32 q5s_nmo13_registry_find(u32 id)
{
    u32 r = 0;
    if (lbl_88D45B38 != 0) r = ts4_id_registry_find_88618998(lbl_88D45B38, id);
    return r;
}

void ts4_record_bind_id12_8861DF38(Q5sNmo13Bound *self, Q5sNmo13Id12 id)
{
    Q5sNmo13IdRec *r = ts4_glue_handle_resolve_88923530(id.c, id, 0x5620C86B);
    ts4_module_register_88617788((char *)self, r->module);
    self->reg = q5s_nmo13_registry_find(r->reg_id);
}
