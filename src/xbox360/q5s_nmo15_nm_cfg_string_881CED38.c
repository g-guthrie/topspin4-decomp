/* 0x881CED38: returns (hidden out) the string value of config key KEY (by-value ref-counted string, destroyed here): KEY is first rewritten with fn_881CEE58(self, copy of KEY), then looked up in a script ref attached to self->+0x30; kind 4 gives the text at data+0x18, otherwise lbl_880C1320. The key parameter is a pointer (C++ by-value class). Route: LTCG, /Oc. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo15EdStr { char *p; } Q5sNmo15EdStr;
typedef struct Q5sNmo15EdTmp {
    u32 w0;
    u32 w1;
    int kind;
    u32 w3;
    union {
        const char *data;
        double n;
        int b;
    } v;
    void *state;
    u32 w7;
} Q5sNmo15EdTmp;
typedef struct Q5sNmo15EdAlloc Q5sNmo15EdAlloc;
typedef struct Q5sNmo15EdAllocVt { void *f0; void *f4; void (*free)(Q5sNmo15EdAlloc *a, void *hdr); } Q5sNmo15EdAllocVt;
struct Q5sNmo15EdAlloc { Q5sNmo15EdAllocVt *vt; };
typedef struct Q5sNmo15EdHdr { Q5sNmo15EdAlloc *alloc; u32 f4; u32 f8; long refs; } Q5sNmo15EdHdr;
typedef struct Q5sNmo15EdObj {
    u8 pad0[0x30];
    Q5sNmo15EdTmp *cfg;
} Q5sNmo15EdObj;

extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
extern Q5sNmo15EdStr *fn_8818EB10(Q5sNmo15EdStr *out, const Q5sNmo15EdStr *src);
extern Q5sNmo15EdStr *fn_881CEE58(Q5sNmo15EdStr *out, Q5sNmo15EdObj *self, Q5sNmo15EdStr *name);
extern void ts4_if_call_seq_u32_off0_8819B0C8(void *dst, const void *src);
extern void ts4_call_seq_u32_off0_8819AD80(Q5sNmo15EdStr *s);
extern void *ts4_assign_text_from_c_string(void *out, const char *s);
extern void ts4_lua_ref_attach_881B18E0(Q5sNmo15EdTmp *t, void *a, void *b);
extern void ts4_lua_ref_reset_881B19A0(Q5sNmo15EdTmp *t);
extern void fn_88837880(Q5sNmo15EdTmp *t, Q5sNmo15EdTmp *obj, const char *key);
extern const char lbl_880C1320[];

Q5sNmo15EdStr *ts4_obj_config_string_881CED38(Q5sNmo15EdStr *out, Q5sNmo15EdObj *self, Q5sNmo15EdStr *key)
{
    Q5sNmo15EdStr s, r;
    Q5sNmo15EdHdr *h;
    Q5sNmo15EdTmp g, t;
    Q5sNmo15EdTmp *c;
    ts4_if_call_seq_u32_off0_8819B0C8(key, fn_881CEE58(&r, self, fn_8818EB10(&s, key)));
    h = (Q5sNmo15EdHdr *)(r.p - 0x10);
    if (_InterlockedDecrement(&h->refs) == 0)
        h->alloc->vt->free(h->alloc, h);
    c = self->cfg;
    g.kind = 0;
    g.v.b = 0;
    ts4_lua_ref_attach_881B18E0(&g, c->state, &c->kind);
    fn_88837880(&t, &g, key->p);
    if (t.kind == 4) {
        ts4_assign_text_from_c_string(&s, t.v.data + 0x18);
        fn_8818EB10(out, &s);
        ts4_call_seq_u32_off0_8819AD80(&s);
    } else {
        ts4_assign_text_from_c_string(out, lbl_880C1320);
    }
    ts4_lua_ref_reset_881B19A0(&t);
    ts4_lua_ref_reset_881B19A0(&g);
    ts4_call_seq_u32_off0_8819AD80(key);
    return out;
}
