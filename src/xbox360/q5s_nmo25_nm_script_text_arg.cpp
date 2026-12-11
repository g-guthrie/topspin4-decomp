// Script handler (cx35 family): look up a named script object and hand its
// sub-object a by-value copy of the formatted text in arg 1.
// Route: ltcg, /Oc.
// Levers:
//  - C++ RAII text temporary: the by-value argument copy is built with the
//    copy constructor and both temporaries are destroyed before the inline
//    name release, as in the target.
//  - ts4_assign_formatted_text is declared __declspec(noalias): without it the
//    copy reloads t.p and the stack slots move.
//  - fam4_refstr.h is included inside extern "C" so _InterlockedDecrement
//    stays the intrinsic (a C++ declaration turns it into a mangled call).
extern "C" {
#include "fam4_refstr.h"
}

typedef unsigned int q5s_nmo25_ta_u32;
typedef unsigned char q5s_nmo25_ta_u8;

#ifdef _MSC_VER
#define Q5S_NMO25_TA_INL static __forceinline
#define Q5S_NMO25_TA_NOALIAS __declspec(noalias)
#else
#define Q5S_NMO25_TA_INL static inline __attribute__((unused))
#define Q5S_NMO25_TA_NOALIAS
#endif

struct Q5sNmo25TaVal {
    int type;
    q5s_nmo25_ta_u32 reserved;
    union { int integer; double number; } value;
    q5s_nmo25_ta_u8 pad[0x28];
};

struct Q5sNmo25TaArgs {
    q5s_nmo25_ta_u8 reserved[0x380];
    Q5sNmo25TaVal *items;
    q5s_nmo25_ta_u32 count;
};

struct Q5sNmo25TaCtx {
    q5s_nmo25_ta_u8 reserved[4];
    q5s_nmo25_ta_u32 self;
    q5s_nmo25_ta_u8 reserved2[8];
    Q5sNmo25TaArgs *args;
};

struct Q5sNmo25TaSub;

struct Q5sNmo25TaObj {
    q5s_nmo25_ta_u8 pad[0x28];
    Q5sNmo25TaSub *sub; // +0x28
};

extern "C" Q5sNmo25TaVal *g_ts4_default_script_value;
extern "C" void fn_8818EB10(char **out, void *src);
extern "C" Q5sNmo25TaObj **fn_881FFA10(void **h, q5s_nmo25_ta_u32 self, char **name, q5s_nmo25_ta_u32 one);
extern "C" void ts4_if_atomic_interlocked_dec_881876D0(void *h);
extern "C" Q5S_NMO25_TA_NOALIAS void ts4_assign_formatted_text(void *dst, void *src);
extern "C" void ts4_destroy_owned_object(void *p);

// One-word formatted text handle.
struct Q5sNmo25TaText {
    void *p;
    Q5sNmo25TaText(void *s) { ts4_assign_formatted_text(this, s); }
    Q5sNmo25TaText(const Q5sNmo25TaText &o) { ts4_assign_formatted_text(this, o.p); }
    ~Q5sNmo25TaText() { ts4_destroy_owned_object(p); }
};

extern "C" void fn_88797570(Q5sNmo25TaSub *o, Q5sNmo25TaText t);

Q5S_NMO25_TA_INL Q5sNmo25TaVal *q5s_nmo25_ta_arg_at(Q5sNmo25TaArgs *a, q5s_nmo25_ta_u32 i)
{
    if (a->count > i) return &a->items[i];
    return g_ts4_default_script_value;
}

// 0x887A8898: obj(arg0)->sub receives a copy of the text in arg 1.
extern "C" q5s_nmo25_ta_u32 ts4_script_obj_set_text_arg_887A8898(Q5sNmo25TaCtx *c)
{
    char *volatile name; void *h; Q5sNmo25TaSub *o;
    fn_8818EB10((char **)&name, q5s_nmo25_ta_arg_at(c->args, 0)->pad);
    {
        Q5sNmo25TaText t(*(void **)q5s_nmo25_ta_arg_at(c->args, 1)->pad);
        o = (*fn_881FFA10(&h, c->self, (char **)&name, 1))->sub;
        if (h) { ts4_if_atomic_interlocked_dec_881876D0(h); h = 0; }
        fn_88797570(o, t);
    }
    ts4_str_release(name);
    return 0;
}
