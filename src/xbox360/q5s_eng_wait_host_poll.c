typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Ts4XHandle { int p; u32 id; } Ts4XHandle;
u8 ts4_gp0_xdata_get_bool_88163C60(Ts4XHandle *h);
typedef struct Ts4WaitHost Ts4WaitHost;
typedef struct Ts4WaitCb Ts4WaitCb;
typedef struct Ts4WaitFn Ts4WaitFn;
struct Ts4WaitFn {
    u32 ctx[5];
    void (*fn)(Ts4WaitFn *self, Ts4WaitHost *h, u32 *a, u32 *b, u32 c);
};
struct Ts4WaitCb {
    Ts4WaitCb *next;
    Ts4WaitFn call;
};
static __inline void waitfn_invoke(Ts4WaitFn *f, Ts4WaitHost *h, u32 *a, u32 *b, u32 c)
{
    f->fn(f, h, a, b, c);
}
struct Ts4WaitHost {
    u8 pad_00[0x14]; Ts4XHandle h; u8 pad_1c[8]; int state;
    u8 pad_28[8]; u32 f30; u32 f34; u32 f38; u32 pad_3c; Ts4WaitCb *cbs;
};
static __inline u8 xhandle_is_null(Ts4XHandle *h)
{
    return h->p == 0 || h->id == 0xFFFFF;
}
void ts4_wait_host_poll_88210318(Ts4WaitHost *w)
{
    if (w->state == 4) {
        if (!xhandle_is_null(&w->h) && ts4_gp0_xdata_get_bool_88163C60(&w->h) == 1) {
            Ts4WaitCb *cb = w->cbs;
            u32 c = w->f38;
            w->state = 8;
            for (; cb; cb = cb->next)
                waitfn_invoke(&cb->call, w, &w->f30, &w->f34, c);
        }
    } else if (w->state == 0x20) {
        if (ts4_gp0_xdata_get_bool_88163C60(&w->h) == 1)
            w->state = 0x40;
    }
}
