#include "vx1_vector.h"
typedef __vector4 V;

void ts4_pack_columns_884E5248(V *p, const V *a, const V *b, const V *c, const V *d)
{
    p[6] = *a;
    p[7] = *c;
    p[8] = *b;
    p[9] = *d;
}

void ts4_set_transform_884E4038(V *p, const V *extra, const V *m)
{
    V *out = p + 1;
    p[6] = *extra;
    out[0] = m[0];
    out[1] = m[1];
    out[2] = m[2];
    out[3] = m[3];
}

typedef struct {
    V data[9];
    float x, y, z;
    unsigned tag;
} Params3;

void ts4_set_params_884E4B98(Params3 *p, float z, float x, float y, unsigned tag,
                             const V *c, const V *a, const V *b)
{
    p->data[8] = *c;
    p->data[6] = *a;
    p->data[7] = *b;
    p->tag = tag;
    p->x = x;
    p->y = y;
    p->z = z;
}

typedef struct {
    V data[8];
    unsigned tag;
    float x, y;
} Params2;

void ts4_set_params_884E5828(Params2 *p, float x, float y, unsigned tag, const V *b, const V *a)
{
    p->x = x;
    p->data[6] = *a;
    p->data[7] = *b;
    p->tag = tag;
    p->y = y;
}
