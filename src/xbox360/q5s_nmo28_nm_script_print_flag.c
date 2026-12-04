/* 0x8879FBD8: Lua handler: name = copy of the arg0 string (fn_8818EB10),
 * flag = (arg1 == "true"); formats lbl_880EAE08 (true) or lbl_880EAE48
 * (false) with the name into a zeroed 0x200 buffer and sends it through
 * lbl_88D45B1C->+0x224 (vtable slot 0x44); releases the name and returns
 * the send result.
 * Route: ltcg, /Oc, --context src/xbox360/q5s_eng_format_text.c.
 * Levers: the format call written in both arms of an if/else (the shared
 * argument setup is hoisted above the branch), the name local volatile and
 * read inside each arm (lwz straight into r31), and ts4_memset declared
 * __declspec(noalias) (moves the name load up to just after the clrlwi). */
#ifdef _MSC_VER
#define Q5S_NMO28_PF_NOALIAS __declspec(noalias)
#else
#define Q5S_NMO28_PF_NOALIAS
#endif
typedef unsigned int q5s_nmo28_pf_u32;
typedef unsigned char q5s_nmo28_pf_u8;
typedef struct Q5sNmo28PfVal { int type; q5s_nmo28_pf_u32 reserved; union { int integer; double number; } value; q5s_nmo28_pf_u8 payload[0x28]; } Q5sNmo28PfVal;
typedef struct Q5sNmo28PfArgs { q5s_nmo28_pf_u8 reserved[0x380]; Q5sNmo28PfVal *items; q5s_nmo28_pf_u32 count; } Q5sNmo28PfArgs;
typedef struct Q5sNmo28PfCtx { q5s_nmo28_pf_u8 reserved[0x10]; Q5sNmo28PfArgs *args; } Q5sNmo28PfCtx;
typedef struct Q5sNmo28PfAlloc Q5sNmo28PfAlloc;
typedef struct Q5sNmo28PfAllocVt { void *f0; void *f4; void (*free)(Q5sNmo28PfAlloc *a, void *hdr); } Q5sNmo28PfAllocVt;
struct Q5sNmo28PfAlloc { Q5sNmo28PfAllocVt *vt; };
typedef struct Q5sNmo28PfHdr { Q5sNmo28PfAlloc *alloc; q5s_nmo28_pf_u32 f4; q5s_nmo28_pf_u32 f8; long refs; } Q5sNmo28PfHdr;
typedef struct Q5sNmo28PfSink Q5sNmo28PfSink;
typedef struct Q5sNmo28PfSinkVt { void *s[17]; q5s_nmo28_pf_u32 (*send)(Q5sNmo28PfSink *s, const char *text); } Q5sNmo28PfSinkVt;
struct Q5sNmo28PfSink { Q5sNmo28PfSinkVt *vt; };
typedef struct Q5sNmo28PfMgr { q5s_nmo28_pf_u8 reserved[0x224]; Q5sNmo28PfSink *sink; } Q5sNmo28PfMgr;

extern Q5sNmo28PfVal *g_ts4_default_script_value;
extern char g_ts4_true_string[];
extern const char lbl_880EAE08[];
extern const char lbl_880EAE48[];
extern Q5sNmo28PfMgr *lbl_88D45B1C;
extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
extern void fn_8818EB10(char **out, void *src);
extern q5s_nmo28_pf_u8 ts4_script_string_equals(void *value, const void *key);
extern Q5S_NMO28_PF_NOALIAS void *ts4_memset(void *d, int c, q5s_nmo28_pf_u32 n);
extern int ts4_format_text(char *dst, unsigned size, const char *fmt, ...);

static Q5sNmo28PfVal *q5s_nmo28_pf_arg_at(Q5sNmo28PfArgs *a, q5s_nmo28_pf_u32 i)
{
    if (a->count > i) {
        return &a->items[i];
    }
    return g_ts4_default_script_value;
}

static void q5s_nmo28_pf_release(char *s)
{
    Q5sNmo28PfHdr *h = (Q5sNmo28PfHdr *)(s - 0x10);
    if (_InterlockedDecrement(&h->refs) == 0)
        h->alloc->vt->free(h->alloc, h);
}

q5s_nmo28_pf_u32 ts4_script_print_flag_8879FBD8(Q5sNmo28PfCtx *c)
{
    char *volatile name;
    q5s_nmo28_pf_u8 flag;
    char buf[0x200];
    q5s_nmo28_pf_u32 r;
    char *p;
    fn_8818EB10((char **)&name, q5s_nmo28_pf_arg_at(c->args, 0)->payload);
    flag = ts4_script_string_equals(q5s_nmo28_pf_arg_at(c->args, 1)->payload, g_ts4_true_string);
    ts4_memset(buf, 0, 0x200);
    if (flag) {
        p = name;
        ts4_format_text(buf, 0x200, lbl_880EAE08, p);
    } else {
        p = name;
        ts4_format_text(buf, 0x200, lbl_880EAE48, p);
    }
    r = lbl_88D45B1C->sink->vt->send(lbl_88D45B1C->sink, buf);
    q5s_nmo28_pf_release(p);
    return r;
}
