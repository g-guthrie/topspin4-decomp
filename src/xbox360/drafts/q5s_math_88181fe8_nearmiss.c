/* nearmiss: 76 off (LTCG /Oc + pp1_pool_primer.c); blocker: tool limit - the target reaches 0.0f/2.0f/0.5f (0x8814B440/45C/910, outside g_ts4_script_constants) through ONE lis base at lbl_8814B45C with raw offsets -0x1c and +0x4b4; the scratch LTCG link puts these literals at the end of the primed pool (0xa54..0xa74) and externs get separate lis per symbol, so the raw lfs displacements cannot match until the checker can lay out the 0x8814B4xx literal pool. Also open: input copy store order x,z,w,y (loads x,z,y,w). Structure (two vector temps sharing -0x10, u32 conversions, z-first quantisation) is right. */
/* q5s math: pack a unit quaternion into three 16-bit components (x, y, z; w made non-negative). */
#include "vx1_vector.h"

#pragma pack(push, 1)
typedef struct Q5sQuatPack_Packed { unsigned short x, y, z; } Q5sQuatPack_Packed;
#pragma pack(pop)
typedef struct Q5sQuatPack_Quat { float x, y, z, w; } Q5sQuatPack_Quat;
typedef union Q5sQuatPack_Vec { __vector4 v; float f[4]; Q5sQuatPack_Quat q; } Q5sQuatPack_Vec;

extern const float g_ts4_script_constants[];  /* [0] = 1.0f, [14] = -1.0f, [33] = 65535.0f, [54] = 1.0f / 65535 */

/* XMVector4Normalize: estimate plus one Newton step; a zero vector is returned as its zero squared length. */
static __inline __vector4 q5s_quat_pack_normalize4(__vector4 v)
{
    __vector4 d, rsq, rcp, rt, res, zero, sel, h;
    d = __vmsum4fp(v, v);
    h = __vspltisw(1);
    zero = __vspltisw(0);
    h = __vcfsx(h, 1);
    rcp = __vrsqrtefp(d);
    rt = __vmulfp(d, h);
    rsq = __vmulfp(rcp, rcp);
    h = __vnmsubfp(rt, rsq, h);
    rcp = __vmaddfp(rcp, h, rcp);
    sel = __vcmpeqfp(d, zero);
    res = __vmulfp(v, rcp);
    return __vsel(res, d, sel);
}

/* 0x88181FE8: normalise *q, flip it so w >= 0, store x, y, z as (c + 1) * 65535 / 2. Returns 1 when the
   unpacked x, y, z (c * 2 / 65535 - 1) have squared length <= 1, so w can be rebuilt; else 0. */
int ts4_pack_quat_88181FE8(Q5sQuatPack_Packed *out, const Q5sQuatPack_Quat *q)
{
    Q5sQuatPack_Vec in, u;
    float x, y, z, ux, uy, uz;
    unsigned short px, py, pz;
    in.f[0] = q->x;
    in.f[2] = q->z;
    in.f[3] = q->w;
    in.f[1] = q->y;
    u.v = q5s_quat_pack_normalize4(in.v);
    if (u.f[3] < 0.0f) {
        x = -u.f[0];
        y = -u.f[1];
        z = -u.f[2];
    } else {
        x = u.f[0];
        y = u.f[1];
        z = u.f[2];
    }
    px = (unsigned short)(unsigned int)((x - g_ts4_script_constants[14]) * g_ts4_script_constants[33] * 0.5f);
    py = (unsigned short)(unsigned int)((y - g_ts4_script_constants[14]) * g_ts4_script_constants[33] * 0.5f);
    pz = (unsigned short)(unsigned int)((z - g_ts4_script_constants[14]) * g_ts4_script_constants[33] * 0.5f);
    out->x = px;
    out->y = py;
    out->z = pz;
    ux = (float)px * 2.0f * g_ts4_script_constants[54] - g_ts4_script_constants[0];
    uy = (float)py * 2.0f * g_ts4_script_constants[54] - g_ts4_script_constants[0];
    uz = (float)pz * 2.0f * g_ts4_script_constants[54] - g_ts4_script_constants[0];
    if (ux * ux + (uy * uy + uz * uz) > g_ts4_script_constants[0])
        return 0;
    return 1;
}
