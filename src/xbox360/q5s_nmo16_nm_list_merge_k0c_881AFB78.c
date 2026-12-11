/* 0x881AFB78 std::list merge (no size field, inline _Splice) ordered descending by four keys: the signed int at
 * node+0x0C, then the unsigned byte at node+0x18, then the signed ints at node+0x10 and node+0x14. A right-list node
 * is spliced before the current node when it orders strictly before it. Leaf; sibling of 881AFCA0 (nmo16).
 * The first key is read into locals (right-hand node first) to reproduce the target's load and cmpw order.
 * Route: LTCG, /Oc, no context (nmo16). */
typedef struct Q5sNmo16K0cNode {
    struct Q5sNmo16K0cNode *next; /* +0x00 */
    struct Q5sNmo16K0cNode *prev; /* +0x04 */
    int pad[1];
    int k0c, k10, k14;          /* +0x0C, +0x10, +0x14 */
    unsigned char b18;          /* +0x18 */
} Q5sNmo16K0cNode;
typedef struct Q5sNmo16K0cList { Q5sNmo16K0cNode *head; } Q5sNmo16K0cList;

static __inline unsigned char q5s_nmo16_k0c_less(const Q5sNmo16K0cNode *a, const Q5sNmo16K0cNode *b)
{
    int kb = b->k0c;
    int ka = a->k0c;
    return ka == kb ? (a->b18 == b->b18 ? (a->k10 == b->k10 ? a->k14 > b->k14 : a->k10 > b->k10) : a->b18 > b->b18)
                    : ka > kb;
}

static __inline void q5s_nmo16_k0c_splice(Q5sNmo16K0cNode *where, Q5sNmo16K0cNode *first, Q5sNmo16K0cNode *last)
{
    if (where != last) {
        Q5sNmo16K0cNode *p;
        last->prev->next = where;
        first->prev->next = last;
        where->prev->next = first;
        p = where->prev;
        where->prev = last->prev;
        last->prev = first->prev;
        first->prev = p;
    }
}

void ts4_list_merge_k0c_881AFB78(Q5sNmo16K0cList *self, Q5sNmo16K0cList *right)
{
    Q5sNmo16K0cNode *last1 = self->head, *last2 = right->head;
    Q5sNmo16K0cNode *first1 = last1->next, *first2 = last2->next;
    while (first1 != last1 && first2 != last2) {
        if (q5s_nmo16_k0c_less(first2, first1)) {
            Q5sNmo16K0cNode *mid = first2->next;
            q5s_nmo16_k0c_splice(first1, first2, mid);
            first2 = mid;
        } else
            first1 = first1->next;
    }
    if (first2 != last2) q5s_nmo16_k0c_splice(last1, first2, last2);
}
