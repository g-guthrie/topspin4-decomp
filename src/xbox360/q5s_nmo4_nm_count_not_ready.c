/* Swing_DLL.xex 0x8837AA88: returns how many items of the list are not ready (ts4_get_ready_flag_883332F0),
 * counting skipped items as not ready. Byte-offset item counter inside the count guard; the item array base goes
 * through an address-taken local copy, which gives the target's base-first lwzx (nmo4 2026-12-02). */
typedef struct Q5sNotReady_Item Q5sNotReady_Item;
extern void ts4_get_ready_flag_883332F0(Q5sNotReady_Item *it, unsigned char *ready);
typedef struct Q5sNotReady_List {
    char pad_00[8];
    int count;                      /* +0x08 */
    Q5sNotReady_Item **items;       /* +0x0C */
    unsigned char skip[1];          /* +0x10 per-item skip flags */
} Q5sNotReady_List;

int ts4_count_not_ready_8837AA88(void *self, Q5sNotReady_List *l)
{
    int ready = 0, i = 0;
    (void)self;
    if (l->count > 0) {
        unsigned off = 0;
        do {
            unsigned char r;
            char *items;
            char **pitems = &items;
            *pitems = (char *)l->items;
            ts4_get_ready_flag_883332F0(*(Q5sNotReady_Item **)(items + off), &r);
            if (!l->skip[i] && r)
                ready++;
            i++;
            off += 4;
        } while (i < l->count);
    }
    return l->count - ready;
}
