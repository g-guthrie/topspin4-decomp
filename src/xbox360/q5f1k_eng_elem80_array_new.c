/* Q5 F1k: array-new of 0x80-byte elements, 0x88270D28 (eng; Swing_DLL.xex, LTCG range).
 * Allocates n * 0x80 + 4 bytes from the heap lbl_88D45B38 (align 4, tag 2), stores the count cookie and runs the
 * element constructor over the array (inlined vector-constructor loop). An element is a head word, five 0x18-byte
 * records and a tail word; the constructor zeroes everything except word +0x10 of each record.
 * Store order: the first record's first word must be written by the element constructor itself (next to the head
 * store) and the rest of that record by a helper; with one helper for the whole first record the loop-carried
 * `stwu` of the head comes before `stw 8` (2 off). */
typedef struct Q5f1kSub18 { int a; int b; int c; int d; int extra; int e; } Q5f1kSub18;
typedef struct Q5f1kElem80 { int head; Q5f1kSub18 sub[5]; int tail; } Q5f1kElem80;
extern void *lbl_88D45B38;
extern void *ts4_node_dispatch_with_target_88613268(void *heap, int size, int align, int a, int b);
static void q5f1k_sub_init(Q5f1kSub18 *s) { s->a = 0; s->b = 0; s->c = 0; s->d = 0; s->e = 0; }
static void q5f1k_sub_rest(Q5f1kSub18 *s) { s->b = 0; s->c = 0; s->d = 0; s->e = 0; }
static void *q5f1k_elem_init(void *v)
{
    Q5f1kElem80 *q = (Q5f1kElem80 *)v;
    q->head = 0;
    q->sub[0].a = 0;
    q5f1k_sub_rest(&q->sub[0]);
    q5f1k_sub_init(&q->sub[1]); q5f1k_sub_init(&q->sub[2]); q5f1k_sub_init(&q->sub[3]); q5f1k_sub_init(&q->sub[4]);
    q->tail = 0;
    return q;
}
static void q5f1k_vec_ctor(void *ptr, unsigned int size, int count, void *(*ctor)(void *))
{
    while (--count >= 0) { ctor(ptr); ptr = (char *)ptr + size; }
}
Q5f1kElem80 *ts4_elem80_array_new_88270D28(int n)
{
    int *p = (int *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, n * 0x80 + 4, 4, 0, 2);
    if (p) {
        *p = n;
        q5f1k_vec_ctor(p + 1, sizeof(Q5f1kElem80), n, q5f1k_elem_init);
        return (Q5f1kElem80 *)(p + 1);
    }
    return 0;
}
