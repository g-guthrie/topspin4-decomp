/* 0x881CDF58: return the ARGB colour word at +0x24 as a float4 (r, g, b, a) scaled by 1/255. The result
 * struct comes back through the hidden pointer (r3). Same unpack as ts4_obj_read_config_881CDAB8; the 1/255
 * literal lands at g_ts4_script_constants[17] in the LTCG link with pp1_pool_primer.c. LTCG route, /Oc. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo22CoCol { float r, g, b, a; } Q5sNmo22CoCol;
typedef union Q5sNmo22CoArgb { u8 c[4]; u32 w; } Q5sNmo22CoArgb;
typedef struct Q5sNmo22CoObj {
    u8 pad0[0x24];
    u32 argb;
} Q5sNmo22CoObj;
Q5sNmo22CoCol *ts4_argb_to_col4_881CDF58(Q5sNmo22CoCol *out, const Q5sNmo22CoObj *self)
{
    Q5sNmo22CoArgb u;
    float k;
    u.w = self->argb;
    k = (1.0f / 255.0f);
    out->r = u.c[1] * k;
    out->g = u.c[2] * k;
    out->b = u.c[3] * k;
    out->a = u.c[0] * k;
    return out;
}
