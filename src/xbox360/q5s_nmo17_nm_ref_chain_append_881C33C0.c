/* 0x881C33C0: append an item to a singly linked chain of counted references. The item's flag bit 0x04 at +0x6E8
 * is cleared first. The walk starts at +0x0C when that reference is set, else at +0x08, and follows the
 * reference at +0x18 of each node to the last empty one; ts4_counted_ptr_assign_881C38D0 stores the item there
 * (or into +0x0C when the starting chain is empty). The set-reference tests compare signed (cmpwi), which the
 * long-typed validity helper reproduces. LTCG route, /Oc. */
typedef struct Q5sNmo17QnItem {
    unsigned char pad00[0x6E8];
    unsigned char flags; /* +0x6E8 */
} Q5sNmo17QnItem;
typedef struct Q5sNmo17QnNode Q5sNmo17QnNode;
typedef struct Q5sNmo17QnRef { Q5sNmo17QnNode *p; } Q5sNmo17QnRef;
struct Q5sNmo17QnNode {
    unsigned char pad00[0x18];
    Q5sNmo17QnRef next; /* +0x18 */
};
typedef struct Q5sNmo17Queue {
    unsigned int f0, f4;
    Q5sNmo17QnRef head;  /* +0x08 */
    Q5sNmo17QnRef alt;   /* +0x0C */
} Q5sNmo17Queue;
void ts4_counted_ptr_assign_881C38D0(Q5sNmo17QnRef *dst, Q5sNmo17QnItem **src);
static __inline int q5s_nmo17_qn_valid(const Q5sNmo17QnRef *r) { return (long)r->p != 0; }
void ts4_ref_chain_append_881C33C0(Q5sNmo17Queue *q, Q5sNmo17QnItem **src)
{
    Q5sNmo17QnRef *pp;
    Q5sNmo17QnNode *n;
    (*src)->flags &= ~4;
    pp = q5s_nmo17_qn_valid(&q->alt) ? &q->alt : &q->head;
    n = pp->p;
    if (n) {
        pp = &n->next;
        while (q5s_nmo17_qn_valid(pp))
            pp = &pp->p->next;
        ts4_counted_ptr_assign_881C38D0(pp, src);
        return;
    }
    ts4_counted_ptr_assign_881C38D0(&q->alt, src);
}
