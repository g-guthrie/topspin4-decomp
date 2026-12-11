/* nearmiss: 7 off; blocker: target loads p->z before the *dx store and keeps the fsubs result in f13; plain C reloads z after the store, __restrict hoists it but then allocates 11 off. Tried statement orders, by-value C++ Pt, /O1 /Os /Ob1 /fp:fast, LTCG route (9 off). Likely needs the real caller-side Pt type (inline accessor) or LTCG context with the caller. */
/* 0x8865AC90: court-box overrun: dx = |x| - half_width; dz = z - far_line (z >= 0) or near_line - z. */
typedef struct Pt { float x, y, z; } Pt;
typedef struct Box { float half_width; float near_line; float far_line; } Box;
void ts4_box_overrun_8865AC90(Pt *p, Box *b, float *dx, float *dz)
{
float x = p->x; float w = b->half_width;
 if (x < 0.0f) x = -x;
 *dx = x - w;
 if (p->z >= 0.0f) *dz = p->z - b->far_line; else *dz = b->near_line - p->z; }
