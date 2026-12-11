/* Swing_DLL.xex 0x885FF748: append a 64-bit value to a message-pool list (data +0xC, count +0x10): reallocate the
 * array one element larger, copy the old elements and release the old block, then store the value and bump count.
 * LTCG route, /Oc. The element store is a memcpy of the by-value argument (as in q5s_eng_msgbuf_put.c): writing it
 * as `data[count] = v` gives the same code with fresh registers (slwi r9 / addi r8 instead of reusing r11/r10). */
#ifdef _MSC_VER
extern void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif

typedef unsigned int u32;
typedef unsigned long long u64;

extern char *ts4_msg_buffer_alloc_88278620(int size);
extern void ts4_msg_pool_service_get_8864DFF0(void);
extern void ts4_registry_dispatch_888860A0(void *p);

typedef struct Q5sNmo2U64List {
    char pad[0xc];
    u64 *data;                  /* +0x0C pool block (header 8 bytes before it) */
    u32 count;                  /* +0x10 */
} Q5sNmo2U64List;

int ts4_u64_list_append_885FF748(Q5sNmo2U64List *self, u64 v)
{
    u64 *old = self->data;
    self->data = (u64 *)ts4_msg_buffer_alloc_88278620((self->count + 1) * 8);
    if (old != 0) {
        memcpy(self->data, old, self->count * 8);
        ts4_msg_pool_service_get_8864DFF0();
        ts4_registry_dispatch_888860A0((char *)old - 8);
    }
    memcpy(self->data + self->count, &v, 8);
    self->count++;
    return 1;
}
