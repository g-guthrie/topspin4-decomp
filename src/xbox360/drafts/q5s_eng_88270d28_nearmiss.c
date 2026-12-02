/* nmo4 2026-12-02: still 2 off (LTCG /Oc + pp1). The head is the loop-carried stwu 0x80(r9); tried pointer-to-field head / sub.a / sub.b stores (lever N), memcpy head before or after sub[0] (lever D: 2 / 5), head through the void* argument, head store after sub[0] via pointer (5): no change. */
/* nearmiss: 2 off (fn_check_ltcg /Oc, pp1_pool_primer context); concrete blocker: store scheduling of head vs sub[0].a
 * (the target stores sub[0].a before head); member-helper and statement-order variants and tools/perm_auto.py -j 1 found nothing. */
typedef struct Ts4Sub18 { int a; int b; int c; int d; int extra; int e; } Ts4Sub18;
typedef struct Ts4Elem80 { int head; Ts4Sub18 sub[5]; int tail; } Ts4Elem80;
extern void *lbl_88D45B38;
extern void *ts4_node_dispatch_with_target_88613268(void *heap, int size, int align, int a, int b);
static void sub_init(Ts4Sub18 *s) { s->a = 0; s->b = 0; s->c = 0; s->d = 0; s->e = 0; }
static void *elem_init(void *v)
{
    Ts4Elem80 *q = (Ts4Elem80 *)v;
    q->head = 0;
    sub_init(&q->sub[0]); sub_init(&q->sub[1]); sub_init(&q->sub[2]); sub_init(&q->sub[3]); sub_init(&q->sub[4]);
    q->tail = 0;
    return q;
}
static void vec_ctor(void *ptr, unsigned int size, int count, void *(*ctor)(void *))
{
    while (--count >= 0) { ctor(ptr); ptr = (char *)ptr + size; }
}
Ts4Elem80 *ts4_new80(int n)
{
    int *p = (int *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, n * 0x80 + 4, 4, 0, 2);
    if (p) { *p = n; vec_ctor(p + 1, sizeof(Ts4Elem80), n, elem_init); return (Ts4Elem80 *)(p + 1); } return 0;
}
