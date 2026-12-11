/* Swing_DLL.xex 0x8871B870 (0xF0). Runs when:
 *   - the object has a +0x34 block with a non-null +0xC,
 *   - byte +0x61 is clear,
 *   - the key module (lbl_88D45A70) has a non-null +0x40.
 * It collects the module's objects for key 0xD99D0011 into a local vector, calls virtual slot 27 (+0x6C) on each,
 * then releases the vector storage with the inline heap free (heap lbl_88D45B38 or fn_885651F8).
 * Match (nmo8 2026-12-02, LTCG /Oc, no context): the local vector is volatile (lever AH). A plain local makes
 * MSVC load end through r11 and walk the loaded begin with an extra copy (size 0xF4, 32 off); the volatile slot
 * loads begin into r30 and end into r29 directly and walks a copy in r31, as in the target.
 * Former draft: src/xbox360/drafts/q5s_rend_8871b870_nearmiss.c. */
#ifdef _MSC_VER
#define Q5S_NMO8_RK_FI static __forceinline
#define Q5S_NMO8_RK_NOALIAS __declspec(noalias)
#else
#define Q5S_NMO8_RK_FI static inline
#define Q5S_NMO8_RK_NOALIAS
#endif
typedef unsigned int u32;
typedef struct Q5sNmo8RkObj Q5sNmo8RkObj;
typedef struct Q5sNmo8RkObjVt { void *s[27]; void (*m6c)(Q5sNmo8RkObj *o); } Q5sNmo8RkObjVt;
struct Q5sNmo8RkObj { Q5sNmo8RkObjVt *vt; };
typedef struct Q5sNmo8RkVec { Q5sNmo8RkObj **begin; Q5sNmo8RkObj **end; u32 ctx; Q5sNmo8RkObj **cap; } Q5sNmo8RkVec;
typedef struct Q5sNmo8RkMod { char p[0x40]; void *m40; } Q5sNmo8RkMod;
typedef struct Q5sNmo8RkBlock { char p[0xc]; void *mc; } Q5sNmo8RkBlock;
typedef struct Q5sNmo8RkSelf { char p[0x34]; Q5sNmo8RkBlock *m34; char p38[0x29]; unsigned char m61; } Q5sNmo8RkSelf;

extern void *lbl_88D45B38;
extern Q5sNmo8RkMod *lbl_88D45A70;
extern void ts4_if_call_seq_fn_881F04B8_886131F0(void *heap, void *data, u32 size);
extern Q5S_NMO8_RK_NOALIAS void fn_885651F8(void *data);
extern void ts4_if_call_seq_u32_lbl_88D45B38_88255AA0(u32 *p);
extern void ts4_loop_call_seq_ts4_object_finalize_886F5DF0(Q5sNmo8RkMod *m, Q5sNmo8RkVec *out, u32 key);

Q5S_NMO8_RK_FI void q5s_rk_vec_init(Q5sNmo8RkVec *v)
{
    u32 tmp = 0;
    ts4_if_call_seq_u32_lbl_88D45B38_88255AA0(&tmp);
    v->begin = 0;
    v->end = 0;
    v->ctx = 0;
    ts4_if_call_seq_u32_lbl_88D45B38_88255AA0(&v->ctx);
    v->cap = 0;
}

void ts4_rend_call_key_objects_D99D0011_8871B870(Q5sNmo8RkSelf *s)
{
    if (s->m34 && s->m34->mc && !s->m61 && lbl_88D45A70->m40) {
        volatile Q5sNmo8RkVec v;
        Q5sNmo8RkObj **it, **b, **e;
        q5s_rk_vec_init((Q5sNmo8RkVec *)&v);
        ts4_loop_call_seq_ts4_object_finalize_886F5DF0(lbl_88D45A70, (Q5sNmo8RkVec *)&v, 0xD99D0011u);
        b = v.begin;
        e = v.end;
        for (it = b; it != e; ++it)
            (*it)->vt->m6c(*it);
        if (b) {
            if (lbl_88D45B38)
                ts4_if_call_seq_fn_881F04B8_886131F0(lbl_88D45B38, b, v.ctx);
            else
                fn_885651F8(b);
        }
    }
}
