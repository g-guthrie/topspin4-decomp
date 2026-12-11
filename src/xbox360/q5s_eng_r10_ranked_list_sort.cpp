/* eng r10: 0x881EE620 insertion sort of an intrusive doubly linked list by rank, walking from the tail. */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5sEngRlItem;
struct Q5sEngRlNode {
    Q5sEngRlNode *prev;     /* +0x00 */
    Q5sEngRlNode *next;     /* +0x04 */
    Q5sEngRlItem *item;     /* +0x08 */
};
struct Q5sEngRlOwner {
    u8 pad[0x14];
    Q5sEngRlNode *tail;     /* +0x14 */
    Q5sEngRlNode *head;     /* +0x18 */
    u32 count;              /* +0x1c */
};
extern "C" bool ts4_rank_less_881E79D8(const Q5sEngRlItem *a, const Q5sEngRlItem *b);

extern "C" void ts4_ranked_list_sort_881EE620(Q5sEngRlOwner *self)
{
    if (self->count > 1) {
        Q5sEngRlNode *node = self->tail->prev;
        while (node) {
            Q5sEngRlNode *pos = node;
            Q5sEngRlNode **link = &node->next;
            Q5sEngRlNode *prev;
            while (*link && ts4_rank_less_881E79D8(node->item, (*link)->item)) {
                pos = *link;
                link = &pos->next;
            }
            prev = node->prev;
            if (node != pos) {
                if (node == self->head)
                    self->head = node->next;
                else
                    prev->next = node->next;
                node->next->prev = node->prev;
                if (*link)
                    (*link)->prev = node;
                else
                    self->tail = node;
                {
                    Q5sEngRlNode *after = *link;
                    node->prev = pos;
                    node->next = after;
                    *link = node;
                }
            }
            node = prev;
        }
    }
}
