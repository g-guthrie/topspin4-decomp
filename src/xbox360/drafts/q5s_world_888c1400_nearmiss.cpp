/* nearmiss: 5 off each with /DV=1 (0x888C1400 set-all, 0x888C14D0 clear-all; plain or LTCG, identical); blocker: the by-value iterator pair of size(): target copies first (to 0x58) then last (to 0x50) in the loop head but stores last, first in the loop tail; copying e first gives the right head and slots but the tail loads last before first; copying b first puts b in 0x50 (10 off). 23 shapes of size() tried. Same staging problem as 0x888C1368 (eq_q5_gameplay_small_h.c) */
/* World bit set: set / clear every bit of the bit vector at +0x8 (Swing_DLL.xex). */
typedef unsigned int u32;

struct Q5sWorldBits_It {
    u32 *word;
    u32 bit;
};
struct Q5sWorldBits_Ref {
    u32 *word;
    u32 mask;
};
static inline int operator-(Q5sWorldBits_It a, Q5sWorldBits_It b)
{
    return (int)(a.word - b.word) * 32 - b.bit + a.bit;
}
static inline int dist(Q5sWorldBits_It b, Q5sWorldBits_It a)
{
    return (int)(a.word - b.word) * 32 - b.bit + a.bit;
}
static inline int distr(const Q5sWorldBits_It &b, const Q5sWorldBits_It &a)
{
    return (int)(a.word - b.word) * 32 - b.bit + a.bit;
}
static inline int diste(Q5sWorldBits_It a, Q5sWorldBits_It b)
{
    return (int)(a.word - b.word) * 32 - b.bit + a.bit;
}
struct Q5sWorldBits_Vec {
    Q5sWorldBits_It first;
    Q5sWorldBits_It last;
    Q5sWorldBits_It begin() const { return first; }
    Q5sWorldBits_It end() const { return last; }
#if V == 1
    u32 size() const { Q5sWorldBits_It e = end(); Q5sWorldBits_It b = begin(); return e - b; }
#elif V == 2
    u32 size() const { Q5sWorldBits_It b = begin(); Q5sWorldBits_It e = end(); return e - b; }
#elif V == 4
    u32 size() const { Q5sWorldBits_It b = begin(); return end() - b; }
#elif V == 5
    u32 size() const { Q5sWorldBits_It e = end(); return e - begin(); }
#elif V == 6
    u32 size() const { return distr(begin(), end()); }
#elif V == 7
    u32 size() const { return diste(end(), begin()); }
#elif V == 8
    u32 size() const { const Q5sWorldBits_It e = last; const Q5sWorldBits_It b = first; return (int)(e.word - b.word) * 32 - b.bit + e.bit; }
#elif V == 9
    u32 size() const { Q5sWorldBits_It e; Q5sWorldBits_It b; e = last; b = first; return (u32)((e.word - b.word) * 32) - b.bit + e.bit; }
#elif V == 10
    u32 size() const { Q5sWorldBits_It e; Q5sWorldBits_It b; b = first; e = last; return (u32)((e.word - b.word) * 32) - b.bit + e.bit; }
#elif V == 11
    u32 size() const { Q5sWorldBits_It b; Q5sWorldBits_It e; e = last; b = first; return (u32)((e.word - b.word) * 32) - b.bit + e.bit; }
#elif V == 12
    u32 size() const { Q5sWorldBits_It b; Q5sWorldBits_It e; b = first; e = last; return (u32)((e.word - b.word) * 32) - b.bit + e.bit; }
#elif V == 13
    u32 size() const { Q5sWorldBits_It e; { Q5sWorldBits_It b; b = first; e = last; return (u32)((e.word - b.word) * 32) - b.bit + e.bit; } }
#elif V == 14
    u32 size() const { Q5sWorldBits_It b; b = first; { Q5sWorldBits_It e; e = last; return (u32)((e.word - b.word) * 32) - b.bit + e.bit; } }
#elif V == 15
    u32 size() const { return last - begin(); }
#elif V == 16
    u32 size() const { return end() - first; }
#elif V == 17
    u32 size() const { Q5sWorldBits_It b = first; return diste(end(), b); }
#elif V == 18
    u32 size() const { Q5sWorldBits_It b(first); Q5sWorldBits_It e(last); return distr(b, e); }
#elif V == 20
    u32 size() const { Q5sWorldBits_It e0; Q5sWorldBits_It b = first; Q5sWorldBits_It e = last; e0 = e; return distr(b, e0); }
#elif V == 21
    u32 size() const { Q5sWorldBits_It e; Q5sWorldBits_It b; b = first; e = last; return distr(b, e); }
#elif V == 22
    u32 size() const { Q5sWorldBits_It t[2]; t[1] = first; t[0] = last; return distr(t[1], t[0]); }
#elif V == 23
    u32 size() const { struct { Q5sWorldBits_It e, b; } t; t.b = first; t.e = last; return distr(t.b, t.e); }
#elif V == 3
    u32 size() const { return dist(begin(), end()); }
#else
    u32 size() const { return end() - begin(); }
#endif
};
struct Q5sWorldBits_Owner {
    char pad00[8];
    Q5sWorldBits_Vec bits;
};

extern "C" {
Q5sWorldBits_Ref *ts4_bitvec_at_8817E150(Q5sWorldBits_Ref *out, Q5sWorldBits_Vec *v, u32 idx);
void ts4_world_bits_set_all_888C1400(Q5sWorldBits_Owner *self);
void ts4_world_bits_clear_all_888C14D0(Q5sWorldBits_Owner *self);
}

/* 0x888C1400 */
void ts4_world_bits_set_all_888C1400(Q5sWorldBits_Owner *self)
{
    for (u32 i = 0; i < self->bits.size(); i++) {
        Q5sWorldBits_Ref t;
        Q5sWorldBits_Ref *r = ts4_bitvec_at_8817E150(&t, &self->bits, i);
        *r->word |= r->mask;
    }
}

/* 0x888C14D0 */
void ts4_world_bits_clear_all_888C14D0(Q5sWorldBits_Owner *self)
{
    for (u32 i = 0; i < self->bits.size(); i++) {
        Q5sWorldBits_Ref t;
        Q5sWorldBits_Ref *r = ts4_bitvec_at_8817E150(&t, &self->bits, i);
        *r->word &= ~r->mask;
    }
}
