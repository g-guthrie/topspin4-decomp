/* nmo32 near-miss: Swing_DLL.xex 0x887E2770 (size 0xa0), 1 instruction off at +0x48:
 * target `add r11,r11,r10` (base + reloaded off) vs candidate `add r11,r10,r11`.
 * Shape: entry rel ptr at +0 (direct -> fn_887E15D0), else rel ptr at +4 to an object; object type
 * 0x85F86CBD is resolved through its own rel ptr with fn_887E15D0. The same helper is inlined twice in
 * fn_887E15D0 (0x887E16C0 base+off, 0x887E1700 off+base).
 * Key levers found: __forceinline resolve helper suppresses the tail calls (target uses bl + frame);
 * `int off = e->direct.off` local for the first rel ptr; `if (off != -1) {...} return 0;` order.
 * Tried for the add order: source operand order, (u32) arithmetic, &p[off], p += off, local base
 * (in callee and caller), BG pointer-to-pointer, (char*)e+4 / &direct+1 base, nested ptr() helper,
 * C++ member Rel::resolve, unsigned/long off.
 * Check: fn_check_ltcg.py <this> fn_887E2770=0x887E2770 --flags /Oc
 */
typedef unsigned int u32;
#ifdef _MSC_VER
#define Q_INLINE __forceinline
#else
#define Q_INLINE static inline
#endif
typedef struct NmoRt_Rel { volatile int off; } NmoRt_Rel;
typedef struct NmoRt_Obj { NmoRt_Rel next; u32 type; } NmoRt_Obj;
typedef struct NmoRt_Ent { NmoRt_Rel direct; NmoRt_Rel obj; char pad[0xc]; } NmoRt_Ent;
extern NmoRt_Obj *fn_887E15D0(void *p);
Q_INLINE NmoRt_Obj *nmort_resolve(NmoRt_Rel *r)
{
    NmoRt_Obj *o;
    if (r->off != -1) {
        o = (NmoRt_Obj *)((char *)r + r->off);
        if (o->type == 0x85F86CBD)
            return fn_887E15D0((char *)o + o->next.off);
        return o;
    }
    return 0;
}
NmoRt_Obj *fn_887E2770(NmoRt_Ent *e)
{
    int off = e->direct.off;
    if (off != -1)
        return fn_887E15D0((char *)e + off);
    return nmort_resolve(&e->obj);
}
