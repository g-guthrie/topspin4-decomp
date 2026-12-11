/* nearmiss: 64 off (LTCG, args in header below); blocker: in the 0x74DF0601 branch the target reloads ctx->mode->rate after the
 * record index store (ctx kept as a clrrwi copy), ours CSEs the rate from the compare (helpers, pointer stores, RecInit did not
 * change it); begin/end add operand order (3 insns) and 0x336A/0x74DF constant hoist order also differ.
 * check: tools/fn_check_ltcg.py <this> ts4_world_collect_marks_888D3AE0=0x888D3AE0 --flags /Oc --include ts4_bitvec_at_8817E150
 *   --include ts4_vector_grow_append_8817F248 --context src/xbox360/q5s_cont_r6_bitvec_at.cpp
 *   --context flags(/Ob1):src/xbox360/q5s_cont_bititer.cpp --context src/xbox360/me_ts4_vector_grow_append_8817F248.c
 *   --context src/xbox360/pp1_pool_primer.c */
/* nmo7 2026-12-02: 64 -> 63 off with the 888D3908 levers (begin() re-reading `(char*)this + off`; key compare through an inline
 *   helper changed nothing here); size still 0x2ac vs 0x2b4: the missing rate reload after the clrrwi ctx copy is the clrrwi-idiom
 *   blocker (same family as 888CDBC8), so not pursued further. See src/xbox360/drafts/q5s_nmo7_888D3908_nearmiss.cpp (7 off). */
/* Swing_DLL.xex (world): walk the 0x44-byte entries of the table at +0x8C of the owner's data and
 * append {index, scaled time, 0} records for entries whose bit is set in the owner's bit vector:
 * kind 0x336AEBDF entries when the mode byte says so (mode 1: matching key), kind 0x74DF0601
 * entries when the frame product matches. */
#ifndef _MSC_VER
#define __forceinline inline
#define __declspec(x)
#endif
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5sWorldCm_It {
    u32 *word;
    int bit;
};
struct Q5sWorldCm_Ref {
    u32 *word;
    u32 mask;
};
struct Q5sWorldCm_Bits {
    Q5sWorldCm_It first;
    Q5sWorldCm_It last;
    u32 size() const
    {
        Q5sWorldCm_It b = first;
        Q5sWorldCm_It e = last;
        return (u32)((e.word - b.word) * 32) - b.bit + e.bit;
    }
};
struct Q5sWorldCm_Rec {
    u32 index;
    int frames;
    float weight;
};
struct Q5sWorldCm_Vec {
    Q5sWorldCm_Rec *begin;
    Q5sWorldCm_Rec *end;
    Q5sWorldCm_Rec *cap;
};
extern "C" Q5sWorldCm_Ref *ts4_bitvec_at_8817E150(Q5sWorldCm_Ref *out, Q5sWorldCm_Bits *v, u32 idx);
extern "C" void ts4_vector_grow_append_8817F248(Q5sWorldCm_Vec *v, Q5sWorldCm_Rec *at, const Q5sWorldCm_Rec *rec);
extern "C" const float g_ts4_event_value;

static __forceinline void Q5sWorldCm_Push(Q5sWorldCm_Vec *v, const Q5sWorldCm_Rec &r)
{
    if (v->end != v->cap) {
        if (v->end != 0)
            *v->end = r;
        v->end++;
    } else {
        ts4_vector_grow_append_8817F248(v, v->end, &r);
    }
}

