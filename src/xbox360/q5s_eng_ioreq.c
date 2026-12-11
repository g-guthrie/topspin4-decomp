/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): fire-and-forget I/O request (q5s eng).
 * Route: LTCG (/Oc). Context: src/xbox360/pr3_file_io.c (runner kept as a real call), pp1_pool_primer.c.
 * Spec: work/specs/Q5S/q5s_eng_ioreq.json.
 *
 * 0x88630E78 builds a 0x23C IoRequest on the stack (same layout as Pr3IoRequest in pr3_file_io.c) with op 1,
 * hands it to ts4_io_run_request_88630C90 and returns the request's +0x238 word. The zero stores follow the
 * request "constructor" order seen in ts4_io_query_request_88630EE8 (result, event, mode, f230, f238, status,
 * async, bresult, fs); writing the fields in ascending order instead gives 11-13 instructions of store
 * scheduling difference.
 */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Ts4IoRequest {
    int status;          /* 0x000 */
    u8 async;            /* 0x004 */
    int op;              /* 0x008 1 = fire-and-forget */
    char path[0x200];    /* 0x00c */
    void *result;        /* 0x20c here: the stream that owns the request */
    void *event;         /* 0x210 */
    u32 f214;
    u32 arg;             /* 0x218 */
    u32 f21c;
    u32 f220;
    u32 f224;
    u32 mode;            /* 0x228 */
    void *fs;            /* 0x22c */
    u32 f230;
    u8 bresult;          /* 0x234 */
    u32 f238;
} Ts4IoRequest;

void ts4_io_run_request_88630C90(void *q, Ts4IoRequest *req);

/* Swing_DLL.xex 0x88630E78 */
u32 ts4_io_run_async_request_88630E78(void *q, u32 a, void *owner, u32 b, u8 async)
{
    Ts4IoRequest req;
    req.result = 0;
    req.event = 0;
    req.mode = 0;
    req.f230 = 0;
    req.f238 = 0;
    req.status = 0;
    req.async = async;
    req.bresult = 0;
    req.fs = 0;
    req.op = 1;
    req.f214 = a;
    req.arg = 0;
    req.result = owner;
    req.f224 = b;
    req.f220 = (u32)-1;
    req.f21c = 0;
    ts4_io_run_request_88630C90(q, &req);
    return req.f238;
}
