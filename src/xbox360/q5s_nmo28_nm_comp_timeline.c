/* Segment timeline helpers of a UI/comp object (0x881D80B8..0x881D8760).
   The object keeps a list at +0x24 whose entries are grouped into ranges; each
   entry has a duration returned by fn_881D8ED8. +0x64 holds the current entry
   index and +0x68 its mid time.
   Verified byte-exact (nmo28) with:
     TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py
       src/xbox360/q5s_nmo28_nm_comp_timeline.c <fn>=<addr> --flags /Oc
       --context src/xbox360/pp1_pool_primer.c */
typedef unsigned int q5s_nmo28_tl_u32;

typedef struct Q5sNmo28TlRange { q5s_nmo28_tl_u32 lo; q5s_nmo28_tl_u32 hi; } Q5sNmo28TlRange;
typedef struct Q5sNmo28TlDur { float v; q5s_nmo28_tl_u32 pad[3]; } Q5sNmo28TlDur;
typedef struct Q5sNmo28TlItem {
    unsigned char pad[0x18];
    q5s_nmo28_tl_u32 hidden : 1;
    q5s_nmo28_tl_u32 enabled : 1;
    q5s_nmo28_tl_u32 rest : 30;
} Q5sNmo28TlItem;

typedef struct Q5sNmo28TlList Q5sNmo28TlList;
typedef struct Q5sNmo28TlListVt {
    void *s0[6];
    void *(*at)(Q5sNmo28TlList *l, q5s_nmo28_tl_u32 i);                  /* +0x18 */
    q5s_nmo28_tl_u32 (*count)(Q5sNmo28TlList *l);                       /* +0x1c */
    void *s1[3];
    q5s_nmo28_tl_u32 (*group_count)(Q5sNmo28TlList *l);                 /* +0x2c */
    q5s_nmo28_tl_u32 (*group_of)(Q5sNmo28TlList *l, q5s_nmo28_tl_u32 i); /* +0x30 */
    Q5sNmo28TlRange *(*range)(Q5sNmo28TlList *l, q5s_nmo28_tl_u32 g);   /* +0x34 */
} Q5sNmo28TlListVt;
struct Q5sNmo28TlList { Q5sNmo28TlListVt *vt; };

typedef struct Q5sNmo28TlSelf Q5sNmo28TlSelf;
typedef struct Q5sNmo28TlSelfVt {
    void *s0[29];
    void (*select)(Q5sNmo28TlSelf *s, q5s_nmo28_tl_u32 idx);            /* +0x74 */
    void *s1[4];
    void (*changed)(Q5sNmo28TlSelf *s);                                 /* +0x88 */
} Q5sNmo28TlSelfVt;
struct Q5sNmo28TlSelf {
    Q5sNmo28TlSelfVt *vt;
    unsigned char pad[0x20];
    Q5sNmo28TlList *list;                                               /* +0x24 */
    unsigned char pad2[0x15];
    unsigned char wrap;                                                 /* +0x3d */
    unsigned char pad3[0x26];
    q5s_nmo28_tl_u32 cur;                                               /* +0x64 */
    float pos;                                                          /* +0x68 */
};

extern const float g_ts4_event_value;
extern float lbl_8814B910[]; /* 0.5f; lbl_8814B910 - 0x4d0 (0x8814B440) is 0.0f */
extern Q5sNmo28TlDur fn_881D8ED8(Q5sNmo28TlSelf *self, void *entry);

/* Start time of entry idx within its group plus half its duration. */
float ts4_comp_segment_mid_time_881D80B8(Q5sNmo28TlSelf *self, q5s_nmo28_tl_u32 idx)
{
    Q5sNmo28TlList *l0 = self->list;
    float acc = *(const float *)((const char *)lbl_8814B910 - 0x4d0);
    if ((long)l0 != 0 && idx < l0->vt->count(l0)) {
        Q5sNmo28TlList *l = self->list;
        Q5sNmo28TlListVt *vt = l->vt;
        q5s_nmo28_tl_u32 i;
        /* the accumulate sits in the for-increment: gives fadds f31,f31,f0 */
        for (i = vt->range(l, vt->group_of(l, idx))->lo; i < idx;
             acc += fn_881D8ED8(self, self->list->vt->at(self->list, i)).v, i++)
            ;
        return fn_881D8ED8(self, self->list->vt->at(self->list, idx)).v * lbl_8814B910[0] + acc;
    }
    return acc;
}

