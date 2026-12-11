/* nearmiss: ~31 off at 0x888C3198; target builds a 12-byte null handle {0,0xFFFFF,0} in the red zone (by-value triple struct); stack layout of the temporary not reproduced */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5Handle { u32 a, b, c;  };
struct Q5G { char p[0xd4]; Q5Handle r; char pe[0x160 - 0xe0]; u8 b160; };
struct Q5M { char p[0x28]; Q5Handle r; };
extern "C" Q5G *lbl_88D45AD4;
extern "C" Q5M *lbl_88D45A78;
struct Q5RectOwner { char p[0x28]; Q5Handle r; };

static inline Q5Handle q5_null() { Q5Handle h; h.a = 0; h.b = 0xFFFFF; h.c = 0; return h; }
static inline void q5_apply(Q5G *g, Q5Handle h) { g->r = h; if (lbl_88D45A78) lbl_88D45A78->r = h; }
extern "C" void rect_apply(Q5RectOwner *self, bool full)
{
    Q5G *g = lbl_88D45AD4;
    g->b160 = !full;
    q5_apply(g, full ? q5_null() : self->r);
}