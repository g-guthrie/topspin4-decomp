/* Heap factory for a table of ten 512-byte inline-buffer strings (eng subsystem, Q5S round 3).
 * Each string is default-constructed (8-byte block in the inline store) and then reserved to 0x1FF chars. */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif

extern "C" void *lbl_88D45B38;                   /* engine heap */
extern "C" void *ts4_node_dispatch_with_target_88613268(void *heap, int size, int align, int a, int b);
extern "C" char *fn_88562DC0(char *dst, const char *src, u32 n);   /* memmove */

#ifdef _MSC_VER
inline void *operator new(unsigned int, void *p) { __assume(p != 0); return p; }
#else
inline void *operator new(unsigned long, void *p) { return p; }
#endif

struct Ts4Store512 { char bytes[0x200]; };

/* allocator (the inline store) plus the capacity-end pointer */
struct Ts4EndProxy512 {
    Ts4Store512 store;
    char *end;
    __forceinline Ts4EndProxy512(const Ts4Store512 &a, char *p) : store(a), end(p) {}
};

struct Ts4String512Data {
    char *first;
    char *last;
    struct { Ts4Store512 store; char *end; } eos;
};

struct Ts4String512 {
    char *first;
    char *last;
    Ts4EndProxy512 eos;

    __forceinline Ts4String512(const Ts4Store512 &a) : first(0), last(0), eos(a, 0)
    {
        allocate_block(8);
        *first = 0;
        reserve();
    }
    __forceinline void allocate_block(u32 n)
    {
        first = eos.store.bytes;
        last = first;
        eos.end = first + n;
    }
    __forceinline void reserve()
    {
        if ((u32)(eos.end - first) - 1 <= 0x1FF) {
            char *nb = eos.store.bytes;
            char *ne;
            if (last == first)
                ne = nb;
            else {
                u32 n = last - first;
                ne = fn_88562DC0(nb, first, n) + n;
            }
            *ne = 0;
            first = nb;
            last = ne;
            eos.end = nb + 0x200;
        }
    }
};

template <int N> struct Ts4StrTable {
    u32 a;
    u32 b;
    u32 c;
    Ts4String512Data strs[10];
    char rest[N];
    __forceinline Ts4StrTable(u32 a_, u32 b_) : a(a_), b(b_)
    {
        Ts4String512Data *s = strs;
        for (int n = 9; n >= 0; --n, ++s) {
            Ts4Store512 tmp;                     /* default allocator state, copied uninitialised */
            new (s) Ts4String512(tmp);
        }
    }
};


/* 0x881A6000 */
extern "C" Ts4StrTable<0x50> *ts4_str512_table_new_881A6000(const u32 *a, const u32 *b)
{
    void *p = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x14D8, 4, 0, 2);
    if (p)
        return new (p) Ts4StrTable<0x50>(*a, *b);
    return 0;
}

/* 0x881A6100 */
extern "C" Ts4StrTable<0x4C> *ts4_str512_table_new_881A6100(const u32 *a, const u32 *b)
{
    void *p = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x14D4, 4, 0, 2);
    if (p)
        return new (p) Ts4StrTable<0x4C>(*a, *b);
    return 0;
}
