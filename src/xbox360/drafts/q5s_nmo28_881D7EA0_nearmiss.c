/* q5s_nmo28 near miss: 0x881D7EA0 (size 0x190), scrollbar position update.
   Check: TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py
          src/xbox360/drafts/q5s_nmo28_881D7EA0_nearmiss.c fn_881D7EA0=0x881D7EA0 --flags /Oc
   State: size 0x18c vs 0x190; everything lines up except the span
   n = last - first + 1 at the join of the two branches. The target emits
   subfic r8,first,1 ; add n,last,r8 ; cmplwi n,0 ; ours emits
   subf ; addic. (record form) ; so every later branch offset shifts by 4.
   Tried without success (nmo28): last - first + 1, last + (1 - first),
   1 - first + last, last + 1 - first, (last + 1) - first, last - (first - 1),
   n = last - first; n++; computing n in each branch (path 1 folds to 2);
   `n > 0` test; first as int; last as int (group_of returning int).
   Block order (success first, then the off block) is fixed by `if (n != 0)
   { ...; return; }` followed by the off label. */
typedef unsigned int u32;
typedef struct Q5sNmo28SbBar Q5sNmo28SbBar;
typedef struct Q5sNmo28SbBarVt { void *s0[18]; void (*set_enabled)(Q5sNmo28SbBar *b, int on); } Q5sNmo28SbBarVt;
struct Q5sNmo28SbBar { Q5sNmo28SbBarVt *vt; };
typedef struct Q5sNmo28SbList Q5sNmo28SbList;
typedef struct Q5sNmo28SbListVt {
    void *s0[7];
    u32 (*count)(Q5sNmo28SbList *l);
    void *s1[4];
    u32 (*group_of)(Q5sNmo28SbList *l, u32 i);
} Q5sNmo28SbListVt;
struct Q5sNmo28SbList { Q5sNmo28SbListVt *vt; };
typedef struct Q5sNmo28SbSelf Q5sNmo28SbSelf;
typedef struct Q5sNmo28SbSelfVt { void *s0[28]; u32 (*first_visible)(Q5sNmo28SbSelf *s); } Q5sNmo28SbSelfVt;
struct Q5sNmo28SbSelf {
    Q5sNmo28SbSelfVt *vt;
    unsigned char pad[0x20];
    Q5sNmo28SbList *list;      /* +0x24 */
    unsigned char pad2[0x10];
    Q5sNmo28SbBar *bar;        /* +0x38 */
    unsigned char pad3[0x20];
    u32 top;                   /* +0x5c */
    unsigned char pad4[0xc];
    u32 first;                 /* +0x6c */
    unsigned char pad5[0xc];
    int toggles;               /* +0x7c */
    int by_entry;              /* +0x80 */
};
extern const float g_ts4_event_value;
extern void fn_881FCB00(Q5sNmo28SbBar *bar, float v, int flag);

static __forceinline u32 q5s_nmo28_sb_count(Q5sNmo28SbSelf *self)
{
    Q5sNmo28SbList *l = self->list;
    return (long)l != 0 ? l->vt->count(l) : 0;
}

void fn_881D7EA0(Q5sNmo28SbSelf *self)
{
    Q5sNmo28SbBar *b0 = self->bar;
    u32 pos, first, last, n;
    if ((long)b0 == 0)
        return;
    if (self->by_entry != 0) {
        pos = self->vt->first_visible(self);
        last = q5s_nmo28_sb_count(self);
        first = last - 1;
    } else {
        first = self->first;
        pos = self->top;
        if (q5s_nmo28_sb_count(self) == 0)
            goto off;
        last = self->list->vt->group_of(self->list, q5s_nmo28_sb_count(self) - 1);
    }
    n = last + (1 - first);
    if (n != 0) {
        if (self->toggles != 0)
            self->bar->vt->set_enabled(self->bar, 1);
        fn_881FCB00(self->bar, (float)pos / (float)n, 0);
        return;
    }
off:
    if (self->toggles != 0)
        self->bar->vt->set_enabled(self->bar, 0);
    fn_881FCB00(self->bar, g_ts4_event_value, 0);
}
