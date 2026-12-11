/* Renderer command queue: message posts. The display singleton lbl_88D45AD4 holds three queue pointers at
 * +0x164/+0x168/+0x16C; a post goes to +0x164 unless that equals +0x16C, then to +0x168. LTCG route, /Oc. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef unsigned int ts4_uptr;
#else
typedef unsigned long ts4_uptr;
#endif

#ifdef _MSC_VER
#pragma pack(push, 4)
#endif
/* handle to the message's payload block: {payload size, payload address} */
typedef struct Ts4RendMsgPayload { int size; u32 *data; } Ts4RendMsgPayload;
typedef struct Ts4RendMsgPair { u32 a, b; } Ts4RendMsgPair;
/* 0x1C-byte queue message, built right after its payload in one heap block */
typedef struct Ts4RendQueueMsg {
    u32 id;                     /* +0x00 V 88770830: message id hash */
    Ts4RendMsgPayload payload;  /* +0x04 V 88770830 */
    Ts4RendMsgPair val;         /* +0x0C V 88770830: zero */
    int f_14;                   /* +0x14 V 88770830: zero */
    u8 f_18;                    /* +0x18 V 88770830: zero */
} Ts4RendQueueMsg;
#ifdef _MSC_VER
#pragma pack(pop)
#endif

typedef struct Ts4RendQueue { char pad_0000[0x2C]; void *heap; /* +0x2C V 88770830 */ } Ts4RendQueue;

typedef struct Ts4RendDisplayQueues {
    char pad_0000[0x164];
    Ts4RendQueue *q_164;    /* +0x164 V 88770830 */
    Ts4RendQueue *q_168;    /* +0x168 V 88770830 */
    Ts4RendQueue *q_16C;    /* +0x16C V 88770830 */
} Ts4RendDisplayQueues;

typedef struct Ts4RendMsgSender8877 { char pad_0000[0x7C]; u32 f_7C; /* +0x7C V 88770830: posted value */ } Ts4RendMsgSender8877;

extern Ts4RendDisplayQueues *lbl_88D45AD4;
extern void *ts4_node_dispatch_8860DCF8(void *heap, int size, int align, int flags);    /* heap alloc */
extern void ts4_loop_get_u32_off8_8861DDB0(Ts4RendQueue *queue, Ts4RendQueueMsg *msg);  /* queue push */

/* 0x88770830: post message 0x13728E27 carrying one u32 (self+0x7C) to the active render queue. */
void ts4_rend_post_msg_13728E27_88770830(Ts4RendMsgSender8877 *self)
{
    Ts4RendQueue *q;
    Ts4RendQueue *cur = lbl_88D45AD4->q_164;
    Ts4RendMsgPair val;
    Ts4RendMsgPayload payload;
    Ts4RendQueueMsg *m;
    if ((int)(ts4_uptr)cur == (int)(ts4_uptr)lbl_88D45AD4->q_16C) q = lbl_88D45AD4->q_168; else q = cur;
    val.a = 0; val.b = 0;
    payload.data = (u32 *)ts4_node_dispatch_8860DCF8(q->heap, 0x20, 4, 2);
    payload.size = 4;
    m = (Ts4RendQueueMsg *)(payload.data + 1);
    if (m) {
        m->id = 0x13728e27;
        m->payload = payload;
        m->val = val;
        m->f_14 = 0;
        m->f_18 = 0;
        *m->payload.data = self->f_7C;
        ts4_loop_get_u32_off8_8861DDB0(q, m);
    }
}
