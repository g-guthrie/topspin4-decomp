/* q5s nmo32 0x887E62A8: select the current element of a cursor over 0x24-byte entries and test it.
 * idx -1 advances the cursor (+0xc) when it is already started (+0x10) and not at the last entry, or
 * just marks it started; any other idx sets the cursor and marks it started. The current entry (when
 * the list is non-empty and the cursor is in range) goes to ts4_slots_all_ok_887DF390, whose result is
 * returned (0 otherwise); the cursor is written to *out. cx40_c.c calls it as fn_887E62A8, so the name stays.
 * LTCG route, /Oc, no context. Codegen: the increment goes through an identity accessor
 * (`get(l)->cur++`), which gives the late-CSE `clrrwi` copy of cur (CL1 rule 1); the in-range helper reads
 * l->cur itself so the load follows the `divw.`. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#define Q_INLINE __forceinline
#else
#define Q_INLINE static inline
#endif
typedef struct NmoCy_Elem { u32 w[9]; } NmoCy_Elem;
typedef struct NmoCy_List { NmoCy_Elem *begin; NmoCy_Elem *end; u32 cap; u32 cur; u8 started; } NmoCy_List;
extern u8 ts4_slots_all_ok_887DF390(NmoCy_Elem *e);
Q_INLINE u32 nmocy_size(NmoCy_List *l)
{
    return l->end - l->begin;
}
Q_INLINE NmoCy_Elem *nmocy_cur(NmoCy_List *l)
{
    u32 n = nmocy_size(l);
    if (n != 0 && l->cur < n)
        return &l->begin[l->cur];
    return 0;
}
Q_INLINE NmoCy_List *nmocy_get(NmoCy_List *l) { return l; }
u8 fn_887E62A8(NmoCy_List *l, u32 *out, int idx)
{
    u8 r = 0;
    NmoCy_Elem *e;
    if (idx == -1) {
        if (l->started) {
            if (l->cur + 1 < nmocy_size(l))
                nmocy_get(l)->cur++;
        } else
            l->started = 1;
    } else {
        l->cur = idx;
        l->started = 1;
    }
    e = nmocy_cur(l);
    if (e)
        r = ts4_slots_all_ok_887DF390(e);
    *out = l->cur;
    return r;
}
