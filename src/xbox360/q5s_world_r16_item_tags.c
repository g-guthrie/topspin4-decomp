/* 0x888CF650: copy the config mode byte to the owner data, then tag every 0x90-byte item of the
 * owner's self-relative item list by type: two counted types get 0xA0BDE62E below their per-type
 * limit, 0x3B16E1B5 at it and 0xED7ECDA7 past it (limits forced to 0 by reset); three lookup types
 * take a tag from the config entry with the same id (kind 0..3); everything else gets 0xED7ECDA7.
 * Plain route. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sWorldTagAs_Entry {
    u8 id;          /* +0x00 */
    u8 kind;        /* +0x01 */
    u8 pad_02[2];
} Q5sWorldTagAs_Entry;
typedef struct Q5sWorldTagAs_Cfg {
    int entries;    /* +0x00 self-relative offset */
    int count;      /* +0x04 */
    u8 pad_08[4];
    u8 limit_b;     /* +0x0C */
    u8 limit_a;     /* +0x0D */
    u8 pad_0e;
    u8 mode;        /* +0x0F */
} Q5sWorldTagAs_Cfg;
typedef struct Q5sWorldTagAs_Item {
    u8 pad_00[0x30];
    int id;         /* +0x30 */
    u8 pad_34[4];
    u32 type;       /* +0x38 */
    u8 pad_3c[0x1C];
    u32 tag;        /* +0x58 */
    u8 pad_5c[0x34];
} Q5sWorldTagAs_Item; /* 0x90 */
typedef struct Q5sWorldTagAs_List {
    int off;        /* +0x00 */
    int count;      /* +0x04 */
} Q5sWorldTagAs_List;
typedef struct Q5sWorldTagAs_Data {
    u8 pad_00[4];
    u8 mode;        /* +0x04 */
    u8 pad_05[0x5B];
    Q5sWorldTagAs_List items; /* +0x60 */
} Q5sWorldTagAs_Data;
typedef struct Q5sWorldTagAs_Self {
    u8 pad_00[0x1C];
    Q5sWorldTagAs_Data *data; /* +0x1C */
} Q5sWorldTagAs_Self;

#define Q5S_TAGAS_ENTRIES(c) ((Q5sWorldTagAs_Entry *)((char *)(c) + (c)->entries))

void ts4_world_assign_item_tags_888CF650(Q5sWorldTagAs_Self *self, Q5sWorldTagAs_Cfg *cfg, u8 reset)
{
    Q5sWorldTagAs_Item *it;
    Q5sWorldTagAs_Item *end;
    Q5sWorldTagAs_List *l;
    u32 lim_a;
    u32 lim_b;
    u32 n_a;
    u32 n_b;

    self->data->mode = cfg->mode;
    l = &self->data->items;
    it = 0;
    if (l->off != -1)
        it = (Q5sWorldTagAs_Item *)((char *)l + l->off);
    l = &self->data->items;
    end = 0;
    if (l->off != -1)
        end = (Q5sWorldTagAs_Item *)((char *)l + l->off + l->count * sizeof(Q5sWorldTagAs_Item));
    lim_b = cfg->limit_b;
    lim_a = cfg->limit_a;
    n_a = 0;
    n_b = 0;
    if (reset) {
        lim_b = 0;
        lim_a = 0;
    }
    for (; it != end; it++) {
        u32 type = it->type;
        if (type == 0x45F80A27) {
            if (n_a < lim_a)
                it->tag = 0xA0BDE62E;
            else if (n_a == lim_a)
                it->tag = 0x3B16E1B5;
            else
                it->tag = 0xED7ECDA7;
            n_a++;
        } else if (type == 0x51B85A57) {
            if (n_b < lim_b)
                it->tag = 0xA0BDE62E;
            else if (n_b == lim_b)
                it->tag = 0x3B16E1B5;
            else
                it->tag = 0xED7ECDA7;
            n_b++;
        } else if (!reset && (type == 0x849DF282 || type == 0xE60854B7 || type == 0xD5BF28E4)) {
            int i;
            for (i = 0; i < cfg->count; i++) {
                if (Q5S_TAGAS_ENTRIES(cfg)[i].id == it->id) {
                    switch (Q5S_TAGAS_ENTRIES(cfg)[i].kind) {
                    case 0: it->tag = 0xED7ECDA7; break;
                    case 1: it->tag = 0x3B16E1B5; break;
                    case 2: it->tag = 0x9927A641; break;
                    case 3: it->tag = 0xA0BDE62E; break;
                    }
                    break;
                }
            }
        } else {
            it->tag = 0xED7ECDA7;
        }
    }
}
