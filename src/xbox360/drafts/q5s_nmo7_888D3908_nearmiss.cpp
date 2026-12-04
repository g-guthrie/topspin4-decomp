/* nearmiss (nmo7 2026-12-02): 7 off (LTCG /Oc). Swing_DLL.xex 0x888D3908: walk the 0x44-byte entries at +0x8C of the owner's data
 * and append {index, scaled time, 0} records for kind 0xEA976487 entries whose bit is set, when mode9a == 1 and lo < key <= hi.
 * Sibling of 0x888D3AE0 (src/xbox360/drafts/q5s_world_888d3ae0_nearmiss.cpp).
 * check: tools/fn_check_ltcg.py <this> ts4_world_collect_range_marks_888D3908=0x888D3908 --flags /Oc --include ts4_bitvec_at_8817E150
 *   --include ts4_vector_grow_append_8817F248 --context src/xbox360/q5s_cont_r6_bitvec_at.cpp
 *   --context flags(/Ob1):src/xbox360/q5s_cont_bititer.cpp --context src/xbox360/me_ts4_vector_grow_append_8817F248.c
 *   --context src/xbox360/pp1_pool_primer.c
 * Progress: 12 -> 8 (key compare through an inline InRange helper fixes the key-load hoist) -> 7 (begin() re-reads off).
 * Blocker 1 (2 insns): end() adds: target add r10,r9,r10; add r27,r10,r11 ((count*0x44 + off) + this), ours
 *   (count*0x44 + this) + off. Re-reading off in end() (`(char*)this + off` with the volatile check) fixes the adds but moves the
 *   reloaded off to r9 (7 off elsewhere). No effect: explicit int/u32 groupings (o + count*0x44, count*0x44 + o, (u32)this + ...),
 *   &((char*)this)[...], p += count as a separate statement, a named count copy, &p[count]; a pointer copy of the base is worse (11).
 * Blocker 2 (5 insns): constant hoist order: target lis g; lis 0xEA97 (r10); addi r28; addi r31; ori; lfs g_ts4_event_value. Probably
 *   follows from blocker 1 (r10 is free in the target). Local constants, a pointer copy of z (lever Z) changed nothing; reading the
 *   global inside the loop loses the f31 hoist; literal 0.0f gives the right lis/ori order but a __pool@ base with an extra addi. */
#ifndef _MSC_VER
#define __forceinline inline
#define __declspec(x)
#endif
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5sNmo7Wm_It {
    u32 *word;
    int bit;
};
struct Q5sNmo7Wm_Ref {
    u32 *word;
    u32 mask;
};
struct Q5sNmo7Wm_Bits {
    Q5sNmo7Wm_It first;
    Q5sNmo7Wm_It last;
    u32 size() const
    {
        Q5sNmo7Wm_It b = first;
        Q5sNmo7Wm_It e = last;
        return (u32)((e.word - b.word) * 32) - b.bit + e.bit;
    }
};
struct Q5sNmo7Wm_Rec {
    u32 index;
    int frames;
    float weight;
};
struct Q5sNmo7Wm_Vec {
    Q5sNmo7Wm_Rec *begin;
    Q5sNmo7Wm_Rec *end;
    Q5sNmo7Wm_Rec *cap;
};
extern "C" Q5sNmo7Wm_Ref *ts4_bitvec_at_8817E150(Q5sNmo7Wm_Ref *out, Q5sNmo7Wm_Bits *v, u32 idx);
extern "C" void ts4_vector_grow_append_8817F248(Q5sNmo7Wm_Vec *v, Q5sNmo7Wm_Rec *at, const Q5sNmo7Wm_Rec *rec);
extern "C" const float g_ts4_event_value;

static __forceinline void Q5sNmo7Wm_Push(Q5sNmo7Wm_Vec *v, const Q5sNmo7Wm_Rec &r)
{
    if (v->end != v->cap) {
        if (v->end != 0)
            *v->end = r;
        v->end++;
    } else {
        ts4_vector_grow_append_8817F248(v, v->end, &r);
    }
}

