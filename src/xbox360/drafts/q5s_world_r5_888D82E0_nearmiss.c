/* nearmiss: 34 off at 0x888D82E0; target leaf saves r30/r31 and duplicates the epilogue per return path, ours stays a frameless leaf */
typedef unsigned int u32; typedef unsigned short u16;
typedef struct E { u32 key; u16 val; } E;
typedef struct A { int off; int count; } A;
short f(A *a, const u32 *key, short def)
{
    short r = def;
    int lo = 0, hi = a->count - 1;
    while (lo <= hi) {
        u32 k = *key;
        int mid = (hi + lo) / 2;
        E *e = (E *)((char *)a + (mid * 8 + a->off));
        if (e->key == k) { r = (short)(r - e->val); break; }
        if (e->key < k) lo = mid + 1; else hi = mid - 1;
    }
    return r;
}
