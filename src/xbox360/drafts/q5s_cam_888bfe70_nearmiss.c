/* nearmiss: 73 off (LTCG, context pp1_pool_primer.c, /Oc; 0x168 vs 0x16C). Control flow, loads and float ops are right; blocker: the int->float conversion block is scheduled differently (target spills v1, num, den, v0 in that order and needs no r28; ours keeps frame-t0 in r28), and the while loop reloads cursor[i] instead of the target clrrwi copy with base+cursor add order. 10 source variants (index/pointer forms, u16/u32 base, lerp helper, key accessor) and perm_auto (252 candidates) all stay at 73. 0x888BFE70 head-morph channel sampler. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct CamMorphTrack {
    char pad0[8];
    u8 *values;     /* +0x08 one byte per key, 0..255 */
    u16 *times;     /* +0x0C key frame numbers */
    u16 *first;     /* +0x10 first key of each channel */
    char pad14[8];
    u32 count;      /* +0x1C channels */
} CamMorphTrack;

void ts4_head_morph_sample_888BFE70(CamMorphTrack *self, int frame, float *out, int *cursor, u8 scaled, float scale)
{
    u32 i;
    for (i = 0; i < self->count; i++) {
        int base = self->first[i];
        while (self->times[base + cursor[i] + 1] < frame)
            cursor[i]++;
        {
            int k = base + cursor[i];
            const u8 *v = &self->values[k];
            const u16 *t = &self->times[k];
            float a = v[0] * 0.003921568859368563f;
            out[i] = (float)(frame - t[0]) / (float)(t[1] - t[0]) * (v[1] * 0.003921568859368563f - a) + a;
        }
    }
    if (scaled) {
        for (i = 0; i < self->count; i++)
            out[i] *= scale;
    }
}
