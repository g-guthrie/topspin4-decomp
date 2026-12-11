/* nearmiss: 10 off (perm best 10, 358 candidates), plain route; fn_888EE920 (pub, table object constructor:
 * zero three vectors and six words, construct the name text from the empty string, clear two flags and
 * four words, then reserve 5 16-byte slots, call the word-vector reserve 8817F8E8 and reserve 130 pairs).
 * Remaining: pure scheduling in the first block. The original alternates store / address strictly
 * (stw 0; addi r23; stw 4(r3); addi r3,r3,0x44; stw 8; addi r4; ...), the candidate emits the name
 * argument `addi r3,r3,0x44` one slot early (stw 0; addi r23; addi r3; stw 4(r31); addi r4; stw 8; ...).
 * No change from: sub-object pointer locals in any order, inline member-init helpers, a real C++
 * constructor with member initialisers, LTCG /Oc with auto-context, numbering pads 0-10.
 * Solved: the slot destroy loop caches v->last before the walk; r23/r21 come out as in the original. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Slot { void *obj; u32 w4; u32 w8; u32 wc; } Slot;
typedef struct Pair { u32 a; u32 b; } Pair;
typedef struct SlotVec { Slot *first; Slot *last; Slot *end; } SlotVec;
typedef struct PairVec { Pair *first; Pair *last; Pair *end; } PairVec;
typedef struct WordVec { u32 *first; u32 *last; u32 *end; } WordVec;
typedef struct Text { u32 w[3]; } Text;
typedef struct Heap Heap;
typedef struct Self {
    SlotVec slots;      /* 0x00 */
    u32 fc, f10, f14;   /* 0x0c */
    WordVec words;      /* 0x18 */
    PairVec pairs;      /* 0x24 */
    u32 f30;
    u32 f34, f38, f3c, f40;
    Text name;          /* 0x44 */
    u8 f50, f51;
} Self;
extern Heap *lbl_88D45B38;
extern const char lbl_880C1320[];
void *ts4_if_call_seq_fn_88883CD0_8860D250(Heap *heap);
void *ts4_node_alloc_for_owner_88613570(void *alloc, unsigned int size, unsigned int align, void *owner);
void ts4_destroy_owned_object(void *obj);
void ts4_assign_formatted_text(Text *t, const char *fmt, ...);
Slot *fn_88181740(Slot *first, Slot *last, Slot *dest);
void fn_8817F8E8(WordVec *v);
Self *fn_888EE920(Self *self);

static __forceinline void *allocate(void *owner, unsigned int bytes)
{
    return ts4_node_alloc_for_owner_88613570(lbl_88D45B38 ? ts4_if_call_seq_fn_88883CD0_8860D250(lbl_88D45B38) : 0, bytes, 4, owner);
}
static __forceinline void destroy_range(Slot *p, Slot *e)
{
    for (; p != e; ++p) ts4_destroy_owned_object(p->obj);
}
static __forceinline void slots_reserve(SlotVec *v, unsigned int n)
{
    Slot *first = v->first;
    if ((unsigned int)(v->end - first) < n) {
        Slot *last = v->last;
        int size = last - first;
        if (first != 0) {
            Slot *buffer = (Slot *)allocate(&v->end, n * sizeof(Slot));
            Slot *p, *e;
            fn_88181740(first, last, buffer);
            first = buffer;
            e = v->last;
            for (p = v->first; p != e; ++p) ts4_destroy_owned_object(p->obj);
            ts4_destroy_owned_object(v->first);
        } else {
            first = (Slot *)allocate(&v->end, n * sizeof(Slot));
        }
        v->first = first;
        v->last = first + size;
        v->end = first + n;
    }
}
static __forceinline void pairs_reserve(PairVec *v, unsigned int n)
{
    Pair *first = v->first;
    if ((unsigned int)(v->end - first) < n) {
        Pair *last = v->last;
        int size = last - first;
        if (first != 0) {
            Pair *buffer = (Pair *)allocate(&v->end, n * sizeof(Pair));
            Pair *src = first;
            Pair *dest = buffer;
            for (; src != last; ++src) {
                if (dest) *dest = *src;
                ++dest;
            }
            first = buffer;
            ts4_destroy_owned_object(v->first);
        } else {
            first = (Pair *)allocate(&v->end, n * sizeof(Pair));
        }
        v->first = first;
        v->last = first + size;
        v->end = first + n;
    }
}

/* Swing_DLL.xex 0x888EE920 */
Self *fn_888EE920(Self *self)
{
    PairVec *pv = &self->pairs;
    self->slots.first = 0;
    self->slots.last = 0;
    self->slots.end = 0;
    self->fc = 0;
    self->f10 = 0;
    self->f14 = 0;
    self->words.first = 0;
    self->words.last = 0;
    self->words.end = 0;
    pv->first = 0;
    pv->last = 0;
    pv->end = 0;
    ts4_assign_formatted_text(&self->name, lbl_880C1320);
    self->f50 = 0;
    self->f51 = 0;
    self->f34 = 0;
    self->f38 = 0;
    self->f3c = 0;
    self->f40 = 0;
    slots_reserve(&self->slots, 5);
    fn_8817F8E8(&self->words);
    pairs_reserve(pv, 130);
    return self;
}
