/* q5s nmo2: message buffer append of an 8-byte value (grow by 8, copy two words, bump size).
 * Sister of ts4_msgbuf_put_u32_885F89D8 (src/xbox360/q5s_eng_msgbuf_put.c). The address-taken copy of the
 * used size puts it first in the destination add (add r11,r10,r11: size + data) as in the target. */
#ifdef _MSC_VER
extern void *memset(void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif

extern void ts4_msg_pool_service_get_8864DFF0(void);
extern void ts4_registry_dispatch_888860A0(void *p);
extern char *ts4_msg_buffer_alloc_88278620(unsigned int size);

/* Growable byte buffer: data at +0xC, used size at +0x10 (V 885F89D8, 885F88B0). */
typedef struct Q5sNmo2Msg_Buf {
    char pad[0xc];
    char *data;
    unsigned int size;
} Q5sNmo2Msg_Buf;

/* Two-word payload copied word by word (V 885F88B0: lwz/stw at +0 and +4). */
typedef struct Q5sNmo2Msg_W8 {
    unsigned int a;
    unsigned int b;
} Q5sNmo2Msg_W8;

static __inline void q5s_nmo2_msgbuf_grow(Q5sNmo2Msg_Buf *b, unsigned int add)
{
    char *old = b->data;
    unsigned int n = b->size + add;
    b->data = ts4_msg_buffer_alloc_88278620(n);
    memset(b->data, 0, n);
    if (old) {
        memcpy(b->data, old, b->size);
        ts4_msg_pool_service_get_8864DFF0();
        ts4_registry_dispatch_888860A0(old - 8);
    }
}

/* 0x885F88B0: grow the buffer by 8 bytes, append the two words of *v at the old end, bump the size; returns 1. */
int ts4_msgbuf_put_w8_885F88B0(Q5sNmo2Msg_Buf *b, const Q5sNmo2Msg_W8 *v)
{
    q5s_nmo2_msgbuf_grow(b, 8);
    {
        unsigned int s = b->size;
        unsigned int *ps = &s;
        Q5sNmo2Msg_W8 *d = (Q5sNmo2Msg_W8 *)(b->data + *ps);
        d->a = v->a;
        d->b = v->b;
    }
    b->size += 8;
    return 1;
}
