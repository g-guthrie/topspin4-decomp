/*
 * Top Spin 4 (Swing_DLL.xex): swing-animation vertex packing (q5s round 7, subsystem swan).
 * LTCG route (fn_check_ltcg.py, /Oc, pool primer context). Called from 0x886E79A8 (ga6_l.c) with its
 * sisters 0x886E7270 and 0x886E7798.
 */

/* Source record of the position stream: xyz at the start of a 0x40-byte element. */
typedef struct Ts4SwanPosElem { float x, y, z; char pad_000C[0x34]; } Ts4SwanPosElem;
typedef struct Ts4SwanVec4 { float x, y, z, w; } Ts4SwanVec4;

/* Vertex writer: interleaved output records with per-stream byte offsets. */
typedef struct Ts4SwanVertexWriter {
    char pad_0000[0x8];
    int dst;                                     /* +0x08 output records (cmpwi null test) */
    unsigned int count;                          /* +0x0C */
    int normals;                                 /* +0x10 Ts4SwanVec4 stream */
    char pad_0014[0x4];
    int tangents;                                /* +0x18 Ts4SwanVec4 stream */
    char pad_001C[0x4];
    int positions;                               /* +0x20 Ts4SwanPosElem stream */
    char pad_0024[0xC];
    int stride;                                  /* +0x30 output record size */
    int off_position;                            /* +0x34 */
    int off_normal;                              /* +0x38 */
    int off_tangent;                             /* +0x3C */
} Ts4SwanVertexWriter;

/* Pack a unit vector into 10:10:10 bits (scale -511, z biased by 0x400 in the top field). */
static __inline int ts4_swan_pack_101010(const Ts4SwanVec4 *v)
{
    int x = (int)(v->x * -511.0f);
    int y = (int)(v->y * -511.0f);
    int z = (int)(v->z * -511.0f);
    return ((((0x400 - z) << 10) - y) << 10) - x;
}

/* 0x886E7110: write every vertex: copy the position xyz and the packed normal and tangent into the record. */
void ts4_swan_write_packed_vertices_886E7110(Ts4SwanVertexWriter *s)
{
    unsigned int i;
    if (s->dst == 0)
        return;
    if (s->normals == 0)
        return;
    if (s->positions == 0)
        return;
    for (i = 0; i < s->count; i++) {
        char *rec = (char *)(long)s->dst + i * s->stride;
        const Ts4SwanPosElem *p = (const Ts4SwanPosElem *)(long)s->positions + i;
        float *d = (float *)(rec + s->off_position);
        d[0] = p->x;
        d[1] = p->y;
        d[2] = p->z;
        *(int *)(rec + s->off_normal) = ts4_swan_pack_101010((const Ts4SwanVec4 *)(long)s->normals + i);
        *(int *)(rec + s->off_tangent) = ts4_swan_pack_101010((const Ts4SwanVec4 *)(long)s->tangents + i);
    }
}
