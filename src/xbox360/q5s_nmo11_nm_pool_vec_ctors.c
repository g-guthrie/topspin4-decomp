/* Constructors of objects holding a pool-allocated vector member ({first, last, pool}).
 *
 * The vector's allocator constructor first fetches the default pool into a dead temporary and then
 * fetches the pool into the vector's own pool word (ts4_if_call_seq_u32_lbl_88D45B38_8816DFB8 on a
 * zeroed slot), after clearing first/last/pool.
 *
 * Swing_DLL.xex 0x889375D8 (0x70, vt lbl_880D5B58, vector at +0x10, then ts4_call_seq_u32_off8_889343E8)
 * Swing_DLL.xex 0x88938660 (0xA0, vt lbl_880D5B40, vector at +0x04, ts4_object_finalize, then +0x18 from
 *                           the session context's vtable slot 0x38)
 * Swing_DLL.xex 0x8893A258 (0xCC, no vtable, vector at +0x04, registers callback entries 39 and 40 in the
 *                           session context's callback table (+0x40) when present)
 * Swing_DLL.xex 0x88938740 (0xAC, session context constructor: event base fn_88617D88, vt lbl_880D5D30,
 *                           vector at +0x20, defaults, then g_ts4_session_context = this)
 *
 * Codegen notes: in 0x88938740 the global is stored through a pointer local (keeps its lis late) and
 * +0x34 is stored through a pointer to the field (lever N); the remaining stores are in the target's
 * store order. LTCG /Oc with context pp1_pool_primer.c. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sNmo11PvBuf {
    u32 first;      /* +0x00 */
    u32 last;       /* +0x04 */
    u32 pool;       /* +0x08 */
} Q5sNmo11PvBuf;

typedef struct Q5sNmo11PvObjA {
    const void *vt; u32 w04[3];
    Q5sNmo11PvBuf buf;          /* +0x10 */
    u32 w1c;
    u32 pad20[17];
    u32 w64; u32 w68; u8 b6c; u8 b6d; u8 b6e;
} Q5sNmo11PvObjA;

typedef struct Q5sNmo11PvObjB {
    const void *vt;
    Q5sNmo11PvBuf buf;          /* +0x04 */
    u32 w10; u32 w14; u32 w18; u32 w1c; u32 w20;
    u8 b24; u8 pad25[3]; u32 w28; u8 b2c; u8 pad2d[3]; u32 w30;
} Q5sNmo11PvObjB;

typedef struct Q5sNmo11PvCb { const void *get; const void *fwd; const void *fn; void *ctx; } Q5sNmo11PvCb;
typedef struct Q5sNmo11PvCbList { u32 w0; Q5sNmo11PvCb *items; u32 count; } Q5sNmo11PvCbList;

typedef struct Q5sNmo11PvObjC {
    u32 w00;
    Q5sNmo11PvBuf buf;          /* +0x04 */
    u32 w10;
} Q5sNmo11PvObjC;

typedef struct Q5sNmo11PvSess {
    const void *const *vt;      /* +0x00 */
    char base[0x18];
    u32 w1c;
    Q5sNmo11PvBuf buf;          /* +0x20 */
    u32 w2c; u32 w30; u32 w34; u32 w38; u32 w3c;
    Q5sNmo11PvCbList *cbs;      /* +0x40 */
    u32 w44;
    float f48; float f4c; u32 w50; u32 w54; u32 w58; u32 w5c; u8 b60;
} Q5sNmo11PvSess;

typedef u32 (*Q5sNmo11PvGetFn)(Q5sNmo11PvSess *s, u32 a, u32 b);

extern const char lbl_880D5B58[];
extern const char lbl_880D5B40[];
extern const char lbl_880D5D30[];
extern const float g_ts4_event_value;
extern Q5sNmo11PvSess *g_ts4_session_context;
extern u32 ts4_if_call_seq_u32_lbl_88D45B38_8816DFB8(u32 *slot);
extern void ts4_call_seq_u32_off8_889343E8(Q5sNmo11PvObjA *o);
extern void ts4_object_finalize(Q5sNmo11PvBuf *b);
extern void fn_88617D88(void *o);
extern void ts4_session_field_getter_vcall8_8893A1F8(void);
extern void ts4_tailcall_fn_889340B0_889340E8(void);
extern void fn_8893A110(void);
extern void ts4_session_field_getter_vcall8_8893A0B0(void);
extern void ts4_forward_889340E0(void);
extern void fn_88939FE0(void);

