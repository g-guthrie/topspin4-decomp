// Script handlers 0x881D2000 / 0x881D2120: pass arg 0's payload to the
// context object's slot 1 (flag 1 / flag 0). The handlers also build (and
// drop) a text temporary of arg 0 - its string when arg 0 is type 5, "" otherwise
// - which is all that is left of a compiled-out debug use.
// Route: ltcg, /Oc. Verified byte-exact (nmo28) with:
//   TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py
//     src/xbox360/q5s_nmo28_nm_script_obj_apply.cpp <fn>=<addr> --flags /Oc
// Levers:
//  - the dead `cmpwi r10,2` comes from `type == 2 ? (void *)pad : (void *)pad`
//    (both arms fold to the same address; the compare stays);
//  - the flag-guarded temporary destruction (r31 bits 1 and 2) comes from a
//    C++ conditional expression whose arms build two different temporaries,
//    bound to a const reference of an empty inline function.
typedef unsigned int q5s_nmo28_sa_u32;
typedef unsigned char q5s_nmo28_sa_u8;

#ifdef _MSC_VER
#define Q5S_NMO28_SA_INL static __forceinline
#else
#define Q5S_NMO28_SA_INL static inline __attribute__((unused))
#endif

struct Q5sNmo28SaVal { int type; q5s_nmo28_sa_u32 reserved; double value; q5s_nmo28_sa_u8 pad[0x28]; };
struct Q5sNmo28SaArgs { q5s_nmo28_sa_u8 reserved[0x380]; Q5sNmo28SaVal *items; q5s_nmo28_sa_u32 count; };
struct Q5sNmo28SaObj;
struct Q5sNmo28SaObjVt { void *s0; void (*apply)(Q5sNmo28SaObj *o, void *v, int flag); };
struct Q5sNmo28SaObj { Q5sNmo28SaObjVt *vt; };
struct Q5sNmo28SaCtx { Q5sNmo28SaObj *obj; q5s_nmo28_sa_u8 reserved[0xc]; Q5sNmo28SaArgs *args; };

extern "C" Q5sNmo28SaVal *g_ts4_default_script_value;
extern "C" void fn_8818EB10(char **out, void *src);
extern "C" void *ts4_assign_text_from_c_string(char **out, const char *s);
extern "C" void ts4_call_seq_u32_off0_8819AD80(char **s);
extern "C" const char lbl_880C1320[]; // ""

struct Q5sNmo28SaText {
    char *p;
    Q5sNmo28SaText(void *src) { fn_8818EB10(&p, src); }
    Q5sNmo28SaText(const char *s) { ts4_assign_text_from_c_string(&p, s); }
    ~Q5sNmo28SaText() { ts4_call_seq_u32_off0_8819AD80(&p); }
};

Q5S_NMO28_SA_INL Q5sNmo28SaVal *q5s_nmo28_sa_arg_at(Q5sNmo28SaArgs *a, q5s_nmo28_sa_u32 i)
{
    if (a->count > i) return &a->items[i];
    return g_ts4_default_script_value;
}

Q5S_NMO28_SA_INL void q5s_nmo28_sa_debug(const Q5sNmo28SaText &) {}

Q5S_NMO28_SA_INL void *q5s_nmo28_sa_payload(Q5sNmo28SaCtx *c)
{
    void *o = q5s_nmo28_sa_arg_at(c->args, 0)->type == 2
        ? (void *)q5s_nmo28_sa_arg_at(c->args, 0)->pad
        : (void *)q5s_nmo28_sa_arg_at(c->args, 0)->pad;
    q5s_nmo28_sa_debug(q5s_nmo28_sa_arg_at(c->args, 0)->type == 5
        ? Q5sNmo28SaText((void *)q5s_nmo28_sa_arg_at(c->args, 0)->pad)
        : Q5sNmo28SaText(lbl_880C1320));
    return o;
}

extern "C" int ts4_script_obj_apply_on_881D2000(Q5sNmo28SaCtx *c)
{
    void *o = q5s_nmo28_sa_payload(c);
    c->obj->vt->apply(c->obj, o, 1);
    return 0;
}

extern "C" int ts4_script_obj_apply_off_881D2120(Q5sNmo28SaCtx *c)
{
    void *o = q5s_nmo28_sa_payload(c);
    c->obj->vt->apply(c->obj, o, 0);
    return 0;
}
