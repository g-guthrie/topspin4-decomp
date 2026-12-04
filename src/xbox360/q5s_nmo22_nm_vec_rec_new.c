/* 0x881CB690: allocate a 0x40-byte record (ts4_dispatch2_88199068 with request {1000, 0}) and construct it in
 * place exactly like ts4_vec_rec_construct_881CB720 (base ctor, vtable lbl_880E7810, vector +0x24 = 0.0f from
 * g_ts4_event_value), returning null when the allocation fails. LTCG route, /Oc. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef struct Q5sNmo22VfF3 { float x, y, z; } Q5sNmo22VfF3;
typedef struct Q5sNmo22VfObj {
    const void *vt;
    unsigned char pad04[0x20];
    Q5sNmo22VfF3 v;
    unsigned char pad30[0x10];
} Q5sNmo22VfObj;
extern char lbl_880E7810[];
extern float g_ts4_event_value;
extern void *ts4_dispatch2_88199068(void *a, u32 size, void *req);
void ts4_addr_fn_881F7958_881F4108(Q5sNmo22VfObj *o);
static __forceinline void q5s_nmo22_vf_set3(Q5sNmo22VfF3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static __forceinline Q5sNmo22VfObj *q5s_nmo22_vf_construct(Q5sNmo22VfObj *o)
{
    if (o) {
        ts4_addr_fn_881F7958_881F4108(o);
        o->vt = lbl_880E7810;
        q5s_nmo22_vf_set3(&o->v, g_ts4_event_value, g_ts4_event_value, g_ts4_event_value);
        return o;
    }
    return 0;
}
Q5sNmo22VfObj *ts4_vec_rec_new_881CB690(void)
{
    u32 req[2];
    req[0] = 1000;
    req[1] = 0;
    return q5s_nmo22_vf_construct((Q5sNmo22VfObj *)ts4_dispatch2_88199068(0, 0x40, req));
}
