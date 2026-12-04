/* 0x881CB720: in-place construction of a derived record. When the storage is non-null it runs the base
 * constructor ts4_addr_fn_881F7958_881F4108, installs the vtable lbl_880E7810 and zeroes the vector at +0x24
 * from g_ts4_event_value (0.0f); it returns the storage, or null. The vector is set through a three-argument
 * helper: assigning the three floats directly swaps the order of the two lis instructions. LTCG route, /Oc. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5sNmo17VcF3 { float x, y, z; } Q5sNmo17VcF3;
typedef struct Q5sNmo17VcObj {
    const void *vt;          /* +0x00 */
    unsigned char pad04[0x20];
    Q5sNmo17VcF3 v;          /* +0x24 */
} Q5sNmo17VcObj;
extern char lbl_880E7810[];
extern float g_ts4_event_value; /* 0.0f */
void ts4_addr_fn_881F7958_881F4108(Q5sNmo17VcObj *o);
static __forceinline void q5s_nmo17_vc_set3(Q5sNmo17VcF3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
Q5sNmo17VcObj *ts4_vec_rec_construct_881CB720(Q5sNmo17VcObj *o)
{
    if (o) {
        ts4_addr_fn_881F7958_881F4108(o);
        o->vt = lbl_880E7810;
        q5s_nmo17_vc_set3(&o->v, g_ts4_event_value, g_ts4_event_value, g_ts4_event_value);
        return o;
    }
    return 0;
}
