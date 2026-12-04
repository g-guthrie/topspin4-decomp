/* nmo8 2026-12-02: MATCHED as src/xbox360/q5s_nmo8_nm_rend_key_objects_call.c (LTCG /Oc, `volatile` local vector, lever AH). */
/* nearmiss: size 0xF4 vs 0xF0 (LTCG, /Oc, no context). Only the iterator set-up after the collect call differs:
 * target loads begin into r30 and end into r29 directly, copies begin into the walking iterator r31
 * (mr r31,r30) and compares r30 with r29; this candidate loads end through r11, makes the walking iterator the
 * loaded value and adds a separate copy of begin for the heap free (one extra mr). Tried: order of the two
 * loads, for/while/do-while and guard forms, a forceinline each(first,last), void* begin, const locals, the
 * free reading v.begin again (reloads: 0x108), a struct copy of the vector, --auto-context, perm_auto 100 s.
 * What it does: when the object has a +0x34 block with a non-null +0xC, byte +0x61 is clear and the key module
 * (lbl_88D45A70) has a non-null +0x40, collect the module's objects for key 0xD99D0011 into a local vector,
 * call virtual slot 27 (+0x6C) on each, then release the vector storage with the inline heap free. */
#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#define TS4_REND_NOALIAS __declspec(noalias)
#else
#define TS4_REND_FI static inline
#define TS4_REND_NOALIAS
#endif
typedef unsigned int u32;
typedef struct Obj Obj;
typedef struct ObjVt { void *s[27]; void (*m6c)(Obj *o); } ObjVt;
struct Obj { ObjVt *vt; };
typedef struct Ts4RendVec { Obj **begin; Obj **end; u32 ctx; Obj **cap; } Ts4RendVec;
extern void *lbl_88D45B38;
extern void ts4_if_call_seq_fn_881F04B8_886131F0(void *heap, void *data, u32 size);
extern TS4_REND_NOALIAS void fn_885651F8(void *data);
extern void ts4_if_call_seq_u32_lbl_88D45B38_88255AA0(u32 *p);
typedef struct Mod { char p[0x40]; void *m40; } Mod;
extern Mod *lbl_88D45A70;
extern void ts4_loop_call_seq_ts4_object_finalize_886F5DF0(Mod *m, Ts4RendVec *out, u32 key);
TS4_REND_FI void vec_init(Ts4RendVec *v) { u32 tmp = 0; ts4_if_call_seq_u32_lbl_88D45B38_88255AA0(&tmp); v->begin = 0; v->end = 0; v->ctx = 0; ts4_if_call_seq_u32_lbl_88D45B38_88255AA0(&v->ctx); v->cap = 0; }
TS4_REND_FI void vec_free(Ts4RendVec *v) {
    if (v->begin) { if (lbl_88D45B38) ts4_if_call_seq_fn_881F04B8_886131F0(lbl_88D45B38, v->begin, v->ctx); else fn_885651F8(v->begin); } }
typedef struct Self { char p[0x34]; struct { char p[0xc]; void *mc; } *m34; char p38[0x29]; unsigned char m61; } Self;
void f(Self *s)
{
    if (s->m34 && s->m34->mc && !s->m61 && lbl_88D45A70->m40) {
        Ts4RendVec v; Obj **it, **b, **e;
        vec_init(&v);
        ts4_loop_call_seq_ts4_object_finalize_886F5DF0(lbl_88D45A70, &v, 0xD99D0011);
        b = v.begin; e = v.end;
        for (it = b; it != e; ++it) (*it)->vt->m6c(*it);
        if (b) { if (lbl_88D45B38) ts4_if_call_seq_fn_881F04B8_886131F0(lbl_88D45B38, b, v.ctx); else fn_885651F8(b); }
    }
}
