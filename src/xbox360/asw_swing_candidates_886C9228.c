/*
 * ASW: swing clip candidate collection, Swing_DLL.xex 0x886C9228 (LTCG route, /Oc).
 * Check: python3 tools/fn_check_ltcg.py src/xbox360/asw_swing_candidates_886C9228.c \
 *   ts4_swing_collect_candidates_886C9228=0x886C9228 --flags /Oc --auto-context
 *
 * 0x886C9228: for every clip entry of the selection database (0x18-byte entries, each with a 0x20-byte
 * box of two vectors lo/hi whose w lane is time), skip the entry unless its box starts (lo.w) no later than
 * the horizon now + `horizon` (callers pass 40 frames). The box is widened by the selector's margin vector
 * (+0x10), its end time clamped to the horizon, and queried against the spatial grid
 * (ts4_grid_query_overlaps_886C4190, at most 256 hits). Every hit whose transition rule passes
 * fn_886C5A08 (the transition legality test) is appended to `out` as an (entry index, rule index) pair.
 * The compare is the xnamath "all greater-or-equal" idiom: vcmpgefp. + mfocrf, tested as a bool.
 */
#include "vx1_vector.h"
#include "w6a_types.h"
typedef struct Box { __vector4 lo, hi; } Box;
typedef struct Grid { unsigned char pad00[0x14]; unsigned char *rules; } Grid;
typedef struct Clock { unsigned char pad00[0x3fc]; int now; } Clock;
typedef struct Sys { unsigned char pad00[0x14]; Clock *clock; } Sys;
typedef struct Entry { unsigned char pad[0x18]; } Entry;
typedef struct Db { unsigned char pad00[8]; Entry *first; Entry *last; unsigned char pad10[0x10]; Box *boxes; } Db;
typedef struct Sel { Sys *sys; Grid *grid; Db *db; unsigned char pad0c[4]; __vector4 margin; } Sel;
typedef struct Pair { short entry; unsigned short rule; } Pair;
typedef struct Ids { unsigned short *first, *last; } Ids;
extern unsigned int ts4_grid_query_overlaps_886C4190(Grid *g, Ids *ids, Box *q, unsigned short *out);
extern unsigned char fn_886C5A08(Sel *s, Entry *e, void *rule);
extern Pair *ts4_vector_emplace_back_88263730(void *v);
static __inline unsigned char all_ge(__vector4 a, __vector4 b)
{
    unsigned int cr;
    __vcmpgefpR(a, b, &cr);
    return (cr >> 7) & 1;
}

void ts4_swing_collect_candidates_886C9228(Sel *s, Ids *ids, void *out, float horizon)
{
    Grid *grid = s->grid;
    Db *db = s->db;
    __vector4 margin = s->margin;
    float tf = (float)s->sys->clock->now + horizon;
    __vector4 t = __vspltw(__lvlx(&tf, 0), 0);
    Entry *end = db->last;
    Entry *e = db->first;
    Box *b = db->boxes;
    int i = 0;
    for (; e != end; e++, b++, i++) {
        Box q;
        q.lo = b->lo;
        q.hi = b->hi;
        if (all_ge(t, __vspltw(q.lo, 3))) {
            unsigned short hits[256];
            unsigned int n;
            unsigned short *p, *pe;
            q.lo = __vsubfp(q.lo, margin);
            q.hi = __vaddfp(q.hi, margin);
            q.hi = __vrlimi(q.hi, __vminfp(t, __vspltw(q.hi, 3)), 1, 0);
            n = ts4_grid_query_overlaps_886C4190(s->grid, ids, &q, hits);
            pe = hits + n;
            for (p = hits; p != pe; p++) {
                unsigned short r = *p;
                if (fn_886C5A08(s, e, grid->rules + r * 12)) {
                    Pair *o = ts4_vector_emplace_back_88263730(out);
                    o->entry = i;
                    o->rule = r;
                }
            }
        }
    }
}
