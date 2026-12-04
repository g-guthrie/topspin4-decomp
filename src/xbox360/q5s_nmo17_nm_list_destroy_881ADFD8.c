/* 0x881ADFD8: destroy a circular doubly linked list with a heap-allocated sentinel: free every node through the
 * engine heap (owner lookup in lbl_88D45B38, else CRT free), re-link the sentinel, then destroy the sentinel.
 * Same inlined clear body as ts4_clear_intrusive_list (q5s_cont_heapfree.c). LTCG route, /Oc. */
typedef struct Q5sNmo17LdHeap {
    char pad[0x24];
    void *f24; /* +0x24 default owner */
} Q5sNmo17LdHeap;
extern Q5sNmo17LdHeap *lbl_88D45B38;
extern void *ts4_find_range_owner_8860D360(Q5sNmo17LdHeap *heap, void *p);
extern void ts4_node_visit_8860DBC8(void *owner, void *p);
extern void fn_885651F8(void *p);
typedef struct Q5sNmo17LdNode {
    struct Q5sNmo17LdNode *next;
    struct Q5sNmo17LdNode *prev;
} Q5sNmo17LdNode;
typedef struct Q5sNmo17LdList {
    Q5sNmo17LdNode *head;
} Q5sNmo17LdList;
extern void ts4_destroy_owned_object(void *p);

void ts4_list_destroy_881ADFD8(Q5sNmo17LdList *l)
{
    Q5sNmo17LdNode *n = l->head->next;
    if (n != l->head) {
        Q5sNmo17LdHeap *h = lbl_88D45B38;
        do {
            Q5sNmo17LdNode *cur = n;
            n = n->next;
            if (h) {
                void *r = ts4_find_range_owner_8860D360(h, cur);
                if (r) { ts4_node_visit_8860DBC8(r, cur); h = lbl_88D45B38; }
                else { ts4_node_visit_8860DBC8(h->f24, cur); h = lbl_88D45B38; }
            } else {
                fn_885651F8(cur);
            }
        } while (n != l->head);
    }
    l->head->next = l->head;
    l->head->prev = l->head;
    ts4_destroy_owned_object(l->head);
}
