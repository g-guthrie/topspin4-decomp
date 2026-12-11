/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): find by key in a self-relative record array (q5s eng).
 * Route: LTCG (/Oc). Context: nogl:src/xbox360/fk_004.c and nogl:src/xbox360/fk_010.c (the key getters stay opaque
 * real calls, so the loop keeps its values in saved registers), src/xbox360/pp1_pool_primer.c.
 * Spec: work/specs/Q5S/q5s_eng_selfrel_find.json.
 *
 * Header {int offset; int count} followed (at this + offset) by count records. find() walks the records, asks the
 * record type's key getter for the key word and returns the first record whose key equals *key (reloaded every
 * iteration), else 0. Written as a C++ member: `this` is what fixes `add r11,r30,r11` (index first) on the
 * strength-reduced i*S temp; every C free-function form of the same expression gives `add r11,r11,r30`.
 */
typedef unsigned int u32;

struct Ts4Rec24;
struct Ts4Rec12;
extern "C" const u32 *ts4_fn_88273620(Ts4Rec24 *rec);   /* returns &rec->w[3] */
extern "C" const u32 *ts4_fn_88472450(Ts4Rec12 *rec);   /* returns &rec->w[2] */

struct Ts4Rec24 {
    u32 w[6];
    static const u32 *Key(Ts4Rec24 *r) { return ts4_fn_88273620(r); }
};
struct Ts4Rec12 {
    u32 w[3];
    static const u32 *Key(Ts4Rec12 *r) { return ts4_fn_88472450(r); }
};

template <class T> struct Ts4SelfRelArray {
    int offset;                                    /* +0x0 byte offset of the records from this */
    int count;                                     /* +0x4 */
    T *at(int i) { return (T *)((char *)this + offset) + i; }
    T *find(const u32 *key);
};

/* Swing_DLL.xex 0x88265938 (T = Ts4Rec24), 0x88265E30 (T = Ts4Rec12) */
template <class T> T *Ts4SelfRelArray<T>::find(const u32 *key)
{
    T *r = 0;
    int n = count;
    for (int i = 0; i < n; i++) {
        T *e = at(i);
        u32 k = *key;
        if (*T::Key(e) == k) {
            r = e;
            break;
        }
    }
    return r;
}

template struct Ts4SelfRelArray<Ts4Rec24>;
template struct Ts4SelfRelArray<Ts4Rec12>;
