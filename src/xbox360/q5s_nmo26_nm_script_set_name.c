/* 0x8879F328: Lua handler: id = (int)arg0, name = copy of the arg1 string
 * (fn_8818EB10), fn_88853540(lbl_88D459E0, id, name), release the string
 * inline. Returns 0.
 * Route: ltcg, /Oc.
 * Lever (DJ): fn_8818EB10, which receives &name, is declared
 * __declspec(noalias). That keeps the count load for argument 1 after the
 * fctiwz/stfd of argument 0 (the nmo9 draft, 3 off with `char *volatile name`,
 * had it hoisted); the name is a plain local. */
#ifdef _MSC_VER
#define Q5S_NMO26_SN_NOALIAS __declspec(noalias)
#else
#define Q5S_NMO26_SN_NOALIAS
#endif
typedef unsigned int q5s_nmo26_sn_u32;
typedef unsigned char q5s_nmo26_sn_u8;
typedef struct Q5sNmo26SnVal {
    int type;
    q5s_nmo26_sn_u32 reserved;
    union { int integer; double number; } value;
    q5s_nmo26_sn_u8 payload[0x28];
} Q5sNmo26SnVal;
typedef struct Q5sNmo26SnArgs { q5s_nmo26_sn_u8 reserved[0x380]; Q5sNmo26SnVal *items; q5s_nmo26_sn_u32 count; } Q5sNmo26SnArgs;
typedef struct Q5sNmo26SnCtx { q5s_nmo26_sn_u8 reserved[0x10]; Q5sNmo26SnArgs *args; } Q5sNmo26SnCtx;
typedef struct Q5sNmo26SnAlloc Q5sNmo26SnAlloc;
typedef struct Q5sNmo26SnAllocVt { void *f0; void *f4; void (*free)(Q5sNmo26SnAlloc *a, void *hdr); } Q5sNmo26SnAllocVt;
struct Q5sNmo26SnAlloc { Q5sNmo26SnAllocVt *vt; };
typedef struct Q5sNmo26SnHdr { Q5sNmo26SnAlloc *alloc; q5s_nmo26_sn_u32 f4; q5s_nmo26_sn_u32 f8; long refs; } Q5sNmo26SnHdr;

extern Q5sNmo26SnVal *g_ts4_default_script_value;
extern double g_ts4_script_constants[];
extern void *lbl_88D459E0;
extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
extern Q5S_NMO26_SN_NOALIAS void fn_8818EB10(char **out, void *src);
extern void fn_88853540(void *m, int id, char *name);

static Q5sNmo26SnVal *q5s_nmo26_sn_arg_at(Q5sNmo26SnArgs *a, q5s_nmo26_sn_u32 i)
{
    if (a->count > i) {
        return &a->items[i];
    }
    return g_ts4_default_script_value;
}

static double q5s_nmo26_sn_arg_number(Q5sNmo26SnVal *v)
{
    if (v->type == 4) {
        return v->value.number;
    } else if (v->type == 1) {
        return v->value.integer;
    }
    return g_ts4_script_constants[11];
}

q5s_nmo26_sn_u32 ts4_script_set_name_8879F328(Q5sNmo26SnCtx *c)
{
    char *name;
    int id;
    char *p;
    Q5sNmo26SnHdr *h;
    id = (int)q5s_nmo26_sn_arg_number(q5s_nmo26_sn_arg_at(c->args, 0));
    fn_8818EB10(&name, q5s_nmo26_sn_arg_at(c->args, 1)->payload);
    p = name;
    fn_88853540(lbl_88D459E0, id, p);
    h = (Q5sNmo26SnHdr *)(p - 0x10);
    if (_InterlockedDecrement(&h->refs) == 0)
        h->alloc->vt->free(h->alloc, h);
    return 0;
}
