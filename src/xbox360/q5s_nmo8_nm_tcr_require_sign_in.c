/* 0x887AED08: Lua TCR_RequireSignIn(pad, user, flag): fn_88905AA8(TCR service 0xF4F09230, pad, user,
 * flag == "true"); returns 0.
 * Lever AF: the service id goes to ts4_find_service as a one-word struct by value. With a plain u32 the
 * constant was built in r3 after `mr r29` (3 off, src/xbox360/drafts/pr2_script_entry_near.c). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo8TrVal {
    int type;
    u32 reserved;
    union { int integer; double number; } value;
    u8 payload[0x28];
} Q5sNmo8TrVal;
typedef struct Q5sNmo8TrArgs { u8 reserved[0x380]; Q5sNmo8TrVal *items; u32 count; } Q5sNmo8TrArgs;
typedef struct Q5sNmo8TrCtx { u8 reserved[0x10]; Q5sNmo8TrArgs *args; } Q5sNmo8TrCtx;
typedef struct Q5sNmo8TrSvcId { u32 value; } Q5sNmo8TrSvcId;
extern Q5sNmo8TrVal *g_ts4_default_script_value;
extern double g_ts4_script_constants[];
extern const char g_ts4_true_string[];
extern void *ts4_find_service(Q5sNmo8TrSvcId id);
extern u8 ts4_script_string_equals(void *value, const char *text);
extern void fn_88905AA8(void *tcr, int pad, int user, u8 flag);

static Q5sNmo8TrVal *q5s_tr_arg_at(Q5sNmo8TrArgs *a, u32 i)
{
    if (a->count > i) {
        return &a->items[i];
    }
    return g_ts4_default_script_value;
}
static double q5s_tr_arg_number(Q5sNmo8TrVal *v)
{
    if (v->type == 4) {
        return v->value.number;
    } else if (v->type == 1) {
        return v->value.integer;
    }
    return g_ts4_script_constants[11];
}

u32 ts4_script_tcr_require_sign_in_887AED08(Q5sNmo8TrCtx *c)
{
    int pad = (int)q5s_tr_arg_number(q5s_tr_arg_at(c->args, 0));
    int user = (int)q5s_tr_arg_number(q5s_tr_arg_at(c->args, 1));
    u8 flag = ts4_script_string_equals(q5s_tr_arg_at(c->args, 2)->payload, g_ts4_true_string);
    void *t;
    Q5sNmo8TrSvcId sid;
    sid.value = 0xF4F09230u;
    t = ts4_find_service(sid);
    fn_88905AA8(t, pad, user, flag);
    return 0;
}
