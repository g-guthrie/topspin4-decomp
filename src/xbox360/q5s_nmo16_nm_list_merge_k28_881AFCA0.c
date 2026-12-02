/* 0x881AFCA0 std::list merge (no size field, inline _Splice) whose order is the signed key at node+0x28 with the
 * signed key at node+0x1C as tie-break: a node of the right list is spliced before the current node of this list
 * when it orders strictly before it. Leaf; same shape as the matched 881AFD98/881AFE60 merges (single int keys).
 * The comparator loads the right-hand key first into a local so the cmpw operand order and the two separately
 * materialized signed less-than results come out as in the target.
 * Route: LTCG, /Oc, no context (nmo16). */
typedef struct Q5sNmo16LNode {
    struct Q5sNmo16LNode *next; /* +0x00 */
    struct Q5sNmo16LNode *prev; /* +0x04 */
    int pad[5];
    int k1c;                    /* +0x1C */
    int pad2[2];
    int k28;                    /* +0x28 */
} Q5sNmo16LNode;
typedef struct Q5sNmo16List { Q5sNmo16LNode *head; } Q5sNmo16List;

static __inline unsigned char q5s_nmo16_lnode_less(const Q5sNmo16LNode *a, const Q5sNmo16LNode *b)
{
    int kb = b->k28;
    int ka = a->k28;
    return ka == kb ? a->k1c < b->k1c : ka < kb;
}

static __inline void q5s_nmo16_list_splice(Q5sNmo16LNode *where, Q5sNmo16LNode *first, Q5sNmo16LNode *last)
{
    if (where != last) {
        Q5sNmo16LNode *p;
        last->prev->next = where;
        first->prev->next = last;
        where->prev->next = first;
        p = where->prev;
        where->prev = last->prev;
        last->prev = first->prev;
        first->prev = p;
    }
}

void ts4_list_merge_k28_881AFCA0(Q5sNmo16List *self, Q5sNmo16List *right)
{
    Q5sNmo16LNode *last1 = self->head, *last2 = right->head;
    Q5sNmo16LNode *first1 = last1->next, *first2 = last2->next;
    while (first1 != last1 && first2 != last2) {
        if (q5s_nmo16_lnode_less(first2, first1)) {
            Q5sNmo16LNode *mid = first2->next;
            q5s_nmo16_list_splice(first1, first2, mid);
            first2 = mid;
        } else
            first1 = first1->next;
    }
    if (first2 != last2) q5s_nmo16_list_splice(last1, first2, last2);
}
