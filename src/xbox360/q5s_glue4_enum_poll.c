/* Swing_DLL.xex glue 0x8899CE88: content enumeration step. When idle, mark busy; with no pending request,
 * create an enumerator (named or default kind) and start an overlapped XamEnumerate into a fresh buffer.
 * With a pending request, poll it and stamp the time on completion. Returns the busy flag. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct GlueEnumPoll {
    char pad_0000[0xC];
    void *heap;            /* +0x0C */
    char pad_0010[0xC8 - 0x10];
    int busy;              /* +0xC8 */
    char pad_00cc[0xE9 - 0xCC];
    char name[0x10C - 0xE9]; /* +0xE9 */
    u32 stamp;             /* +0x10C */
    char pad_0110[5];
    u8 pending_io;         /* +0x115 */
    char pad_0116[2];
    void *buffer;          /* +0x118 */
    u32 overlapped[7];     /* +0x11C */
    u32 enum_handle;       /* +0x138 */
    u8 done;               /* +0x13C */
    char pad_013d[3];
    void *request;         /* +0x140 */
} GlueEnumPoll;

u32 fn_884F0018(const char *name, u32 kind, u32 *size, u32 *handle);
void *ts4_node_dispatch_8860DCF8(void *heap, u32 size, u32 align, u32 kind);
u32 ts4_tailcall_XamEnumerate_8857A1C8(u32 h, void *buf, u32 size, u32 *count, void *ov);
void ts4_registry_dispatch_888860A0(void *p);
u32 ts4_if_get_u32_lbl_88C32048_8857A1E0(u32 h);
int ts4_netdll_call_with_one_884EFF28(int a);
u32 ts4_get_u32__imp_KeTimeStampBundle_8857B830(void);

int ts4_glue_enum_poll_8899CE88(GlueEnumPoll *s)
{
    if (s->busy == 0) {
        s->busy = 1;
        if (s->request == 0) {
            u32 size = 0;
            u32 r;
            if (s->name[0] != 0)
                r = fn_884F0018(s->name, 1, &size, &s->enum_handle);
            else
                r = fn_884F0018(0, 10, &size, &s->enum_handle);
            if (r == 0) {
                int i;
                s->buffer = ts4_node_dispatch_8860DCF8(s->heap, size, 1, 2);
                for (i = 0; i < 7; i++)
                    s->overlapped[i] = 0;
                if (ts4_tailcall_XamEnumerate_8857A1C8(s->enum_handle, s->buffer, size, 0, s->overlapped) != 0x3E5) {
                    ts4_registry_dispatch_888860A0(s->buffer);
                    ts4_if_get_u32_lbl_88C32048_8857A1E0(s->enum_handle);
                } else {
                    s->pending_io = 1;
                    return s->busy;
                }
            }
            s->busy = 0;
            return 0;
        }
        if (ts4_netdll_call_with_one_884EFF28(*(int volatile *)&s->request) != 0) {
            s->busy = 0;
            s->request = 0;
            return 0;
        }
        s->stamp = ts4_get_u32__imp_KeTimeStampBundle_8857B830();
        s->done = 1;
    }
    return s->busy;
}
