/*
 * cam: camera target tracker, set-and-apply wrapper (Swing_DLL.xex 0x888B48C0).
 */
#include "vx1_vector.h"

typedef struct CamApplyTracker CamApplyTracker;
typedef struct CamApplyTrackerVtbl {
    void *slot0;
    void *slot1;
    void (*apply)(CamApplyTracker *self); /* +0x08 888B48C0 */
} CamApplyTrackerVtbl;

struct CamApplyTracker {
    CamApplyTrackerVtbl *vt;      /* +0x00 */
};

extern void ts4_cam_tracker_set_points_scalar_888B1AE0(CamApplyTracker *self, __vector4 a, __vector4 b, float s0,
                                                       float s1);

/* 0x888B48C0: set both points and the scalar (0x888B1AE0), then call the tracker's virtual slot 2. */
void ts4_cam_tracker_set_points_scalar_apply_888B48C0(CamApplyTracker *self, __vector4 a, __vector4 b, float s0,
                                                      float s1)
{
    ts4_cam_tracker_set_points_scalar_888B1AE0(self, a, b, s0, s1);
    self->vt->apply(self);
}
