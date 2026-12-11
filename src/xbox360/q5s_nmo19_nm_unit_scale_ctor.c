/* Swing_DLL.xex 0x881CCD90 (size 0x60): constructor of a node with a time value and
 * a unit RGBA/scale vector. Runs the base constructor (0x88206B20), sets the vtable
 * lbl_880E7A6C, t (+0x20) = g_ts4_event_value (0.0f) and the four floats at +0x24
 * to the script constant 1.0f; returns this.
 * Matching notes: declare the constant block as a struct (`.one`) rather than a
 * float array. With `g_ts4_script_constants[0]` the two lfs are scheduled in the
 * opposite order (2 off, f0/f13 swapped); load order, store order, const and C++
 * did not change that.
 * Check: tools/fn_check_ltcg.py src/xbox360/q5s_nmo19_nm_unit_scale_ctor.c
 *        ts4_unit_scale_node_ctor_881CCD90=0x881CCD90 --flags /Oc
 */
typedef struct Q5sNmo19UsF4 { float x, y, z, w; } Q5sNmo19UsF4;
typedef struct Q5sNmo19UsObj {
    const void *vt;          /* +0x00 */
    unsigned char pad04[0x1C];
    float t;                 /* +0x20 */
    Q5sNmo19UsF4 s;          /* +0x24 */
} Q5sNmo19UsObj;
typedef struct Q5sNmo19UsConst { float one; } Q5sNmo19UsConst;
extern char lbl_880E7A6C[];
extern float g_ts4_event_value;                  /* 0.0f */
extern Q5sNmo19UsConst g_ts4_script_constants;   /* first float is 1.0f */
void ts4_addr_fn_881F7958_88206B20(Q5sNmo19UsObj *o);

Q5sNmo19UsObj *ts4_unit_scale_node_ctor_881CCD90(Q5sNmo19UsObj *o)
{
    float t, one;
    ts4_addr_fn_881F7958_88206B20(o);
    t = g_ts4_event_value;
    one = g_ts4_script_constants.one;
    o->vt = lbl_880E7A6C;
    o->t = t;
    o->s.x = one;
    o->s.y = one;
    o->s.z = one;
    o->s.w = one;
    return o;
}
