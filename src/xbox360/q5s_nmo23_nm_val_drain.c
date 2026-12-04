/*
 * Drain the float at obj+0x6d4 by the amount fn_881C1298(node, mode|arg, current) returns,
 * clamp it to g_ts4_event_value when it drops below lbl_880C960C, and return 1 only when the
 * combined flag byte is zero and bit 0x10 of node+0x6e8 is clear. Returns 0 when there is no node.
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo23_nm_val_drain.c
 *          ts4_val_drain_881C1FF0=0x881C1FF0 --flags /Oc   -> MATCH size 0xa0 (ltcg)
 * Shape: the node test is a signed compare (cmpwi), so the pointer is tested as a long; the
 * flag byte reuses the `arg` parameter and the value is reached through a named float pointer
 * (separate locals for the node/obj/flag give the r29/r30 swap: 6 off).
 */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sNmo23VdNode { char pad[0x6e8]; u8 flags; } Q5sNmo23VdNode;
typedef struct Q5sNmo23VdObj { char pad[0x6d4]; float val; } Q5sNmo23VdObj;
typedef struct Q5sNmo23VdSelf {
    u32 pad0, pad4;
    Q5sNmo23VdObj *obj;   /* +0x08 */
    u32 padc;
    Q5sNmo23VdNode *node; /* +0x10 */
    u8 mode;              /* +0x14 */
} Q5sNmo23VdSelf;

extern float fn_881C1298(Q5sNmo23VdNode *n, u8 flag, float v);
extern const float lbl_880C960C;
extern const float g_ts4_event_value;

u8 ts4_val_drain_881C1FF0(Q5sNmo23VdSelf *self, u8 arg)
{
    float *pv;
    if ((long)self->node == 0)
        return 0;
    arg |= self->mode;
    pv = &self->obj->val;
    self->obj->val = *pv - fn_881C1298(self->node, arg, *pv);
    if (self->obj->val < lbl_880C960C)
        self->obj->val = g_ts4_event_value;
    if (arg != 0)
        return 0;
    return (self->node->flags & 0x10) == 0;
}
