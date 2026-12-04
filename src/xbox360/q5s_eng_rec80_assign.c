/* Engine: copy assignment of a 0x7f-byte record: fifteen words, two 0x20-byte arrays (out-of-line
 * memcpy calls, hence #pragma function(memcpy)) and three trailing bytes. Returns nothing (r3 is left
 * as the second memcpy result). */
typedef unsigned int u32;
typedef unsigned char u8;
#ifndef _MSC_VER
#define memcpy ts4_host_memcpy
#endif
void *memcpy(void *d, const void *s, unsigned int n);
#ifdef _MSC_VER
#pragma function(memcpy)
#endif
typedef struct Ts4Rec80 { u32 w00; u32 w04; u32 w08; u32 w0c; u32 w10; u32 w14; u32 w18; u32 w1c; u32 w20; u32 w24; u32 w28; u32 w2c; u32 w30; u32 w34; u32 w38; u8 a[0x20]; u8 b[0x20]; u8 c7c; u8 c7d; u8 c7e; } Ts4Rec80;
void ts4_rec80_assign_881AA658(Ts4Rec80 *d, const Ts4Rec80 *s)
{
    d->w00 = s->w00;
    d->w04 = s->w04;
    d->w08 = s->w08;
    d->w0c = s->w0c;
    d->w10 = s->w10;
    d->w14 = s->w14;
    d->w18 = s->w18;
    d->w1c = s->w1c;
    d->w20 = s->w20;
    d->w24 = s->w24;
    d->w28 = s->w28;
    d->w2c = s->w2c;
    d->w30 = s->w30;
    d->w34 = s->w34;
    d->w38 = s->w38;
    memcpy(d->a, s->a, 0x20);
    memcpy(d->b, s->b, 0x20);
    d->c7c = s->c7c;
    d->c7d = s->c7d;
    d->c7e = s->c7e;
}
