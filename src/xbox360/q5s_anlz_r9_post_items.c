/* q5s anlz: build a shared link for a pad record and post it with up to
 * four 8-byte items copied from a vector. */
typedef unsigned int u32;

typedef struct Q5sAnlzPost_Item { u32 a; u32 b; } Q5sAnlzPost_Item;
typedef struct Q5sAnlzPost_Vec { Q5sAnlzPost_Item *first; Q5sAnlzPost_Item *last; } Q5sAnlzPost_Vec;
typedef struct Q5sAnlzPost_Body {
    char pad[0x10];
    u32 count;
    Q5sAnlzPost_Item items[4];
    u32 tag;
} Q5sAnlzPost_Body;
typedef struct Q5sAnlzPost_Link { char pad[8]; Q5sAnlzPost_Body *body; } Q5sAnlzPost_Link;
typedef struct Q5sAnlzPost_Rec { char pad[0x10]; int id; } Q5sAnlzPost_Rec;
typedef struct Q5sAnlzPost_Engine { char pad[0x234]; void *pads; } Q5sAnlzPost_Engine;
typedef struct Q5sAnlzPost_Self { char pad[0x1c]; void *queue; } Q5sAnlzPost_Self;

extern Q5sAnlzPost_Engine *lbl_88D45B1C;
extern u32 lbl_88C6C1F4;
extern Q5sAnlzPost_Rec *ts4_pad_record_find_88614938(void *pads, u32 id);
extern Q5sAnlzPost_Link *ts4_make_shared_link_881B9B60(Q5sAnlzPost_Self *self, u32 kind, int id, u32 arg);
extern void ts4_loop_get_u32_off8_8861DDB0(void *queue, Q5sAnlzPost_Link *link);

void ts4_anlz_post_items_887ECCD8(Q5sAnlzPost_Self *self, u32 arg, u32 pad, Q5sAnlzPost_Vec *vec, u32 tag)
{
    Q5sAnlzPost_Rec *rec = ts4_pad_record_find_88614938(lbl_88D45B1C->pads, pad);
    Q5sAnlzPost_Link *link = ts4_make_shared_link_881B9B60(self, lbl_88C6C1F4, rec ? rec->id : -1, arg);
    Q5sAnlzPost_Body *body = link->body;
    Q5sAnlzPost_Item *it;
    u32 n = 0;
    for (it = vec->first; it != vec->last && n < 4; it++) {
        u32 i = n;
        Q5sAnlzPost_Item *d;
        n++;
        d = &body->items[i];
        d->a = it->a;
        d->b = it->b;
    }
    body->count = n;
    body->tag = tag;
    ts4_loop_get_u32_off8_8861DDB0(self->queue, link);
}