Q5sNmo11PvObjA *ts4_pool_vec_obj_ctor_889375D8(Q5sNmo11PvObjA *o)
{
    Q5sNmo11PvBuf *b;
    o->vt = lbl_880D5B58;
    b = &o->buf;
    {
        u32 tmp = 0;
        ts4_if_call_seq_u32_lbl_88D45B38_8816DFB8(&tmp);
    }
    b->first = 0;
    b->last = 0;
    b->pool = 0;
    ts4_if_call_seq_u32_lbl_88D45B38_8816DFB8(&b->pool);
    o->w1c = 0;
    o->w64 = 0;
    o->w68 = 0;
    o->b6c = 0;
    o->b6d = 0;
    o->b6e = 0;
    ts4_call_seq_u32_off8_889343E8(o);
    return o;
}

Q5sNmo11PvObjB *ts4_pool_vec_obj_ctor_88938660(Q5sNmo11PvObjB *o)
{
    Q5sNmo11PvBuf *b;
    o->vt = lbl_880D5B40;
    b = &o->buf;
    {
        u32 tmp = 0;
        ts4_if_call_seq_u32_lbl_88D45B38_8816DFB8(&tmp);
    }
    b->first = 0;
    b->last = 0;
    b->pool = 0;
    ts4_if_call_seq_u32_lbl_88D45B38_8816DFB8(&b->pool);
    o->w10 = 0;
    o->w14 = 0;
    o->w18 = 0;
    o->w1c = 0;
    o->w20 = 0;
    o->b24 = 0;
    o->w28 = 0;
    o->b2c = 0;
    o->w30 = 0;
    ts4_object_finalize(b);
    o->w18 = ((Q5sNmo11PvGetFn)g_ts4_session_context->vt[0x38 / 4])(g_ts4_session_context, 0, 0);
    return o;
}

Q5sNmo11PvObjC *ts4_pool_vec_cb_ctor_8893A258(Q5sNmo11PvObjC *o)
{
    Q5sNmo11PvBuf *b;
    Q5sNmo11PvSess *s;
    o->w00 = 0;
    b = &o->buf;
    {
        u32 tmp = 0;
        ts4_if_call_seq_u32_lbl_88D45B38_8816DFB8(&tmp);
    }
    b->first = 0;
    b->last = 0;
    b->pool = 0;
    ts4_if_call_seq_u32_lbl_88D45B38_8816DFB8(&b->pool);
    o->w10 = 0;
    s = g_ts4_session_context;
    if (s->cbs->count > 39) {
        Q5sNmo11PvCb *e = &s->cbs->items[39];
        e->get = (const void *)ts4_session_field_getter_vcall8_8893A1F8;
        e->fwd = (const void *)ts4_tailcall_fn_889340B0_889340E8;
        e->fn = (const void *)fn_8893A110;
        e->ctx = o;
    }
    if (s->cbs->count > 40) {
        Q5sNmo11PvCb *e = &s->cbs->items[40];
        e->get = (const void *)ts4_session_field_getter_vcall8_8893A0B0;
        e->fwd = (const void *)ts4_forward_889340E0;
        e->fn = (const void *)fn_88939FE0;
        e->ctx = o;
    }
    return o;
}

Q5sNmo11PvSess *ts4_session_ctx_ctor_88938740(Q5sNmo11PvSess *o)
{
    Q5sNmo11PvBuf *b;
    fn_88617D88(o);
    o->vt = (const void *const *)lbl_880D5D30;
    o->w1c = 0;
    b = &o->buf;
    {
        u32 tmp = 0;
        ts4_if_call_seq_u32_lbl_88D45B38_8816DFB8(&tmp);
    }
    b->first = 0;
    b->last = 0;
    b->pool = 0;
    ts4_if_call_seq_u32_lbl_88D45B38_8816DFB8(&b->pool);
    o->w2c = 0;
    o->w30 = 0;
    o->w38 = 0;
    { u32 *p34 = &o->w34; *p34 = 0xFFFFF; }
    o->f48 = g_ts4_event_value;
    o->w3c = 0;
    o->f4c = g_ts4_event_value;
    o->cbs = 0;
    o->w44 = 0;
    o->b60 = 0;
    o->w50 = 0;
    o->w54 = 0;
    o->w58 = 0;
    o->w5c = 0x14;
    {
        Q5sNmo11PvSess **g = &g_ts4_session_context;
        *g = o;
    }
    return o;
}
