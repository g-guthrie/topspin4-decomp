/* Swing_DLL.xex 0x8827B928: uninitialized_copy over 0x1c-byte items {u32 key; vector<u32> a; vector<u32> b}
 * (the out-of-line copy of the 0x8827A540 emplace_back grow step). The vectors are copy-constructed by fn_88166BC0. */
typedef struct U32Vec { unsigned int *first; unsigned int *last; unsigned int *end; } U32Vec;
typedef struct Item28 { unsigned int key; U32Vec a; U32Vec b; } Item28;
U32Vec *fn_88166BC0(U32Vec *v, const U32Vec *src);

static __inline void item28_copy(Item28 *d, const Item28 *s)
{
    d->key = s->key;
    fn_88166BC0(&d->a, &s->a);
    fn_88166BC0(&d->b, &s->b);
}

Item28 *ts4_item28_uninit_copy_8827B928(const Item28 *first, const Item28 *last, Item28 *dest)
{
    for (; first != last; ++dest, ++first)
        if (dest) item28_copy(dest, first);
    return dest;
}
