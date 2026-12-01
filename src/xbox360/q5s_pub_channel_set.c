/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): publisher channel-set destructor (q5s pub).
 * Route: LTCG (/Oc). Spec: work/specs/Q5S/q5s_pub_channel_set.json.
 * The heap-return body of ts4_destroy_owned_object is inlined once per channel (buf0c); the other frees stay calls.
 */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sPubHeap { u8 pad[0x24]; void *fallback; } Q5sPubHeap;
extern Q5sPubHeap *lbl_88D45B38;
extern void *ts4_find_range_owner_8860D360(void *heap, void *p);
extern void ts4_node_visit_8860DBC8(void *a, void *p);
extern void fn_885651F8(void *p);
extern void ts4_destroy_owned_object(void *p);

/* 0x3c-byte publisher channel: a 16-byte-element range at +0, two owned buffers at +0xc and +0x18. */
typedef struct Q5sPubChannel {
    void *begin;      /* +0x00 */
    void *end;        /* +0x04 */
    u32 f08;
    void *buf0c;      /* +0x0c */
    u32 f10, f14;
    void *buf18;      /* +0x18 */
    u8 pad1c[0x3c - 0x1c];
} Q5sPubChannel;

typedef struct Q5sPubChannelSet {
    const void *vt;               /* +0x00 */
    u8 pad04[0x1c - 0x04];
    Q5sPubChannel channels[4];    /* +0x1c */
} Q5sPubChannelSet;

extern const char lbl_880DBD08[];
extern void ts4_reset_obj_888F4E70(Q5sPubChannel *c);
extern void ts4_destroy_ent16_range_881816D8(void *first, void *last);
extern void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *self);

/* The heap-return helper (ts4_destroy_owned_object's body), inlined at one call site. */
static __inline void q5s_pub_free(void *p)
{
    if (p) {
        Q5sPubHeap *h = lbl_88D45B38;
        if (h) {
            void *r = ts4_find_range_owner_8860D360(h, p);
            if (r) ts4_node_visit_8860DBC8(r, p); else ts4_node_visit_8860DBC8(h->fallback, p);
        } else {
            fn_885651F8(p);
        }
    }
}

static __inline void q5s_pub_channel_dtor(Q5sPubChannel *c)
{
    ts4_reset_obj_888F4E70(c);
    if (c->buf18)
        ts4_destroy_owned_object(c->buf18);
    q5s_pub_free(c->buf0c);
    ts4_destroy_ent16_range_881816D8(c->begin, c->end);
    if (c->begin)
        ts4_destroy_owned_object(c->begin);
}

/* Swing_DLL.xex 0x888FD860: channel-set destructor; reset the four channels, destroy them in reverse order,
 * then run the base destructor. */
void ts4_pub_channel_set_dtor_888FD860(Q5sPubChannelSet *s)
{
    Q5sPubChannel *c;
    int n;
    s->vt = lbl_880DBD08;
    ts4_reset_obj_888F4E70(&s->channels[0]);
    ts4_reset_obj_888F4E70(&s->channels[1]);
    ts4_reset_obj_888F4E70(&s->channels[2]);
    ts4_reset_obj_888F4E70(&s->channels[3]);
    c = &s->channels[4];
    n = 3;
    do {
        c--;
        q5s_pub_channel_dtor(c);
    } while (--n >= 0);
    ts4_if_call_seq_lbl_880F7EE4_88617D28(s);
}