struct Q5sWorldCm_Entry {
    char pad00[4];
    u32 kind;               /* +0x04 */
    char pad08[0x10];
    int key;                /* +0x18 */
    char pad1c[0x18];
    float time;             /* +0x34 */
    char pad38[0xc];
};
struct Q5sWorldCm_Entry;
struct Q5sWorldCm_Rel {
    int off;
    u32 count;
    Q5sWorldCm_Entry *begin();
    Q5sWorldCm_Entry *end();
};
struct Q5sWorldCm_Data {
    char pad00[0x8c];
    Q5sWorldCm_Rel entries; /* +0x8C */
};
struct Q5sWorldCm_Mode {
    char pad00[0x10];
    int key;                /* +0x10 */
    char pad14[0x1c];
    int rate;               /* +0x30 */
    int frames;             /* +0x34 */
    char pad38[0x63];
    u8 mode;                /* +0x9B */
};
struct Q5sWorldCm_Ctx {
    char pad00[0x24];
    Q5sWorldCm_Data *data;  /* +0x24 */
    char pad28[0x24];
    Q5sWorldCm_Mode *mode;  /* +0x4C */
};
struct Q5sWorldCm_Owner {
    char pad00[4];
    Q5sWorldCm_Ctx *ctx;    /* +0x04 */
    Q5sWorldCm_Vec out;     /* +0x08 */
    Q5sWorldCm_Bits bits;   /* +0x14 */
};

__forceinline Q5sWorldCm_Entry *Q5sWorldCm_Rel::begin()
{
    int o = off;
    Q5sWorldCm_Entry *p = 0;
    if (o != -1)
        p = (Q5sWorldCm_Entry *)((char *)this + o);
    return p;
}
__forceinline Q5sWorldCm_Entry *Q5sWorldCm_Rel::end()
{
    int o = *(volatile int *)&off;
    Q5sWorldCm_Entry *p = 0;
    if (o != -1)
        p = (Q5sWorldCm_Entry *)((char *)this + o) + count;
    return p;
}
static __forceinline bool Q5sWorldCm_Test(Q5sWorldCm_Bits *v, u32 i)
{
    Q5sWorldCm_Ref t;
    Q5sWorldCm_Ref *r = ts4_bitvec_at_8817E150(&t, v, i);
    return (*r->word & r->mask) != 0;
}

static __forceinline bool Q5sWorldCm_FrameHit(Q5sWorldCm_Mode *m, Q5sWorldCm_Entry *e)
{
    return m->frames == m->rate * e->key;
}

static __forceinline int Q5sWorldCm_Rate(Q5sWorldCm_Owner *o)
{
    return o->ctx->mode->rate;
}

static __forceinline void Q5sWorldCm_RecInit(Q5sWorldCm_Rec *r, u32 i, float w)
{
    r->index = i;
    r->weight = w;
}

/* 0x888D3AE0 */
extern "C" void ts4_world_collect_marks_888D3AE0(Q5sWorldCm_Owner *self)
{
    Q5sWorldCm_Data *d = self->ctx->data;
    Q5sWorldCm_Entry *it = d->entries.begin();
    Q5sWorldCm_Entry *end = d->entries.end();
    int i = 0;
    if (it != end) {
        float z = g_ts4_event_value;
        for (; it != end; it++, i++) {
            if ((int)self->bits.size() <= i)
                continue;
            if (it->kind == 0x336AEBDFu && Q5sWorldCm_Test(&self->bits, i) && self->ctx->mode->mode) {
                Q5sWorldCm_Mode *m = self->ctx->mode;
                u8 ok = m->mode == 1 ? m->key == it->key : 0;
                if (ok == 1) {
                    Q5sWorldCm_Rec r;
                    r.index = i;
                    r.frames = (int)((float)m->rate * it->time);
                    r.weight = z;
                    Q5sWorldCm_Push(&self->out, r);
                }
            } else if (it->kind == 0x74DF0601u && Q5sWorldCm_Test(&self->bits, i)) {
                if (Q5sWorldCm_FrameHit(self->ctx->mode, it)) {
                    Q5sWorldCm_Rec r;
                    Q5sWorldCm_RecInit(&r, i, z);
                    r.frames = (int)((float)Q5sWorldCm_Rate(self) * it->time);
                    Q5sWorldCm_Push(&self->out, r);
                }
            }
        }
    }
}
