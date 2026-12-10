/* Swing_DLL.xex 0x88866030 (rules): load a script-bound rules object's 0x34-byte blocks from a
 * self-relative table. Resizes the block vector (+0x24) to the table's entry count, then fills one
 * block per 0x14-byte entry: the entry's name (at most 0x13 characters), its id and its list of
 * kind hashes, each mapped to a small code (unknown hashes leave the slot untouched).
 * LTCG route (/Oc). Name kept as fn_: fk5_001.c calls it. */
#ifdef _MSC_VER
#define Q5F1P_FI __forceinline
#else
#define Q5F1P_FI inline
#endif
typedef unsigned int u32;

struct Q5f1pBlock34 {
    char name[0x14];           /* +0x00 */
    u32 id;                    /* +0x14 */
    int codes[6];              /* +0x18 */
    int count;                 /* +0x30 */
    Q5f1pBlock34() : id(0) {}
};
extern "C" {
void ts4_copy_block34_881AC4B0(Q5f1pBlock34 *dst, Q5f1pBlock34 *src);
struct Q5f1pBlock34Vec;
void ts4_rec34vec_fill_insert_881AB978(Q5f1pBlock34Vec *self, Q5f1pBlock34 *pos, u32 n, const Q5f1pBlock34 *x);
extern char lbl_880C1320[];    /* "" */
}
struct Q5f1pBlock34Vec {
    Q5f1pBlock34 *first; Q5f1pBlock34 *last; Q5f1pBlock34 *cap;
    static Q5F1P_FI Q5f1pBlock34 *ucopy(Q5f1pBlock34 *f, Q5f1pBlock34 *l, Q5f1pBlock34 *d)
    { int n; for (n = l - f; n > 0; n--, f++, d++) ts4_copy_block34_881AC4B0(d, f); return d; }
    Q5f1pBlock34 *begin() { return first; }
    Q5f1pBlock34 *end() { return last; }
    u32 size() { return last - first; }
    Q5F1P_FI Q5f1pBlock34 *erase(Q5f1pBlock34 *f, Q5f1pBlock34 *l) { Q5f1pBlock34 *p = ucopy(l, end(), f); last = p; return f; }
    Q5F1P_FI void resize(u32 n, const Q5f1pBlock34 &x = Q5f1pBlock34())
    {
        if (n < size())
            erase(begin() + n, end());
        else
            ts4_rec34vec_fill_insert_881AB978(this, end(), n - size(), &x);
    }
};

/* Self-relative array {offset, count}; offset -1 = empty. */
template <class T> struct Q5f1pRelArray {
    int offset;
    int count;
    T *begin() { T *r = 0; if (offset != -1) r = (T *)((char *)this + offset); return r; }
    T *end() { T *r = 0; if (offset != -1) r = (T *)((char *)this + offset) + count; return r; }
};
struct Q5f1pRelString {
    int offset;
    const char *c_str() { return offset != -1 ? (const char *)this + offset : lbl_880C1320; }
};
struct Q5f1pEntry {
    Q5f1pRelArray<u32> kinds;  /* +0x00 */
    u32 unk_08;
    u32 id;                    /* +0x0C */
    Q5f1pRelString name;       /* +0x10 */
};
struct Q5f1pScriptRules {
    char pad_00[0x24];
    Q5f1pBlock34Vec blocks;    /* +0x24 */
};

static Q5F1P_FI void q5f1p_copy_name(char *dst, const char *src, int max)
{
    char *end = dst + max;
    for (; dst != end && *src; dst++, src++)
        *dst = *src;
    *dst = 0;
}

/* Swing_DLL.xex 0x88866030 */
extern "C" void fn_88866030(Q5f1pScriptRules *self, Q5f1pRelArray<Q5f1pEntry> *table)
{
    self->blocks.resize(table->count);
    Q5f1pBlock34 *b = self->blocks.begin();
    for (Q5f1pEntry *end = table->end(), *e = table->begin(); end != e; e++, b++) {
        q5f1p_copy_name(b->name, e->name.c_str(), 0x13);
        b->id = e->id;
        int n = 0;
        for (u32 *kend = e->kinds.end(), *k = e->kinds.begin(); kend != k; k++, n++) {
            if (*k == 0xED91BEED) b->codes[n] = 0;
            else if (*k == 0x26CD6D48) b->codes[n] = 1;
            else if (*k == 0xB3EED32C) b->codes[n] = 2;
            else if (*k == 0x78B20089) b->codes[n] = 3;
            else if (*k == 0x4A9016B9) b->codes[n] = 4;
            else if (*k == 0x81CCC51C) b->codes[n] = 5;
        }
        b->count = n;
    }
}
