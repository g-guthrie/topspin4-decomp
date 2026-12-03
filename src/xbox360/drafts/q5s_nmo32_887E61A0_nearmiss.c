/* nmo32 near-miss: Swing_DLL.xex 0x887E61A0 (size 0x74). Candidate 0x7c.
 * Shape: (vec-of-0x24-slots *v, u32 i, u32vec h by value): if (i < size && !v->first[i].used)
 *   fn_887E5898(&v->first[i], copy(h) via fn_88166BC0 u32 vec copy-ctor); then h dtor (free h.first).
 * Only difference: target keeps v->first (r31) and i*0x24 (r30) live across the copy-ctor call and
 * adds after it (no reload of v->first); every source form either reloads v->first after the call
 * (this one, also C++ by-value / operator[] forms) or, with first cached in a local, hoists
 * first+off before the call and uses only 2 nonvolatile regs (size 0x90, inline std/ld prologue).
 * Tried: __restrict/const v, struct copy of *v, byte-offset local, split ifs, context
 * me_ts4_u32_vec_copy_construct_88166BC0.c (no change). Likely LTCG mod/ref info on the callee.
 * Check: fn_check_ltcg.py <this> fn_887E61A0=0x887E61A0 --flags /Oc
 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct NmoSs_Ptr { void *p; } NmoSs_Ptr;
typedef struct NmoSs_Slot { u8 used; u8 pad[0x23]; } NmoSs_Slot;
typedef struct NmoSs_Vec { NmoSs_Slot *first; NmoSs_Slot *last; } NmoSs_Vec;
extern NmoSs_Ptr *fn_88166BC0(NmoSs_Ptr *dst, NmoSs_Ptr *src);
extern void fn_887E5898(NmoSs_Slot *slot, NmoSs_Ptr *val);
extern void ts4_destroy_owned_object(void *p);
void fn_887E61A0(NmoSs_Vec *v, u32 i, NmoSs_Ptr *h)
{
    if (i < (u32)(v->last - v->first) && !v->first[i].used) {
        NmoSs_Ptr t;
        fn_887E5898(&v->first[i], fn_88166BC0(&t, h));
    }
    if (h->p)
        ts4_destroy_owned_object(h->p);
}
