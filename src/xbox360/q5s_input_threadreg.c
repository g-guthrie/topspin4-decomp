/* Input/IO: per-thread registration table (25 slots of 0x208 bytes at lbl_88D3EB60) and the
 * 0x50-byte IO configuration block at lbl_88D467B0 (Swing_DLL.xex). */
typedef unsigned int u32;

#ifdef _MSC_VER
void *memcpy(void *, const void *, unsigned int);
#pragma function(memcpy)
#else
#include <string.h>
#endif

typedef struct Q5sThreadSlot {
    u32 handle;              /* +0x00 duplicated thread handle, 0 = free */
    u32 thread_id;           /* +0x04 */
    char data[0x200];        /* +0x08 */
} Q5sThreadSlot;

extern Q5sThreadSlot lbl_88D3EB60[25];
extern char lbl_88D467B0[0x50];
void ts4_memset(void *p, int v, u32 n);
int ts4_if_call_seq_NtDuplicateObject_88581FD0(u32 src_process, u32 src_handle, u32 dst_process, u32 *out,
                                               u32 access, u32 inherit, u32 options);
u32 fn_8857C8C8(void);

/* 0x88884A58 (0xC8): reset the table and the configuration (first 0x18 bytes from cfg), then
 * register the calling thread: duplicate its pseudo handle (-2) into the first free slot. */
void ts4_io_threads_init_88884A58(const void *cfg)
{
    u32 handle;
    u32 id;
    Q5sThreadSlot *s;
    ts4_memset(lbl_88D3EB60, 0, sizeof(lbl_88D3EB60));
    ts4_memset(lbl_88D467B0, 0, 0x50);
    memcpy(lbl_88D467B0, cfg, 0x18);
    handle = 0;
    ts4_if_call_seq_NtDuplicateObject_88581FD0(0, (u32)-2, 0, &handle, 0, 0, 0);
    id = fn_8857C8C8();
    for (s = lbl_88D3EB60; s != lbl_88D3EB60 + 25; s++) {
        if (s->handle == 0) {
            s->handle = handle;
            s->thread_id = id;
            ts4_memset(s->data, 0, 0x200);
            return;
        }
    }
}