/* Index of the entry of group `group` whose time span holds t, or -1.
   (t takes the r4 slot as well as f1, so group arrives in r5.) */
int ts4_comp_segment_at_time_881D81C8(Q5sNmo28TlSelf *self, float t, q5s_nmo28_tl_u32 group)
{
    Q5sNmo28TlRange *r;
    q5s_nmo28_tl_u32 i;
    float acc;
    r = self->list->vt->range(self->list, group);
    acc = g_ts4_event_value;
    i = r->lo;
    /* while loop with i++ last: gives fadds f31,f0,f31 */
    while (i <= r->hi) {
        void *e = self->list->vt->at(self->list, i);
        if (t >= acc && t <= fn_881D8ED8(self, e).v + acc)
            return (int)i;
        acc = fn_881D8ED8(self, e).v + acc;
        i++;
    }
    return -1;
}

/* Select entry idx (clamped to the list); skipped when the entry is disabled. */
void ts4_comp_set_current_segment_881D8760(Q5sNmo28TlSelf *self, q5s_nmo28_tl_u32 idx)
{
    q5s_nmo28_tl_u32 prev = self->cur;
    if (idx >= self->list->vt->count(self->list))
        idx = self->list->vt->count(self->list) - 1;
    if (idx != (q5s_nmo28_tl_u32)-1) {
        /* read into a byte local: gives extrwi. instead of a mask test */
        unsigned char en = (unsigned char)((Q5sNmo28TlItem *)self->list->vt->at(self->list, idx))->enabled;
        if (!en)
            return;
    }
    self->cur = idx;
    if (idx != prev && idx != (q5s_nmo28_tl_u32)-1 && prev != (q5s_nmo28_tl_u32)-1)
        self->vt->changed(self);
    if (self->cur != (q5s_nmo28_tl_u32)-1)
        self->pos = ts4_comp_segment_mid_time_881D80B8(self, self->cur);
    else
        self->pos = -100000.0f;
}

/* Select the previous enabled entry of the current group (wrapping inside the
   group when self->wrap is set). The select call sits in each branch: one
   shared call after the if/else swaps the self and index registers. */
void ts4_comp_select_prev_entry_881D8A78(Q5sNmo28TlSelf *self)
{
    q5s_nmo28_tl_u32 g, lo, i;
    if (self->list->vt->count(self->list) == 0)
        return;
    g = self->list->vt->group_of(self->list, self->cur);
    lo = self->list->vt->range(self->list, g)->lo;
    if (self->wrap) {
        if (self->cur > lo)
            i = self->cur - 1;
        else
            i = self->list->vt->range(self->list, g)->hi;
        while (i != self->cur) {
            unsigned char en = (unsigned char)((Q5sNmo28TlItem *)self->list->vt->at(self->list, i))->enabled;
            if (en)
                break;
            if (i == lo)
                i = self->list->vt->range(self->list, g)->hi;
            else
                i--;
        }
        self->vt->select(self, i);
    } else {
        if (self->cur <= lo)
            return;
        for (i = self->cur - 1; i >= lo; i--) {
            unsigned char en = (unsigned char)((Q5sNmo28TlItem *)self->list->vt->at(self->list, i))->enabled;
            if (en)
                break;
        }
        self->vt->select(self, i);
    }
}

/* Select the next enabled entry of the current group. */
void ts4_comp_select_next_entry_881D8BF8(Q5sNmo28TlSelf *self)
{
    q5s_nmo28_tl_u32 g, hi, i;
    if (self->list->vt->count(self->list) == 0)
        return;
    g = self->list->vt->group_of(self->list, self->cur);
    hi = self->list->vt->range(self->list, g)->hi;
    if (self->wrap) {
        if (self->cur < hi)
            i = self->cur + 1;
        else
            i = self->list->vt->range(self->list, g)->lo;
        while (i != self->cur) {
            unsigned char en = (unsigned char)((Q5sNmo28TlItem *)self->list->vt->at(self->list, i))->enabled;
            if (en)
                break;
            if (i == hi)
                i = self->list->vt->range(self->list, g)->lo;
            else
                i++;
        }
        self->vt->select(self, i);
    } else {
        if (self->cur >= hi)
            return;
        for (i = self->cur + 1; i <= hi; i++) {
            unsigned char en = (unsigned char)((Q5sNmo28TlItem *)self->list->vt->at(self->list, i))->enabled;
            if (en)
                break;
        }
        self->vt->select(self, i);
    }
}
