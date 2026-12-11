/* Group navigation of the segment timeline object (see
   q5s_nmo28_nm_comp_timeline.c). Kept in a separate source: in the same TU the
   compiler inlines ts4_comp_segment_at_time_881D81C8 into these.
   Verified byte-exact (nmo28) with:
     TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py
       src/xbox360/q5s_nmo28_nm_comp_group_nav.c <fn>=<addr> --flags /Oc */
typedef unsigned int q5s_nmo28_gn_u32;

typedef struct Q5sNmo28GnRange { q5s_nmo28_gn_u32 lo; q5s_nmo28_gn_u32 hi; } Q5sNmo28GnRange;
typedef struct Q5sNmo28GnDur { float v; q5s_nmo28_gn_u32 pad[3]; } Q5sNmo28GnDur;
typedef struct Q5sNmo28GnItem {
    unsigned char pad[0x18];
    q5s_nmo28_gn_u32 hidden : 1;
    q5s_nmo28_gn_u32 enabled : 1;
    q5s_nmo28_gn_u32 rest : 30;
} Q5sNmo28GnItem;

typedef struct Q5sNmo28GnList Q5sNmo28GnList;
typedef struct Q5sNmo28GnListVt {
    void *s0[6];
    void *(*at)(Q5sNmo28GnList *l, q5s_nmo28_gn_u32 i);                  /* +0x18 */
    q5s_nmo28_gn_u32 (*count)(Q5sNmo28GnList *l);                       /* +0x1c */
    void *s1[3];
    q5s_nmo28_gn_u32 (*group_count)(Q5sNmo28GnList *l);                 /* +0x2c */
    q5s_nmo28_gn_u32 (*group_of)(Q5sNmo28GnList *l, q5s_nmo28_gn_u32 i); /* +0x30 */
    Q5sNmo28GnRange *(*range)(Q5sNmo28GnList *l, q5s_nmo28_gn_u32 g);   /* +0x34 */
} Q5sNmo28GnListVt;
struct Q5sNmo28GnList { Q5sNmo28GnListVt *vt; };

typedef struct Q5sNmo28GnSelf Q5sNmo28GnSelf;
typedef struct Q5sNmo28GnSelfVt {
    void *s0[29];
    void (*select)(Q5sNmo28GnSelf *s, q5s_nmo28_gn_u32 idx);            /* +0x74 */
    void *s1[4];
    void (*changed)(Q5sNmo28GnSelf *s);                                 /* +0x88 */
} Q5sNmo28GnSelfVt;
struct Q5sNmo28GnSelf {
    Q5sNmo28GnSelfVt *vt;
    unsigned char pad[0x20];
    Q5sNmo28GnList *list;                                               /* +0x24 */
    unsigned char pad2[0x15];
    unsigned char wrap;                                                 /* +0x3d */
    unsigned char pad3[0x26];
    q5s_nmo28_gn_u32 cur;                                               /* +0x64 */
    float pos;                                                          /* +0x68 */
};

extern int ts4_comp_segment_at_time_881D81C8(Q5sNmo28GnSelf *self, float t, q5s_nmo28_gn_u32 group);

/* Select the first enabled entry at time pos in an earlier group (wrapping to
   the last group when self->wrap is set); pos is preserved. The u32 index with
   a (u32)-1 sentinel gives the hoisted li rX,-1 / mr pair. */
void ts4_comp_select_prev_group_881D8848(Q5sNmo28GnSelf *self)
{
    q5s_nmo28_gn_u32 g0, g, found;
    float keep;
    if (self->list->vt->count(self->list) == 0)
        return;
    g0 = self->list->vt->group_of(self->list, self->cur);
    g = g0;
    do {
        if (g == 0) {
            if (!self->wrap)
                return;
            g = self->list->vt->group_count(self->list);
        }
        g--;
        found = (q5s_nmo28_gn_u32)ts4_comp_segment_at_time_881D81C8(self, self->pos, g);
        if (found != (q5s_nmo28_gn_u32)-1) {
            unsigned char en = (unsigned char)((Q5sNmo28GnItem *)self->list->vt->at(self->list, found))->enabled;
            if (!en)
                found = (q5s_nmo28_gn_u32)-1;
        }
    } while (g0 != g && found == (q5s_nmo28_gn_u32)-1);
    if (found == (q5s_nmo28_gn_u32)-1)
        return;
    keep = self->pos;
    self->vt->select(self, found);
    self->pos = keep;
}

/* Same as above, moving to later groups. */
void ts4_comp_select_next_group_881D8960(Q5sNmo28GnSelf *self)
{
    q5s_nmo28_gn_u32 g0, g, found;
    float keep;
    if (self->list->vt->count(self->list) == 0)
        return;
    g0 = self->list->vt->group_of(self->list, self->cur);
    g = g0;
    do {
        if (g == self->list->vt->group_count(self->list) - 1) {
            if (!self->wrap)
                return;
            g = (q5s_nmo28_gn_u32)-1;
        }
        g++;
        found = (q5s_nmo28_gn_u32)ts4_comp_segment_at_time_881D81C8(self, self->pos, g);
        if (found != (q5s_nmo28_gn_u32)-1) {
            unsigned char en = (unsigned char)((Q5sNmo28GnItem *)self->list->vt->at(self->list, found))->enabled;
            if (!en)
                found = (q5s_nmo28_gn_u32)-1;
        }
    } while (g0 != g && found == (q5s_nmo28_gn_u32)-1);
    if (found == (q5s_nmo28_gn_u32)-1)
        return;
    keep = self->pos;
    self->vt->select(self, found);
    self->pos = keep;
}
