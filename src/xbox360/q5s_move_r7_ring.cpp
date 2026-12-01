/*
 * Top Spin 4 (Swing_DLL.xex): move request ring (q5s round 7, subsystem move).
 * Plain route (tools/fn_check.py, base flags).
 */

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

/* 0x8867C1A0: move requests newest-first from src into self while the pair table knows them;
 * returns 1 when every one of src's requests moved. */
extern "C" unsigned char ts4_move_req_ring_take_8867C1A0(Ts4MoveReqRing *self, Ts4MoveReqRing *src)
{
    unsigned int last = src->head + src->count - 1;
    unsigned int n = src->count;
    unsigned int moved = 0;
    unsigned char ok = 0;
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
    if (n != 0 && moved == n)
        ok = 1;
    return ok;
}
