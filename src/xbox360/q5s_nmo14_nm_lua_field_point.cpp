/* 0x881CE758: read the config table field lbl_880E7C10 as a point:
 * a nil field gives (0,0,0,0) and returns 0; otherwise elements 1..3 of
 * the field (each fetched into its own LuaObject temporary through
 * 0x88837820) become x, y, z and w is script constant 0 (1.0); returns 1.
 * Route: LTCG, /Oc. The element value is read through the returned
 * pointer held in a local; reading it straight off the call (or through a
 * by-value operator[]) drops the target's mr copy (40 off). */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5sNmo14PtTmp;
extern "C" void fn_88837880(Q5sNmo14PtTmp *t, void *obj, const char *key);
extern "C" Q5sNmo14PtTmp *ts4_call_seq_u32_off10_88837820(Q5sNmo14PtTmp *out, Q5sNmo14PtTmp *t, int idx);
extern "C" void ts4_lua_ref_reset_881B19A0(Q5sNmo14PtTmp *t);
struct Q5sNmo14PtTmp {
    u32 w0;
    u32 w1;
    int kind;
    u32 w3;
    union {
        const char *data;
        double n;
        int b;
    } v;
    u32 w5, w6;
    Q5sNmo14PtTmp() {}
    Q5sNmo14PtTmp(void *obj, const char *key) { fn_88837880(this, obj, key); }
    ~Q5sNmo14PtTmp() { ts4_lua_ref_reset_881B19A0(this); }
};
struct Q5sNmo14Pt { float x, y, z, w; };
extern "C" const float g_ts4_event_value;
extern "C" const float g_ts4_script_constants[];
extern "C" const char lbl_880E7C10[];

extern "C" u8 ts4_lua_field_point_881CE758(void *cfg, Q5sNmo14Pt *out)
{
    Q5sNmo14PtTmp t(cfg, lbl_880E7C10);
    if (t.kind == 0) {
        out->x = out->y = out->z = out->w = g_ts4_event_value;
        return 0;
    }
    float x, y, z;
    { Q5sNmo14PtTmp e; Q5sNmo14PtTmp *p = ts4_call_seq_u32_off10_88837820(&e, &t, 1); x = (float)p->v.n; }
    { Q5sNmo14PtTmp e; Q5sNmo14PtTmp *p = ts4_call_seq_u32_off10_88837820(&e, &t, 2); y = (float)p->v.n; }
    { Q5sNmo14PtTmp e; Q5sNmo14PtTmp *p = ts4_call_seq_u32_off10_88837820(&e, &t, 3); z = (float)p->v.n; }
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = g_ts4_script_constants[0];
    return 1;
}
