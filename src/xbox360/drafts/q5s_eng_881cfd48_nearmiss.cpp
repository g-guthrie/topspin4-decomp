/* nearmiss: 17 off (plain route, no flags); all REG: the two owner-table lookups on the found path reuse registers in place
 * (target takes fresh r10,r9,r8,r7) and the inlined _InterlockedIncrement numbers addr/msr/tmp r11,r9,r10 (target r9,r10,r11).
 * Shape, branches, relocations and the clrrwi copies are exact. Tried: 8 spellings of the Ref temporary, 7 of the owner
 * accessor/bitfield type, /Oc /Ox /GS- /fp:fast, LTCG (wrong prologue). Blocker: register rotation rule R3 (docs/agents/regalloc.md).
 * 0x881CFD48: cached resource of a node: find the attribute keyed lbl_88C695AC on the node (or its parent), resolve it through
 * the owner resource, fall back to the owner resource itself. */
extern "C" {
long _InterlockedIncrement(volatile long *value);
}
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedIncrement)
#endif
struct Res { void *vt; volatile long refs; };
struct Owner { char pad[0x58]; Res *res; };
struct Tbl { char pad[0x13e4]; Owner **items; };
struct Glob { void *f0; Tbl *tbl; };
struct Attr { char pad[0x10]; Attr *next; void *value; };
struct Node {
    char pad0[0x10];
    int parent;
    char pad14[0xc];
    unsigned short flags_hi : 5;
    unsigned short owner_idx : 10;
    unsigned short flag_lo : 1;
    char pad22[6];
    int attrs;
    int cached;
};
extern "C" {
extern Glob *lbl_88D41FC4;
extern char lbl_88C695AC;
unsigned char ts4_loop_get_u32_off0_881CB498(Attr *a, void *key);
Res *ts4_loop_call_seq_u32_off28_881D0878(Res *r, void *v);
void ts4_if_atomic_interlocked_dec_881876D0(Res *r);
}
struct Ref {
    Res *p;
    Ref(Res *r) { if (r) { _InterlockedIncrement(&r->refs); p = r; } else p = 0; }
    ~Ref() { if (p) ts4_if_atomic_interlocked_dec_881876D0(p); }
};
static inline Owner *owner(Node *n) {
    unsigned i = n->owner_idx;
    if (i != 0x3ff) return lbl_88D41FC4->tbl->items[i];
    return 0;
}
static inline Attr *find(Node *n, void *key) {
    Attr *p;
    int ai = n->attrs;
    if (!ai) {
        if (!n->parent) return 0;
        ai = ((Node *)n->parent)->attrs;
    }
    for (p = (Attr *)ai; p; p = p->next)
        if (ts4_loop_get_u32_off0_881CB498(p, key)) return p;
    return 0;
}
extern "C" Res *ts4_node_resolve_cached_resource_881CFD48(Node *self)
{
    Attr *a;
    int c = self->cached;
    if (c) return (Res *)c;
    a = find(self, &lbl_88C695AC);
    if (!a) {
        self->cached = (int)owner(self)->res;
    } else {
        void *v = a->value;
        self->cached = (int)Ref(ts4_loop_call_seq_u32_off28_881D0878(owner(self)->res, v)).p;
        if (!self->cached) self->cached = (int)owner(self)->res;
    }
    return (Res *)self->cached;
}
