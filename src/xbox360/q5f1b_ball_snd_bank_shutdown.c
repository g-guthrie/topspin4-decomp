/* Ball sounds: shut down the sound bank (Swing_DLL.xex 0x8887E8A0, 0x1b4 bytes).
 * Frees the entry table (+0x24), stops (slot 3) and deletes every item of the vector at +0x40 and empties it,
 * then releases the two linked players (+0x20, +0x1c; each is stopped through the other slot, as in the
 * original), the stream (+0x54, closed first) and the shared resource (+0x4c, reference counted), clears the
 * active byte (+8) and trims the +0x10 list.
 * Match (F1 2026-12-10, LTCG /Oc --auto-context): the stream test is signed (cmpwi), the resource is read
 * into a local (the other members are re-read from self). */
typedef unsigned char u8;
typedef unsigned short u16;
#ifdef _MSC_VER
#define Q5F1B_INL static __forceinline
#else
#define Q5F1B_INL static inline
#endif
typedef struct Q5f1bSbItem Q5f1bSbItem;
typedef struct Q5f1bSbItemVt {
    void (*destroy)(Q5f1bSbItem *self, int flags);
    void *slot1[2];
    void (*stop)(Q5f1bSbItem *self);
} Q5f1bSbItemVt;
struct Q5f1bSbItem { const Q5f1bSbItemVt *vt; u16 shared; short refs; };
typedef struct Q5f1bSbVec { Q5f1bSbItem **begin; Q5f1bSbItem **end; Q5f1bSbItem **cap; } Q5f1bSbVec;
typedef struct Q5f1bSbBank {
    char pad00[8];
    u8 active;
    char pad09[7];
    char list10[0xc];
    Q5f1bSbItem *player_a;
    Q5f1bSbItem *player_b;
    char table24[0x1c];
    Q5f1bSbVec items;
    Q5f1bSbItem *resource;
    char pad50[4];
    Q5f1bSbItem *stream;
} Q5f1bSbBank;

extern char *fn_88562DC0(char *dest, const char *src, unsigned n);
void ts4_free_all_entries_8887E110(void *table);
void fn_884E0388(Q5f1bSbItem *stream);
void ts4_vec204_move_tail_881B9148(void *p);

Q5F1B_INL Q5f1bSbItem **q5f1b_sb_copy(Q5f1bSbItem **first, Q5f1bSbItem **last, Q5f1bSbItem **dest)
{
    if (first == last) {
        return dest;
    } else {
        unsigned n = (unsigned)((char *)last - (char *)first);
        dest = (Q5f1bSbItem **)fn_88562DC0((char *)dest, (const char *)first, n);
        return (Q5f1bSbItem **)((char *)dest + n);
    }
}
Q5F1B_INL void q5f1b_sb_clear(Q5f1bSbVec *v) { v->end = q5f1b_sb_copy(v->end, v->end, v->begin); }

void ts4_ball_snd_bank_shutdown_8887E8A0(Q5f1bSbBank *self)
{
    Q5f1bSbItem **it;
    Q5f1bSbItem *res;
    ts4_free_all_entries_8887E110(self->table24);
    for (it = self->items.begin; it != self->items.end; it++) {
        (*it)->vt->stop(*it);
        if (*it != 0)
            (*it)->vt->destroy(*it, 1);
    }
    q5f1b_sb_clear(&self->items);
    if (self->player_b != 0) {
        self->player_a->vt->stop(self->player_a);
        if (self->player_b != 0)
            self->player_b->vt->destroy(self->player_b, 1);
        self->player_b = 0;
    }
    if (self->player_a != 0) {
        self->player_b->vt->stop(self->player_b);
        if (self->player_a != 0)
            self->player_a->vt->destroy(self->player_a, 1);
        self->player_a = 0;
    }
    if ((long)self->stream != 0) {
        fn_884E0388(self->stream);
        if (self->stream != 0)
            self->stream->vt->destroy(self->stream, 1);
        self->stream = 0;
    }
    res = self->resource;
    if (res != 0) {
        if (res->shared != 0) {
            if (--res->refs == 0)
                res->vt->destroy(res, 1);
        }
        self->resource = 0;
    }
    self->active = 0;
    ts4_vec204_move_tail_881B9148(self->list10);
}
