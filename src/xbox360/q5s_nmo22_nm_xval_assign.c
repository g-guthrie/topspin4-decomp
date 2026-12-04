/* 0x881C8568: value-slot assign. If the slot type has its own assign hook
 * (flag 0x10 in byte +8) call it; otherwise assign the wide string held
 * inline at +0xc (or through the pointer there when flag 0x20 is set) and
 * mark the slot as set (bit 0 of the flag word). */
typedef struct Q5sNmo22XaOuter Q5sNmo22XaOuter;
typedef struct Q5sNmo22XaInner {
    unsigned int pad[2];
    unsigned int flags;
    void *data;
    void (*fn)(Q5sNmo22XaOuter *self, void *b, const void *a);
} Q5sNmo22XaInner;
struct Q5sNmo22XaOuter { Q5sNmo22XaInner *in; };

void ts4_if_call_seq_u32_off0_8819C190(void *dst, const void *src);

void ts4_xval_assign_wstr_881C8568(Q5sNmo22XaOuter *self, const void *a, void *b)
{
    Q5sNmo22XaInner *in = self->in;
    unsigned int fl = *(unsigned char *)&in->flags;
    if (fl & 0x10) {
        in->fn(self, b, a);
        return;
    }
    ts4_if_call_seq_u32_off0_8819C190((fl & 0x20) ? in->data : (void *)&in->data, a);
    self->in->flags |= 1;
}
