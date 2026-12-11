/* q5s eng: message buffer append of a 32-bit value (grow by 4, copy, bump size). */
#ifdef _MSC_VER
extern void *memset(void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif

extern void ts4_msg_pool_service_get_8864DFF0(void);
extern void ts4_registry_dispatch_888860A0(void *p);
extern char *ts4_msg_buffer_alloc_88278620(unsigned int size);

/* Growable byte buffer: data at +0xC, used size at +0x10 (V 885F89D8). */
typedef struct Ts4MsgBuf {
    char pad[0xc];
    char *data;
    unsigned int size;
} Ts4MsgBuf;

static __inline void msgbuf_grow(Ts4MsgBuf *b, unsigned int add)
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

int ts4_msgbuf_put_u32_885F89D8(Ts4MsgBuf *b, unsigned int v)
{
    msgbuf_grow(b, 4);
    memcpy(b->data + b->size, &v, 4);
    b->size += 4;
    return 1;
}
