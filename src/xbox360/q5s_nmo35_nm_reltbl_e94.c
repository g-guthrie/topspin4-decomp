/* Swing_DLL.xex 0x887FFFB8 (0xc8) and its row getters 0x888008B0 / 0x88800A28 / 0x88800B10 (0x74 each), LTCG /Oc,
 * context flags(/Ob1):src/xbox360/hs3_i.c (ts4_reltbl_index_of_e10_88800080 kept out of line so the getters may keep
 * the table base in r6 across the call).
 * 0x887FFFB8: resolve the owner's 12-byte handle at +0x1c (pool = handle word 2, hash 0xc) to a root self-relative
 * table of 16-byte headers, take header [idx] (root offset not -1-checked), and find the 0x94-byte entry whose +0x78
 * word equals *key; returns the iterator (end when absent).
 * Getters (owner, key, sub, idx): find the entry for idx; resolve the +0x84 index table from that entry when idx is 0,
 * else from entry 0; look up sub there and return row [i+1] of the self-relative array at +0x5c (16-byte rows),
 * +0x14 or +0x28 (64-byte rows). Levers: the index table load in each arm (if/else, not ?:), the array header pointer
 * taken before the call, and the row number through an address-taken local (`*pj = i + 1`) for the r10/r11 numbering.
 * The stride-12 siblings 0x88800928 (+0x3c) and 0x888009A8 (+0x4c) stay 4 off (rel load lands in r10, target r9). */
#ifndef _MSC_VER
#define __declspec(x)
#endif
typedef unsigned int u32;
typedef struct Q5sNmo35H12 { u32 a, b, c; } Q5sNmo35H12;
typedef struct Q5sNmo35RelHdr { int off; u32 count; } Q5sNmo35RelHdr;
typedef struct Q5sNmo35E94 {
    char pad0[0x14];
    Q5sNmo35RelHdr t14;
    char pad1[0x28 - 0x1c];
    Q5sNmo35RelHdr t28;
    char pad2[0x5c - 0x30];
    Q5sNmo35RelHdr t5c;
    char pad5[0x78 - 0x64];
    u32 key;
    char pad6[0x84 - 0x7c];
    Q5sNmo35RelHdr *idx;
    char pad7[0x94 - 0x88];
} Q5sNmo35E94;
typedef struct Q5sNmo35Owner { char pad[0x1c]; Q5sNmo35H12 h; } Q5sNmo35Owner;
typedef struct Q5sNmo35R10 { u32 w[4]; } Q5sNmo35R10;
typedef struct Q5sNmo35R40 { u32 w[16]; } Q5sNmo35R40;

char *ts4_glue_handle_resolve_alt_88923458(u32 pool, Q5sNmo35H12 h, u32 hash);
int ts4_reltbl_index_of_e10_88800080(Q5sNmo35RelHdr *h, u32 *key);

static __inline char *q5s_nmo35_rel_begin(Q5sNmo35RelHdr *h)
{
    char *p = 0;
    if (h->off != -1)
        p = (char *)h + h->off;
    return p;
}

static __inline char *q5s_nmo35_rel_end(Q5sNmo35RelHdr *h, u32 stride)
{
    char *p = 0;
    if (h->off != -1)
        p = (char *)h + h->off + h->count * stride;
    return p;
}

__declspec(noinline) Q5sNmo35E94 *ts4_reltbl_find_e94_by_handle_887FFFB8(Q5sNmo35Owner *o, u32 *key, u32 idx)
{
    Q5sNmo35H12 h = o->h;
    Q5sNmo35RelHdr *root = (Q5sNmo35RelHdr *)ts4_glue_handle_resolve_alt_88923458(h.c, h, 0xc);
    Q5sNmo35RelHdr *e = (Q5sNmo35RelHdr *)((char *)root + root->off + idx * 16);
    Q5sNmo35E94 *it = (Q5sNmo35E94 *)q5s_nmo35_rel_begin(e);
    Q5sNmo35E94 *end = (Q5sNmo35E94 *)q5s_nmo35_rel_end(e, 0x94);
    if (end != it) {
        u32 k = *key;
        for (; end != it; it++) {
            if (k == it->key)
                break;
        }
    }
    return it;
}

#define Q5S_NMO35_GET(name, fld, T) \
T *name(Q5sNmo35Owner *o, u32 *key, u32 *sub, int idx) \
{ \
    Q5sNmo35E94 *e = ts4_reltbl_find_e94_by_handle_887FFFB8(o, key, idx); \
    Q5sNmo35RelHdr *ix; \
    Q5sNmo35RelHdr *t; \
    int i; \
    if (idx == 0) \
        ix = e->idx; \
    else \
        ix = ts4_reltbl_find_e94_by_handle_887FFFB8(o, key, 0)->idx; \
    t = &e->fld; \
    i = ts4_reltbl_index_of_e10_88800080(ix, sub); \
    { \
        int j; \
        int *pj = &j; \
        *pj = i + 1; \
        return (T *)((char *)t + t->off) + j; \
    } \
}

Q5S_NMO35_GET(ts4_reltbl_e94_row_5c_888008B0, t5c, Q5sNmo35R10)
Q5S_NMO35_GET(ts4_reltbl_e94_row_14_88800A28, t14, Q5sNmo35R40)
Q5S_NMO35_GET(ts4_reltbl_e94_row_28_88800B10, t28, Q5sNmo35R40)
