/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): async stream wrapper members (q5s eng).
 * Route: LTCG (/Oc). Context: flags(/Ob1):src/xbox360/q5s_eng_ioreq.c (request builder kept as a real call),
 * src/xbox360/pp1_pool_primer.c. Spec: work/specs/Q5S/q5s_eng_stream_io.json.
 *
 * Same wrapper class as q5s_eng_stream.cpp (vtables 0x880DF220 / 0x880F7DB0, block runner at +0x18).
 * The wrapper passes itself as a one-word by-value stream reference (Ts4StreamRef, a small class with a
 * constructor): cl spills it (stw r3,0x50(r1); addi rX,r1,0x50; lwz r5,0(rX)).
 * The callbacks at 0x8860EF08 / 0x886093A0 are vtable slots 13 / 14.
 * No vtable is emitted here (no constructor and no virtual is defined in this file).
 */
typedef unsigned char u8;
typedef unsigned int u32;

struct Ts4StreamRef {
    void *p;
    Ts4StreamRef(void *q) : p(q) {}
};

extern "C" u32 ts4_io_run_async_request_88630E78(void *q, u32 a, Ts4StreamRef owner, u32 b, u8 async);

typedef u8 (*Ts4IoCallback)(Ts4StreamRef self, u32 user, u32 done, u32 a, u32 b, u32 c);

/* block runner at +0x18: slot 14 maps a handle (wrapper +0x230) to the word kept at wrapper +0x234 */
struct Ts4IoBlockRunner {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
    virtual u32 Resolve(u32 handle);
};

struct Ts4AsyncStream {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual u32 Size();                            /* slot 5 */
    u8 pad4[0x11];
    u8 open;                                       /* +0x15 */
    u8 pad16[2];
    Ts4IoBlockRunner *blk;                         /* +0x18 */
    u8 pad1c[0x21c - 0x1c];
    u32 f21c;
    u32 f220;
    Ts4IoCallback callback;                        /* +0x224 */
    u8 failed;                                     /* +0x228 */
    u8 pad229[3];
    u8 *done_out;                                  /* +0x22c */
    u32 handle;                                    /* +0x230 */
    u32 resolved;                                  /* +0x234 */
    u32 f238;
    u32 user;                                      /* +0x23c */
    u32 size;                                      /* +0x240 */
    u8 done;                                       /* +0x244 */

    u32 Submit(u32 a, u32 b);
    u8 Begin(u32 a, u32 b, u32 c, u32 user_, Ts4IoCallback cb, u8 *out);
};

/* Swing_DLL.xex 0x88631178 */
u32 Ts4AsyncStream::Submit(u32 a, u32 b)
{
    return ts4_io_run_async_request_88630E78(blk, a, this, b, 0);
}

/* Swing_DLL.xex 0x886311B0: returns 0 when the stream is not open (+0x15) */
u8 Ts4AsyncStream::Begin(u32 a, u32 b, u32 c, u32 user_, Ts4IoCallback cb, u8 *out)
{
    u8 r = 0;
    if (open != 0) {
        f21c = a;
        f220 = c;
        callback = cb;
        failed = 0;
        done_out = out;
        handle = b;
        f238 = 0;
        user = user_;
        size = Size();
        done = 0;
        resolved = blk->Resolve(handle);
        ts4_io_run_async_request_88630E78(blk, a, this, b, 1);
        r = 1;
    }
    return r;
}

/* Swing_DLL.xex 0x8860EF08: progress callback (slot 13); a zero callback result marks the stream failed */
extern "C" void ts4_stream_io_callback_8860EF08(Ts4AsyncStream *self, u32 a, u32 b, u32 c)
{
    u8 ok = 1;
    if (self->callback)
        ok = self->callback(self, self->user, 0, a, b, c);
    self->failed = ok == 0;
}

/* Swing_DLL.xex 0x886093A0: completion callback (slot 14) */
extern "C" void ts4_stream_io_complete_886093A0(Ts4AsyncStream *self, u32 a, u32 b, u32 c)
{
    if (self->callback)
        self->callback(self, self->user, 1, a, b, c);
    self->done = 1;
    if ((long)self->done_out != 0)
        *self->done_out = 1;
}
