/* nearmiss: 3 off (perm best 3; perm_auto 261 candidates, no gain); blocker: the fsubs result must land in f13 (w register) and p->z must be loaded between the fsubs and the *dx store into f0; every variant that loads z early moves the subtraction result into f0 and z into f13. Register choice after the fneg join is not controlled by C form. Tried: if/else abs, ternary, temp d, z-first, zero as local, literal 0.0f. */
typedef struct Pt { float x, y, z; } Pt;
typedef struct Box { float half_width; float near_line; float far_line; } Box;
extern float lbl_8814B440;
void ts4_box_overrun_8865AC90(Pt *p, Box *b, float *dx, float *dz)
{
    float x = p->x;
    float w = b->half_width;
    float zero = lbl_8814B440;
    float d;
    if (x < zero) d = -x - w; else d = x - w;
    *dx = d;
    if (p->z >= zero) *dz = p->z - b->far_line;
    else *dz = b->near_line - p->z;
}
