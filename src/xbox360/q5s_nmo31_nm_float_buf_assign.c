/* nmo31: 0x881D6A50 copies n floats into the handle object data buffer, which is external (+0x10 pointer) when flag byte bit 0x20 is set and inline at +0x10 otherwise, then sets dirty bit 1 in the flags word. The 4x unroll comes from the compiler. LTCG route, no context. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo31FcObj { u32 f0, f4, flags; u32 fc; float *ext; } Q5sNmo31FcObj;

void ts4_float_buf_assign_881D6A50(Q5sNmo31FcObj **h, const float *src, int n)
{
    Q5sNmo31FcObj *o = *h;
    float *d;
    u32 i;
    if (((u8 *)o)[8] & 0x20)
        d = o->ext;
    else
        d = (float *)&o->ext;
    for (i = 0; i < (u32)n; i++)
        d[i] = src[i];
    o->flags |= 1;
}