struct Q5sNmo7Wm_Entry {
    char pad00[4];
    u32 kind;               /* +0x04 */
    char pad08[0x10];
    int key;                /* +0x18 */
    char pad1c[0x18];
    float time;             /* +0x34 */
    char pad38[0xc];
};
struct Q5sNmo7Wm_Entry;
struct Q5sNmo7Wm_Rel {
    int off;
    u32 count;
    Q5sNmo7Wm_Entry *begin();
    Q5sNmo7Wm_Entry *end();
};
struct Q5sNmo7Wm_Data {
    char pad00[0x8c];
    Q5sNmo7Wm_Rel entries; /* +0x8C */
};
struct Q5sNmo7Wm_Mode {
    char pad00[0x8];
    int hi;                 /* +0x08 */
    int lo;                 /* +0x0C */
    int key;                /* +0x10 */
    char pad14[0x1c];
    int rate;               /* +0x30 */
    int frames;             /* +0x34 */
    char pad38[0x62];
    u8 mode9a;              /* +0x9A */
    u8 mode;                /* +0x9B */
};
struct Q5sNmo7Wm_Ctx {
    char pad00[0x24];
    Q5sNmo7Wm_Data *data;  /* +0x24 */
    char pad28[0x24];
    Q5sNmo7Wm_Mode *mode;  /* +0x4C */
};
struct Q5sNmo7Wm_Owner {
    char pad00[4];
    Q5sNmo7Wm_Ctx *ctx;    /* +0x04 */
    Q5sNmo7Wm_Vec out;     /* +0x08 */
    Q5sNmo7Wm_Bits bits;   /* +0x14 */
};

__forceinline Q5sNmo7Wm_Entry *Q5sNmo7Wm_Rel::begin()
{
    int o = off;
    Q5sNmo7Wm_Entry *p = 0;
    if (o != -1)
        p = (Q5sNmo7Wm_Entry *)((char *)this + off);   /* re-reading the member gives the target's add order */
    return p;
}
__forceinline Q5sNmo7Wm_Entry *Q5sNmo7Wm_Rel::end()
{
    int o = *(volatile int *)&off;   /* the target reloads off here */
    Q5sNmo7Wm_Entry *p = 0;
    if (o != -1)
        p = (Q5sNmo7Wm_Entry *)((char *)this + o) + count;
    return p;
}
static __forceinline bool Q5sNmo7Wm_Test(Q5sNmo7Wm_Bits *v, u32 i)
{
    Q5sNmo7Wm_Ref t;
    Q5sNmo7Wm_Ref *r = ts4_bitvec_at_8817E150(&t, v, i);
    return (*r->word & r->mask) != 0;
}

static __forceinline bool Q5sNmo7Wm_FrameHit(Q5sNmo7Wm_Mode *m, Q5sNmo7Wm_Entry *e)
{
    return m->frames == m->rate * e->key;
}

static __forceinline int Q5sNmo7Wm_Rate(Q5sNmo7Wm_Owner *o)
{
    return o->ctx->mode->rate;
}

static __forceinline void Q5sNmo7Wm_RecInit(Q5sNmo7Wm_Rec *r, u32 i, float w)
{
    r->index = i;
    r->weight = w;
}

static __forceinline u8 Q5sNmo7Wm_InRange(Q5sNmo7Wm_Mode *m, int key)
{
    return m->mode9a == 1 ? (m->lo < key && m->hi >= key) : 0;
}

/* 0x888D3908 */
extern "C" void ts4_world_collect_range_marks_888D3908(Q5sNmo7Wm_Owner *self)
{
    Q5sNmo7Wm_Data *d = self->ctx->data;
    Q5sNmo7Wm_Entry *it = d->entries.begin();
    Q5sNmo7Wm_Entry *end = d->entries.end();
    int i = 0;
    if (it != end) {
        float z = g_ts4_event_value;
        for (; it != end; it++, i++) {
            if ((int)self->bits.size() <= i)
                continue;
            if (it->kind == 0xEA976487u && Q5sNmo7Wm_Test(&self->bits, i) && self->ctx->mode->mode9a) {
                Q5sNmo7Wm_Mode *m = self->ctx->mode;
                u8 ok = Q5sNmo7Wm_InRange(m, it->key);
                if (ok == 1) {
                    Q5sNmo7Wm_Rec r;
                    r.index = i;
                    r.frames = (int)((float)m->rate * it->time);
                    r.weight = z;
                    Q5sNmo7Wm_Push(&self->out, r);
                }
            }
        }
    }
}
