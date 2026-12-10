/* nearmiss: 4 off (plain /Oc; perm not run); blocker: the two `clrrwi r4,rX,0` copies of the tested field.
 * Only a 64-bit local reproduces them (`unsigned __int64 n = field; if (n) f((void *)(u32)n)`), but then the
 * null tests are `cmpldi` (target `cmplwi`) and the second value sits in r11 (target r10). Every 32-bit test of
 * the 64-bit local ((u32)n, (int)n, (void *)n, inline nz(u32)) folds the copy away again (size 0x70, 27 off by
 * shift); `(n & 0xFFFFFFFF) != 0` stays cmpldi. No copy either from: identity/field accessors called twice,
 * one-word struct by value, inline wrappers with or without their own null test, pointer-to-field helpers,
 * type-punned test, C++ (same code as C in every form). An inline helper taking unsigned __int64 gives
 * `rldicl r4,r11,0,32` for the second call only.
 * Swing_DLL.xex 0x88628098 (eng): copy-assign of a module descriptor: register the source's name (+0) when set,
 * copy the flag byte (+8), resolve the source's owner id (+0xC) through the id registry lbl_88D45B38 when set,
 * default the owner from 0x8860D250 when still null, then finish with 0x88625E48. */
typedef unsigned int u32;
typedef struct Ref { void *p; } Ref;
typedef struct Mod { Ref name; u32 pad4; unsigned char flag; char pad9[3]; Ref owner; } Mod;
extern void *lbl_88D45B38;
void ts4_module_register_88617788(Mod *self, void *name);
void *ts4_id_registry_find_88618998(void *reg, void *id);
void *ts4_if_call_seq_fn_88883CD0_8860D250(void *reg);
void ts4_if_call_seq_fn_881B9148_88625E48(Mod *self);
static __inline void reg_name(Mod *d, Ref r) { ts4_module_register_88617788(d, r.p); }
static __inline void *find_owner(void *reg, Ref r) { return ts4_id_registry_find_88618998(reg, r.p); }
static __inline void *rget(const Ref *r) { return r->p; }
static __inline int rset(const Ref *r) { return r->p != 0; }
static __inline void *vget(Ref r) { return r.p; }
static __inline void assign_name(Mod *d, void *n) { if (n) ts4_module_register_88617788(d, n); }
static __inline void assign_owner(Mod *d, void *o) { if (o) d->owner.p = ts4_id_registry_find_88618998(lbl_88D45B38, o); }
static __inline void assign_name2(Mod *d, const Ref *n) { if (n->p) ts4_module_register_88617788(d, n->p); }
static __inline void assign_owner2(Mod *d, const Ref *o) { if (o->p) d->owner.p = ts4_id_registry_find_88618998(lbl_88D45B38, o->p); }
static __inline void assign_owner3(Mod *d, Ref o) { d->owner.p = ts4_id_registry_find_88618998(lbl_88D45B38, o.p); }
static __inline void reg64(Mod *d, unsigned __int64 n) { ts4_module_register_88617788(d, (void *)(u32)n); }
static __inline void *find64(void *reg, unsigned __int64 o) { return ts4_id_registry_find_88618998(reg, (void *)(u32)o); }
void fn_88628098(Mod *d, Mod *s)
{
    { unsigned __int64 n = (u32)s->name.p; if (n) ts4_module_register_88617788(d, (void *)(u32)n); }
    d->flag = s->flag;
    { unsigned __int64 o = (u32)s->owner.p; if (o) d->owner.p = ts4_id_registry_find_88618998(lbl_88D45B38, (void *)(u32)o); }
    if (d->owner.p == 0) d->owner.p = ts4_if_call_seq_fn_88883CD0_8860D250(lbl_88D45B38);
    ts4_if_call_seq_fn_881B9148_88625E48(d);
}
