/* nearmiss: 22-24 off; blocker: in the three later item loops the target keeps the walk pointer in the begin register and the u8 hit flag in r10 (and adds hdr,off for loops 3/4); source order, int* rel form, block-scoped loop vars, a function-scope flag, an inline is_lookup helper, C++ and perm_auto (2 x 600 s, best 22: only the zero-init scheduling) do not move it. Plain route, fn_check.py SRC ts4_world_count_item_tags_888CF860=0x888CF860 */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sWorldTagCnt_Item {
    u8 pad_00[0x38];
    u32 type;       /* +0x38 */
    u8 pad_3c[0x1C];
    u32 tag;        /* +0x58 */
    u8 pad_5c[0x34];
} Q5sWorldTagCnt_Item; /* 0x90 */
typedef struct Q5sWorldTagCnt_List {
    int off;        /* +0x00 */
    int count;      /* +0x04 */
} Q5sWorldTagCnt_List;
typedef struct Q5sWorldTagCnt_Data {
    u8 pad_00[5];
    u8 a_all_set;   /* +0x05 */
    u8 pad_06;
    u8 b_all_set;   /* +0x07 */
    int a_count;    /* +0x08 */
    int a_set;      /* +0x0C */
    int set_1;      /* +0x10 */
    int set_2;      /* +0x14 */
    int set_3;      /* +0x18 */
    int b_count;    /* +0x1C */
    int b_set;      /* +0x20 */
    u8 all_1;       /* +0x24 */
    u8 all_2;       /* +0x25 */
    u8 all_3;       /* +0x26 */
    u8 pad_27[0x39];
    Q5sWorldTagCnt_List items; /* +0x60 */
} Q5sWorldTagCnt_Data;
typedef struct Q5sWorldTagCnt_Self {
    u8 pad_00[0x1C];
    Q5sWorldTagCnt_Data *data; /* +0x1C */
} Q5sWorldTagCnt_Self;

#define Q5S_TAGCNT_BEGIN(l) ((l)->off != -1 ? (Q5sWorldTagCnt_Item *)((char *)(l) + (l)->off) : 0)

void ts4_world_count_item_tags_888CF860(Q5sWorldTagCnt_Self *self)
{
    Q5sWorldTagCnt_Data *d = self->data;
    Q5sWorldTagCnt_List *l;
    Q5sWorldTagCnt_Item *it;
    Q5sWorldTagCnt_Item *end;
    int a_count;
    int a_set;
    int b_count;
    int b_set;
    int set_1;
    int n_1;
    int set_2;
    int n_2;
    int set_3;
    int n_3;

    l = &d->items;
    it = 0;
    if (d->items.off != -1)
        it = (Q5sWorldTagCnt_Item *)((char *)l + d->items.off);
    end = 0;
    if (l->off != -1)
        end = (Q5sWorldTagCnt_Item *)((char *)l + l->off + l->count * sizeof(Q5sWorldTagCnt_Item));
    a_count = 0;
    a_set = 0;
    b_count = 0;
    b_set = 0;
    n_1 = 0;
    n_2 = 0;
    set_1 = 0;
    set_2 = 0;
    n_3 = 0;
    set_3 = 0;
    for (; it != end; it++) {
        u8 is_set = it->tag == 0xA0BDE62E;
        if (it->type == 0x51B85A57) {
            a_count++;
            if (is_set == 1)
                a_set++;
        } else if (it->type == 0x45F80A27) {
            b_count++;
            if (is_set == 1)
                b_set++;
        }
    }
    d->a_all_set = a_count == a_set;
    if (b_count == b_set) {
        self->data->b_all_set = 1;
        l = &self->data->items;
        it = 0;
        if (l->off != -1)
            it = (Q5sWorldTagCnt_Item *)((char *)l + l->off);
        for (; it != end; it++) {
            u8 hit = 0;
            if (it->type == 0xE60854B7 || it->type == 0x849DF282 || it->type == 0xD5BF28E4)
                hit = 1;
            if (hit && it->tag == 0xED7ECDA7)
                it->tag = 0x3B16E1B5;
        }
    } else {
        self->data->b_all_set = 0;
        l = &self->data->items;
        it = 0;
        if (l->off != -1)
            it = (Q5sWorldTagCnt_Item *)((char *)l + l->off);
        for (; it != end; it++) {
            u8 hit = 0;
            if (it->type == 0xE60854B7 || it->type == 0x849DF282 || it->type == 0xD5BF28E4)
                hit = 1;
            if (hit)
                it->tag = 0xED7ECDA7;
        }
    }
    l = &self->data->items;
    it = 0;
    if (l->off != -1)
        it = (Q5sWorldTagCnt_Item *)((char *)l + l->off);
    for (; it != end; it++) {
        u8 is_set = it->tag == 0xA0BDE62E;
        if (it->type == 0x48B79674)
            continue;
        if (it->type == 0xE60854B7) {
            n_1++;
            if (is_set == 1)
                set_1++;
        } else if (it->type == 0x849DF282) {
            n_2++;
            if (is_set == 1)
                set_2++;
        } else if (it->type == 0xD5BF28E4) {
            n_3++;
            if (is_set == 1)
                set_3++;
        }
    }
    self->data->b_count = b_count;
    self->data->b_set = b_set;
    self->data->a_count = a_count;
    self->data->a_set = a_set;
    self->data->set_1 = set_1;
    self->data->set_2 = set_2;
    self->data->set_3 = set_3;
    self->data->all_1 = set_1 == n_1;
    self->data->all_2 = set_2 == n_2;
    self->data->all_3 = set_3 == n_3;
}
