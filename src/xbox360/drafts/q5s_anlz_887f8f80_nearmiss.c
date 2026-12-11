/* nearmiss: 27 off (one systematic swap: target keeps the toggle/temps in r11 and the copied self in r10, ours the
   reverse; also `add r8,r8,r7` vs `add r4,r8,r7`). Every instruction otherwise lines up, incl. order and opcodes.
   Blocker: whole-function register colouring that no source form tried moves: C and C++ member forms, toggle local
   vs re-reads, inline toggle/rel helpers, alias local of self, early returns, LTCG with pool primer, /O1 /O2 /Os,
   perm_auto 765 candidates. Odds improve once the other slots of vtable lbl_880E3DE0 (same class) are matched and
   show how the class reads its toggle and self-relative record (the matched sister 0x887F8E00 uses the same
   Rel/X20 layout but a different shape).
   0x887F8F80: slot 3 of vtable lbl_880E3DE0. Updates the active byte (+0x30) from the toggle block at +0x14
   (on sets, off clears); while active, reads period = table[rec->slot] (self-relative u32 table at
   graph(+0x20)->inner(+0x1c)->tables(+0x20)+0x24; rec is self-relative at *(+0x28)); if period != 0, the sink at
   +0x24 is set and the graph clock's ticks (+0x28 -> +4) are a multiple of period, calls sink vslot 13 with
   (+0x8, +0x2c). Returns 0. */
typedef struct Sink Sink;
typedef struct SinkVt { void *s[13]; void (*emit)(Sink *, int, int); } SinkVt;
struct Sink { SinkVt *vt; };
typedef struct Rel { int rel; } Rel;
typedef struct Toggle { int pad0; int on; int off; } Toggle;
typedef struct Clock { char pad[4]; unsigned ticks; } Clock;
typedef struct THdr { char p[0x24]; Rel r; } THdr;
typedef struct Inner { char pad[0x20]; THdr *t; } Inner;
typedef struct Graph { char pad[0x1c]; Inner *inner; char pad20[8]; Clock *clock; } Graph;
typedef struct Rec { unsigned short pad; unsigned short slot; } Rec;
typedef struct Self {
    void *vt; int f4; int arg8; char pad0c[8]; Toggle *toggle; char pad18[8];
    Graph *graph; Sink *sink; Rel *rec; int arg2c; unsigned char active;
} Self;
int fn_887F8F80(Self *self)
{
    Toggle *f = self->toggle;
    if (f->on) self->active = 1;
    if (f->off) self->active = 0;
    if (self->active) {
        Rel *hr = self->rec;
        Rec *b = (Rec *)((char *)hr + hr->rel);
        Rel *tr = &self->graph->inner->t->r;
        int period = ((int *)((char *)tr + tr->rel))[b->slot];
        if (period != 0 && self->sink && self->graph->clock->ticks % (unsigned)period == 0)
            self->sink->vt->emit(self->sink, self->arg8, self->arg2c);
    }
    return 0;
}
