/* 0x8879FD18: Lua handler: id = (u32)arg0 (number or integer, else
 * constant pool[11]), name = copy of the arg1 string (fn_8818EB10),
 * on = (arg2 == "true"); when the music object lbl_88D45A64 exists, call
 * ts4_obj_vcall_28_then_2c_88778E88(obj, &id, &name, on). Releases the
 * name inline and returns 0.
 * Route: ltcg, /Oc.
 * Levers: (1) the id is converted into a register local and copied into a
 * separate address-taken `key` before the null test (stw after the equals
 * call, sharing the fctidz slot); (2) ts4_script_string_equals is declared
 * returning u32 so the result goes to r6 with no clrlwi; (3) fn_8818EB10 is
 * NOT noalias here: noalias let the default-value load be held in a saved
 * register across the calls. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo26MsVal {
    int type;
    u32 reserved;
    union { int integer; double number; } value;
    u8 payload[0x28];
} Q5sNmo26MsVal;
typedef struct Q5sNmo26MsArgs { u8 reserved[0x380]; Q5sNmo26MsVal *items; u32 count; } Q5sNmo26MsArgs;
typedef struct Q5sNmo26MsCtx { u8 reserved[0x10]; Q5sNmo26MsArgs *args; } Q5sNmo26MsCtx;
typedef struct Q5sNmo26MsAlloc Q5sNmo26MsAlloc;
typedef struct Q5sNmo26MsAllocVt { void *f0; void *f4; void (*free)(Q5sNmo26MsAlloc *a, void *hdr); } Q5sNmo26MsAllocVt;
struct Q5sNmo26MsAlloc { Q5sNmo26MsAllocVt *vt; };
typedef struct Q5sNmo26MsHdr { Q5sNmo26MsAlloc *alloc; u32 f4; u32 f8; long refs; } Q5sNmo26MsHdr;

extern Q5sNmo26MsVal *g_ts4_default_script_value;
extern const double g_ts4_script_constants[];
extern char g_ts4_true_string[];
extern void *lbl_88D45A64;
extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
extern void fn_8818EB10(char **out, void *src);
extern u32 ts4_script_string_equals(void *value, const void *key);
extern void ts4_obj_vcall_28_then_2c_88778E88(void *obj, u32 *key, char **text, u32 f);

static Q5sNmo26MsVal *q5s_nmo26_ms_arg_at(Q5sNmo26MsArgs *a, u32 i)
{
    if (a->count > i)
        return &a->items[i];
    return g_ts4_default_script_value;
}

static double q5s_nmo26_ms_arg_number(Q5sNmo26MsVal *v)
{
    if (v->type == 4)
        return v->value.number;
    else if (v->type == 1)
        return v->value.integer;
    return g_ts4_script_constants[11];
}

u32 ts4_script_music_set_by_id_8879FD18(Q5sNmo26MsCtx *c)
{
    u32 id;
    char *name;
    u32 on;
    u32 key;
    char *p;
    Q5sNmo26MsHdr *h;
    id = (u32)q5s_nmo26_ms_arg_number(q5s_nmo26_ms_arg_at(c->args, 0));
    fn_8818EB10(&name, q5s_nmo26_ms_arg_at(c->args, 1)->payload);
    on = ts4_script_string_equals(q5s_nmo26_ms_arg_at(c->args, 2)->payload, g_ts4_true_string);
    key = id;
    if (lbl_88D45A64 != 0) {
        ts4_obj_vcall_28_then_2c_88778E88(lbl_88D45A64, &key, &name, on);
    }
    p = name;
    h = (Q5sNmo26MsHdr *)(p - 0x10);
    if (_InterlockedDecrement(&h->refs) == 0)
        h->alloc->vt->free(h->alloc, h);
    return 0;
}
