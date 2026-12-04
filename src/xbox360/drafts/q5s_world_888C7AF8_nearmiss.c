/* nearmiss: 39 off; blocker: target walks the record loop with its base at rec+0x19 (b19 loaded early, tested with clrlwi) and orders the lis pair r30=45A08, r31=459CC; ours bases at +0x18. Needs the real record type of the cfg->recs self-relative array (Rec is a guess) — probably an element accessor returning &b19. perm_auto -j1 240 s found nothing; local orders inert; arg-select variant 45 off. */
/* 0x888C7AF8: emit each enabled record value to the sink, choosing the table slot by whether any record has b19 set. */
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Rec { char pad00[0x10]; u32 w10; char pad14[4]; u8 b18; u8 b19; u8 b1a; char pad1b[0x95]; } Rec;
typedef struct RelArr { int off; u32 count; } RelArr;
typedef struct Cfg { char pad[0x38]; RelArr *recs; } Cfg;
typedef struct Glob { char pad[0x234]; Cfg *cfg; } Glob;
typedef struct Sink Sink;
typedef struct SinkVt { void *s[12]; void (*emit)(Sink *, u32, u32); } SinkVt;
struct Sink { SinkVt *vt; };
typedef struct Tbl { u32 w[24]; } Tbl;
extern Glob *lbl_88D45B1C;
extern Sink *lbl_88D45A08;
extern Tbl *lbl_88D459CC;

static Rec *rel_begin(RelArr *a) { Rec *r = 0; if (a->off != -1) r = (Rec *)((char *)a + a->off); return r; }
static Rec *rel_end(RelArr *a) { Rec *r = 0; if (a->off != -1) r = (Rec *)((char *)a + a->off + a->count * sizeof(Rec)); return r; }

void ts4_world_emit_records_888C7AF8(int idx)
{
    RelArr *a = lbl_88D45B1C->cfg->recs;
    Rec *it = rel_begin(a);
    Rec *end = rel_end(a);
    u8 any = 0;
    for (; it != end; it++)
        any |= it->b19;
    for (it = rel_begin(a); it != end; it++) {
        u8 on = it->b18;
        u32 val = it->w10;
        u8 pick = it->b19;
        if (on && it->b1a) {
            if (any) {
                if (pick)
                    lbl_88D45A08->vt->emit(lbl_88D45A08, lbl_88D459CC->w[idx + 7], val);
                else
                    lbl_88D45A08->vt->emit(lbl_88D45A08, lbl_88D459CC->w[23], val);
            } else {
                lbl_88D45A08->vt->emit(lbl_88D45A08, lbl_88D459CC->w[7], val);
            }
        }
    }
}
