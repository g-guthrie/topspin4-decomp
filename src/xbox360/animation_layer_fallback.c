typedef struct { char pad[12]; unsigned short id; } Clip;
typedef struct { char pad[8]; Clip *clip; } Link;
typedef struct {
    char pad[4];
    Link *link;
    char pad8[0x24-8];
    float time;
    char pad28[0x6c-0x28];
    unsigned slot;
} Layer;
typedef struct { Layer **begin, **end; } List;
typedef struct { char pad[0x18]; float limit; char pad1c[0x40]; List layers; } Host;
typedef struct { char pad[0x2c]; Host *host; char pad30[12]; unsigned slots[3]; } Queue;
void ts4_u32_vec_push_back_881898E8(void *, unsigned *);
void ts4_r2_swing_ring_release_entry_886DC9C0(Host *, Layer *);
void fn_886DF020(Host *, unsigned);
void fn_886CD668(Queue *, void *, void *, unsigned, void *, void *, unsigned);

static __forceinline int empty(List *l) { return l->begin == l->end; }
static __forceinline int count(List *l) { return l->end - l->begin; }
static __forceinline void pop(List *l) { --l->end; }
static __forceinline Layer *back(List *l) { return l->end[-1]; }
static __forceinline void remove_last(Host *h)
{
    ts4_r2_swing_ring_release_entry_886DC9C0(h, back(&h->layers));
    pop(&h->layers);
}

/* Both animation writers use this fallback. Save the slot of each
 * removable layer before releasing it, then start the new record. */
void fn_886E0328(Queue *q, void *out, void *kind, unsigned index,
                 void *field14, void *field18, unsigned value)
{
    List *list = &q->host->layers;
    if (!empty(list)) {
        int i;
        for (i = count(&q->host->layers) - 1; i >= 0; --i) {
            Host *host = q->host;
            Layer *item = host->layers.begin[i];
            unsigned char stop = item->time <= host->limit;
            unsigned slot;
            if (stop || item->link->clip->id != 0xffff)
                break;
            slot = item->slot;
            ts4_u32_vec_push_back_881898E8(q->slots, &slot);
            remove_last(q->host);
        }
    }
    fn_886DF020(q->host, value);
    fn_886CD668(q, out, kind, index, field14, field18, 0);
}
