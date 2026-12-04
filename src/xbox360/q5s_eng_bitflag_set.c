/* Set one flag bit, or all of them, in a vector<bool>-style bit array at +0xC4 depending on the
 * owner's object state (eng subsystem, Q5S round 3; bit iterators as cw8_core_b.c and
 * advance_bit_cursor_to_location.c, holder release as cx25_core_c.c). */
typedef unsigned int u32;
typedef unsigned char u8;

extern long _InterlockedIncrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedIncrement)
#endif

typedef struct Ts4BitIter { u32 *word; u32 bit; } Ts4BitIter;
typedef struct Ts4BitRef { u32 *word; u32 mask; } Ts4BitRef;

typedef struct Ts4RcObj {
    const void *vt;
    volatile long rc;                            /* +0x4 */
    char pad_008[0xAA - 0x8];
    u8 all;                                      /* +0xAA: nonzero = address single bits */
} Ts4RcObj;

typedef struct Ts4FlagOwner {
    char pad_000[0x50];
    Ts4RcObj *obj;                               /* +0x50 */
} Ts4FlagOwner;

typedef struct Ts4FlagSet {
    char pad_000[0x6C];
    Ts4FlagOwner *owner;                         /* +0x6C */
    char pad_070[0xC8 - 0x70];
    Ts4BitIter first;                            /* +0xC8 */
    Ts4BitIter last;                             /* +0xD0 */
} Ts4FlagSet;

extern long ts4_if_atomic_interlocked_dec_881876D0(Ts4RcObj *p);
extern void ts4_bit_fill_881EE580(Ts4BitIter *it, Ts4BitIter *last, const u8 *value);
extern Ts4BitRef *ts4_advance_bit_cursor_to_location(Ts4BitRef *out, const Ts4BitIter *source, int distance);

/* 0x881E88D0: bits[index] = value when the owner's object is in single-bit mode, else fill all bits. */
void ts4_flag_set_881E88D0(Ts4FlagSet *s, int index, u8 value)
{
    Ts4RcObj *o = s->owner->obj;
    if (o) {
        _InterlockedIncrement(&o->rc);
        ts4_if_atomic_interlocked_dec_881876D0(o);
        if (o->all == 0) {
            Ts4BitIter last = s->last;
            Ts4BitIter first = s->first;
            ts4_bit_fill_881EE580(&first, &last, &value);
        } else {
            Ts4BitRef r;
            Ts4BitRef *ref = ts4_advance_bit_cursor_to_location(&r, &s->first, index);
            if (value)
                *ref->word |= ref->mask;
            else
                *ref->word &= ~ref->mask;
        }
    }
}
