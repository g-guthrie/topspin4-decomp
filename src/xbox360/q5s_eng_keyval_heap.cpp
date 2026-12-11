/* 0x88269310: std::_Adjust_heap over 8-byte {u32 key; u32 val} pairs ordered by unsigned key: sift the hole down to
 * the leaves along the larger child, then push value back up toward top. value travels by value in one GPR. */
typedef unsigned int u32;

struct EngKeyVal {
    u32 key;
    u32 val;
};

static inline bool operator<(const EngKeyVal &a, const EngKeyVal &b) { return a.key < b.key; }

static inline void eng_keyval_push_heap(EngKeyVal *first, int hole, int top, EngKeyVal value)
{
    for (int parent = (hole - 1) / 2; hole > top && first[parent] < value; parent = (hole - 1) / 2) {
        first[hole] = first[parent];
        hole = parent;
    }
    first[hole] = value;
}

extern "C" void ts4_keyval_adjust_heap_88269310(EngKeyVal *first, int hole, int bottom, EngKeyVal value)
{
    int top = hole;
    int child = 2 * hole + 2;
    for (; child < bottom; child = 2 * child + 2) {
        if (first[child] < first[child - 1]) --child;
        first[hole] = first[child];
        hole = child;
    }
    if (child == bottom) {
        first[hole] = first[child - 1];
        hole = child - 1;
    }
    eng_keyval_push_heap(first, hole, top, value);
}
