/* Swing_DLL.xex 0x8826C728: std::map/multimap<float, ...>::count (SGI STL): equal_range by
   lower_bound / upper_bound over the red-black tree, then counts the in-order steps between them.
   Node: parent +4, left +8, right +0xC, key float +0x10; header pointer at +0. */
typedef unsigned int u32;

struct EngFRbNode {
    int color;
    EngFRbNode *parent;
    EngFRbNode *left;
    EngFRbNode *right;
    float key;
};

extern "C" EngFRbNode *ts4_rb_tree_increment_8815D480(EngFRbNode *x);

#ifndef _MSC_VER
#define __forceinline inline
#endif
static __forceinline void eng_distance(EngFRbNode *first, EngFRbNode *last, u32 &n)
{
    while (first != last) {
        first = ts4_rb_tree_increment_8815D480(first);
        ++n;
    }
}

struct EngFLess {
    bool operator()(const float &a, const float &b) const { return a < b; }
};

struct EngFMap {
    EngFRbNode *header;
    EngFLess comp;

    EngFRbNode *lower_bound(const float &k) const
    {
        EngFRbNode *y = header;
        EngFRbNode *x = header->parent;
        while (x != 0) {
            if (!comp(x->key, k)) {
                y = x;
                x = x->left;
            } else
                x = x->right;
        }
        return y;
    }
    EngFRbNode *upper_bound(const float &k) const
    {
        EngFRbNode *y = header;
        EngFRbNode *x = header->parent;
        while (x != 0) {
            if (comp(k, x->key)) {
                y = x;
                x = x->left;
            } else
                x = x->right;
        }
        return y;
    }
    u32 count(const float &k) const;
};

u32 EngFMap::count(const float &k) const
{
    EngFRbNode *last = upper_bound(k);
    EngFRbNode *first = lower_bound(k);
    u32 n = 0;
    eng_distance(first, last, n);
    return n;
}

