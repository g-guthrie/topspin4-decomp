/* nearmiss: 3 off (nmo9 2026-12-02, LTCG /Oc); blocker: the count load for argument 1 is scheduled above the
 * fctiwz/stfd of argument 0 (target: fctiwz, stfd, then lwz 0x384).
 * Swing_DLL.xex 0x8879F328 (0x114): Lua handler: id = (int)arg0, name = copy of arg1 string (fn_8818EB10),
 * fn_88853540(lbl_88D459E0, id, name), release the string inline. Returns 0.
 * Without an address-taken out slot (p = fn(src) form, wrong for the call) the order is right, so the &name call
 * argument causes the hoist. Tried: id declared/initialised in different places, block-scoped name, args local
 * (worse), static and __forceinline helpers, an int-arg helper taking the ctx, double temp, long id,
 * struct out-slot, non-volatile name (7-11 off: r5/r31 copy order), volatile cast on read, C++ RAII string
 * with inline ctor/dtor (11 off). Best is lever AH (`char *volatile name`). Template: cx31_script_a.c
 * ts4_script_profile_available_88782930 (same int-then-arg1 shape, matches with the order right). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo9SnVal {
    int type;
    u32 reserved;
    union { int integer; double number; } value;
    u8 payload[0x28];
} Q5sNmo9SnVal;
typedef struct Q5sNmo9SnArgs { u8 reserved[0x380]; Q5sNmo9SnVal *items; u32 count; } Q5sNmo9SnArgs;
typedef struct Q5sNmo9SnCtx { u8 reserved[0x10]; Q5sNmo9SnArgs *args; } Q5sNmo9SnCtx;
typedef struct Q5sNmo9SnAlloc Q5sNmo9SnAlloc;
typedef struct Q5sNmo9SnAllocVt { void *f0; void *f4; void (*free)(Q5sNmo9SnAlloc *a, void *hdr); } Q5sNmo9SnAllocVt;
struct Q5sNmo9SnAlloc { Q5sNmo9SnAllocVt *vt; };
typedef struct Q5sNmo9SnHdr { Q5sNmo9SnAlloc *alloc; u32 f4; u32 f8; long refs; } Q5sNmo9SnHdr;

extern Q5sNmo9SnVal *g_ts4_default_script_value;
extern double g_ts4_script_constants[];
extern void *lbl_88D459E0;
extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
extern void fn_8818EB10(char *volatile *out, void *src);
extern void fn_88853540(void *m, int id, char *name);

static Q5sNmo9SnVal *q5s_sn_arg_at(Q5sNmo9SnArgs *a, u32 i)
{
    if (a->count > i) {
        return &a->items[i];
    }
    return g_ts4_default_script_value;
}

static double q5s_sn_arg_number(Q5sNmo9SnVal *v)
{
    if (v->type == 4) {
        return v->value.number;
    } else if (v->type == 1) {
        return v->value.integer;
    }
    return g_ts4_script_constants[11];
}

u32 ts4_script_set_name_8879F328(Q5sNmo9SnCtx *c)
{
    char *volatile name;
    int id;
    char *p;
    Q5sNmo9SnHdr *h;
    id = (int)q5s_sn_arg_number(q5s_sn_arg_at(c->args, 0));
    fn_8818EB10(&name, q5s_sn_arg_at(c->args, 1)->payload);
    p = name;
    fn_88853540(lbl_88D459E0, id, p);
    h = (Q5sNmo9SnHdr *)(p - 0x10);
    if (_InterlockedDecrement(&h->refs) == 0)
        h->alloc->vt->free(h->alloc, h);
    return 0;
}
