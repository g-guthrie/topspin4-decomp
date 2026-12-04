/* q5s_nmo28 near miss: 0x881D82B0 (size 0x114), best 27 instructions off.
   Check: TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py
          src/xbox360/drafts/q5s_nmo28_881D82B0_nearmiss.c fn_881D82B0=0x881D82B0 --flags /Oc
   Blocker: the target loads the name handle (lwz r30,0x50(r1)) once before the
   find loop and keeps it in r30 across the fn_885630C0 call; this form reloads
   it from the stack after each call.
   Tried without success (nmo28): find loop as a static __forceinline helper (plain
   static __inline is not inlined, size 0xb0); count hoisted to a local;
   noalias on fn_885630C0, ts4_assign_text_from_c_string and
   ts4_call_seq_u32_off0_8819AD80; __restrict on the name; copying the key into a
   local (still reloaded); passing the key by value (frame grows to 0xb0);
   adding assign_text_from_c_string.c and fam4_refstr_000.c as --context
   (callees get inlined: size 0x150, 45 off). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo28TlName { char *name; u32 f4; } Q5sNmo28TlName;
typedef struct Q5sNmo28TlGroup { unsigned char pad[0x20]; Q5sNmo28TlName *names; int count; unsigned char pad2[4]; } Q5sNmo28TlGroup;
typedef struct Q5sNmo28TlItem { unsigned char pad[8]; short group; short sel; } Q5sNmo28TlItem;
typedef struct Q5sNmo28TlSelf Q5sNmo28TlSelf;
typedef struct Q5sNmo28TlSelfVt {
    void *s0[24];
    void (*apply_a)(Q5sNmo28TlSelf *s, u32 idx, Q5sNmo28TlItem *it);
    void (*apply_b)(Q5sNmo28TlSelf *s, u32 idx, Q5sNmo28TlItem *it);
} Q5sNmo28TlSelfVt;
struct Q5sNmo28TlSelf {
    Q5sNmo28TlSelfVt *vt;
    unsigned char pad[0x28];
    Q5sNmo28TlGroup *groups;
    unsigned char pad2[0x30];
    u8 active;
    unsigned char pad3[3];
    u32 cur;
};
extern const char lbl_880E84D8[];
extern void *ts4_assign_text_from_c_string(char **out, const char *s);
extern void ts4_call_seq_u32_off0_8819AD80(char **s);
extern int fn_885630C0(const void *a, const void *b, int n);

static __inline int q5s_nmo28_tl_len(const char *s)
{
    return ((const int *)s)[-3];
}

static __inline u8 q5s_nmo28_tl_eq(char *const *a, char *const *b)
{
    if (q5s_nmo28_tl_len(*a) != q5s_nmo28_tl_len(*b))
        return 0;
    return fn_885630C0(*a, *b, q5s_nmo28_tl_len(*a)) == 0;
}

static __forceinline int q5s_nmo28_tl_find(Q5sNmo28TlGroup *g, char *const *key)
{
    int n = g->count;
    int k;
    for (k = 0; k < n; k++) {
        if (q5s_nmo28_tl_eq(&g->names[k].name, key))
            return k;
    }
    return 0;
}

int fn_881D82B0(Q5sNmo28TlSelf *self, u32 idx, Q5sNmo28TlItem *item)
{
    if (idx == self->cur && self->active) {
        char *name;
        Q5sNmo28TlGroup *g;
        ts4_assign_text_from_c_string(&name, lbl_880E84D8);
        g = &self->groups[item->group];
        item->sel = (short)q5s_nmo28_tl_find(g, &name);
        ts4_call_seq_u32_off0_8819AD80(&name);
    }
    self->vt->apply_a(self, idx, item);
    self->vt->apply_b(self, idx, item);
    return 1;
}
