/* nearmiss: 10 off (perm best 10, plain + targeted); only r10/r11 are swapped between the count
 * temp and the outer `ok` (target: count r10, ok r11, add r10,r18,r10). The inlined take must return
 * the condition directly (an `ok` local or the LTCG-inlined ts4_move_req_ring_take_8867C1A0 keeps an
 * extra `mr r19,r22`: 118 off). Declaration order, loop form, locals for count/first/last, bool: no change. */
/* Swing_DLL.xex 0x88691548 (move): drain the ten-slot ring of request rings into one request ring.
 * Walks the slots from the second newest down to the oldest; each slot's requests move newest-first
 * into dst while the pair table knows them (the inlined body of ts4_move_req_ring_take_8867C1A0,
 * src/xbox360/q5s_move_r7_ring.cpp). Stops at the first slot that did not move completely.
 * Plain route. Name kept as fn_: ga3_ring_process_last_88691758 calls it. */

/* Flag pair with a user copy (makes the request's assignment memberwise). */
struct Ts4MoveReqFlags {
    unsigned char b2c;
    unsigned char live;
    Ts4MoveReqFlags &operator=(const Ts4MoveReqFlags &o) { b2c = o.b2c; live = o.live; return *this; }
};

/* One queued request (0x30 bytes). */
struct Ts4MoveReq {
    unsigned int key_a;                          /* +0x00 */
    unsigned int key_b;                          /* +0x04 */
    unsigned int w08;                            /* +0x08 */
    unsigned int w0c;                            /* +0x0C */
    int owner_slot;                              /* +0x10 Ts4MoveReq ** back pointer, re-pointed on move */
    unsigned int w14;                            /* +0x14 */
    float f18;                                   /* +0x18 */
    float f1c;                                   /* +0x1C */
    unsigned int w20;                            /* +0x20 */
    unsigned short h24;                          /* +0x24 */
    unsigned short h26;                          /* +0x26 */
    unsigned short h28;                          /* +0x28 */
    unsigned short h2a;                          /* +0x2A */
    Ts4MoveReqFlags flags;                       /* +0x2C; .live (+0x2D) cleared in the source slot */
};

struct Ts4MoveReqCtx {
    char pad_00[0x60];
    void *pairs;                                 /* +0x60 */
};

/* Ring of 20 requests: head index, count, entries at +0x5C. */
struct Ts4MoveReqRing {
    char pad_00[0x10];
    int head;                                    /* +0x10 */
    unsigned int count;                          /* +0x14 */
    Ts4MoveReqCtx *ctx;                          /* +0x18 */
    char pad_1c[0x4];
    int tag;                                     /* +0x20 */
    char pad_24[0x38];
    Ts4MoveReq reqs[20];                         /* +0x5C */
};

extern "C" unsigned char ts4_has_pair_886C7F10(void *self, int unused, unsigned int *k1, unsigned int *k2);

static inline unsigned char ts4_move_req_ring_take(Ts4MoveReqRing *self, Ts4MoveReqRing *src)
{
    unsigned int last = src->head + src->count - 1;
    unsigned int n = src->count;
    unsigned int moved = 0;
    for (unsigned int i = 0; i < n; i++) {
        Ts4MoveReq *s = &src->reqs[(last - i + 20) % 20];
        Ts4MoveReq *d;
        if (!ts4_has_pair_886C7F10(self->ctx->pairs, self->tag, &s->key_a, &s->key_b))
            break;
        moved++;
        self->head = (self->head + 19) % 20;
        d = &self->reqs[self->head];
        *d = *s;
        *(Ts4MoveReq **)(long)d->owner_slot = d;
        self->count++;
        s->flags.live = 0;
        src->count--;
    }
    return n != 0 && moved == n;
}

/* Ring of 10 request rings (stride 0x41C, base +0x34); first/count at +8/+0xC. */
struct Ts4MoveSlotRing {
    int unk_00[2];
    unsigned int first;                          /* +0x08 */
    int count;                                   /* +0x0C */
    char pad_10[0x24];
    Ts4MoveReqRing slots[10];                    /* +0x34 */
};

/* Swing_DLL.xex 0x88691548 */
extern "C" void fn_88691548(Ts4MoveSlotRing *self, Ts4MoveReqRing *dst)
{
    unsigned char ok = 1;
    if (self->count > 1) {
        unsigned int first = self->first;
        for (unsigned int i = self->count + first - 2; first <= i; i--) {
            if (!ok)
                break;
            ok = ts4_move_req_ring_take(dst, &self->slots[i % 10]);
        }
    }
}
