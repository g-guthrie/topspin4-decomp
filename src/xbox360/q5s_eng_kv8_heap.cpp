/* q5s_eng_kv8_heap.cpp -- STLport make_heap over 8-byte {key, value} records ordered by unsigned key */
typedef unsigned int u32;

struct EngKv8 {
    u32 key;   /* +0x0 */
    u32 val;   /* +0x4 */
};

static inline bool eng_kv8_less(const EngKv8 &a, const EngKv8 &b) { return a.key < b.key; }

static inline void eng_kv8_push_heap(EngKv8 *first, int hole, int top, EngKv8 value)
{
    int parent = (hole - 1) / 2;
    while (hole > top && eng_kv8_less(first[parent], value)) {
        first[hole] = first[parent];
        hole = parent;
        parent = (hole - 1) / 2;
    }
    first[hole] = value;
}

static inline void eng_kv8_adjust_heap(EngKv8 *first, int hole, int len, EngKv8 value)
{
    int top = hole;
    int second = 2 * hole + 2;
    while (second < len) {
        if (eng_kv8_less(first[second], first[second - 1]))
            second--;
        first[hole] = first[second];
        hole = second;
        second = 2 * (second + 1);
    }
    if (second == len) {
        first[hole] = first[second - 1];
        hole = second - 1;
    }
    eng_kv8_push_heap(first, hole, top, value);
}

/* 0x882691C8: heapify [first, last); the caller has already rejected ranges shorter than 2 */
extern "C" void ts4_kv8_make_heap_882691C8(EngKv8 *first, EngKv8 *last)
{
    int len = last - first;
    int parent = (len - 2) / 2;
    for (;;) {
        eng_kv8_adjust_heap(first, parent, len, first[parent]);
        if (parent == 0)
            return;
        parent--;
    }
}
