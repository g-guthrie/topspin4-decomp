/* nearmiss: 10 off each (0x8870E8F0, 0x8870EA08), plain route /Oc; blocker: the target loads a->offset once above the
 * `count == 1` branch (shared by the two begin selects) and reloads it for end; cl here loads it per path and reuses
 * the begin load for end. Tried: offset local, begin before the test, struct iterators (value / out-param),
 * differently typed end read, perm_auto 176 candidates. No lever known that improves the odds later: open. */
/* Renderer: weighted random choice from a self-relative array of a data block. Plain route, /Oc. */
#include "../include/ts4/containers.h"

/* 0x14-byte choice with its weight at +0x10 (array header at block+0x60). */
typedef struct Ts4RendChoice14 {
    char pad_0000[0x10];
    float weight;           /* +0x10 V 8870E8F0 */
} Ts4RendChoice14;
/* 0x0C-byte choice with its weight at +0x04 (array header at block+0x08). */
typedef struct Ts4RendChoice0C {
    int f00;
    float weight;           /* +0x04 V 8870EA08 */
    int f08;
} Ts4RendChoice0C;

typedef struct Ts4RendChoiceBlock {
    char pad_0000[0x8];
    Ts4RelArray choices_0c; /* +0x08 V 8870EA08 */
    char pad_0010[0x60 - 0x10];
    Ts4RelArray choices_14; /* +0x60 V 8870E8F0 */
} Ts4RendChoiceBlock;

/* Object of 0x8870E8F0 / 0x8870EA08: its data block at +0x14. */
typedef struct Ts4RendChoiceOwner {
    char pad_0000[0x14];
    Ts4RendChoiceBlock *block;  /* +0x14 V 8870E8F0 8870EA08 */
} Ts4RendChoiceOwner;

/* Engine singleton at lbl_88D45B1C: its random generator at +0x228. */
typedef struct Ts4RendEngineRng {
    char pad_0000[0x228];
    char rng[4];            /* +0x228 V 8870E8F0 (address passed to ts4_rng_range_8861E598) */
} Ts4RendEngineRng;
extern Ts4RendEngineRng *lbl_88D45B1C;
extern float ts4_rng_range_8861E598(void *rng, float lo, float hi);

#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif

/* Pick one element with probability weight / sum(weights); 0 for an empty array. A single element is
 * returned without drawing. */
#define TS4_REND_WEIGHTED_PICK(NAME, T, FIELD) \
    TS4_REND_FI T *NAME##_begin(Ts4RelArray *a) \
    { \
        if (a->offset == -1) return 0; \
        return (T *)((char *)a + a->offset); \
    } \
    TS4_REND_FI T *NAME##_end(Ts4RelArray *a) \
    { \
        if (a->offset == -1) return 0; \
        return (T *)((char *)a + (a->count * sizeof(T) + a->offset)); \
    } \
    T *NAME(Ts4RendChoiceOwner *self) \
    { \
        Ts4RendChoiceBlock *block = self->block; \
        if (block) { \
            unsigned int count = (unsigned int)block->FIELD.count; \
            if (count != 0) { \
                Ts4RelArray *a = &block->FIELD; \
                T *begin, *end, *it; \
                float sum, r, acc; \
                if (count == 1) return NAME##_begin(a); \
                begin = NAME##_begin(a); \
                end = NAME##_end(a); \
                sum = 0.0f; \
                for (it = begin; it != end; ++it) sum += it->weight; \
                r = ts4_rng_range_8861E598(lbl_88D45B1C->rng, 0.0f, sum); \
                acc = 0.0f; \
                for (it = begin; it != end; ++it) { \
                    acc += it->weight; \
                    if (r <= acc) return it; \
                } \
            } \
        } \
        return 0; \
    }

TS4_REND_WEIGHTED_PICK(ts4_rend_weighted_pick14_8870E8F0, Ts4RendChoice14, choices_14) /* 0x8870E8F0 */
TS4_REND_WEIGHTED_PICK(ts4_rend_weighted_pick0c_8870EA08, Ts4RendChoice0C, choices_0c) /* 0x8870EA08 */
