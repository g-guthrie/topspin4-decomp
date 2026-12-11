/* nearmiss: 18 off (size 0x78 vs 0x8C); the compiler merges the two read call tails (b into a shared mtctr/bctrl/epilogue), the target keeps both tails whole. Tried: int/void return, if-else vs early return, different return and argument types on the two virtuals, plain route /Oc and /O1. Front half (lwz r3 + cmpwi) matches with the pointer local and (int) test. */
/* Renderer: read through an optional seekable stream, else through the base reader. LTCG route, /Oc. */
typedef unsigned int u32;
#ifndef BRET
#define BRET int
#endif

/* Seekable stream: slot 1 (+0x04) read, slot 7 (+0x1C) seek. */
struct Ts4RendSeekStream {
    virtual void v00();
    virtual int read(void *dst, u32 size);          /* +0x04 V 88778A40 */
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void seek(int pos, int whence);         /* +0x1C V 88778A40: called with whence 2 */
};
/* Base reader: slot 10 (+0x28) read. */
struct Ts4RendBaseReader {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual BRET read(void *dst, u32 size);          /* +0x28 V 88778A40 */
};
struct Ts4RendStreamReader {
    char pad_0000[0x10];
    Ts4RendBaseReader *base;    /* +0x10 V 88778A40 */
    char pad_0014[4];
    Ts4RendSeekStream *stream;  /* +0x18 V 88778A40: tested signed */
};

/* 0x88778A40: with a stream attached, seek to pos (whence 2) unless pos is -1 and read from the stream;
 * otherwise read from the base reader. */
extern "C" void ts4_rend_stream_read_at_88778A40(Ts4RendStreamReader *self, void *dst, u32 size, int pos)
{
    Ts4RendSeekStream *s = self->stream;
    if ((int)s != 0) {
        if (pos != -1) s->seek(pos, 2);
        self->stream->read(dst, size);
        return;
    }
    self->base->read(dst, size);
}

