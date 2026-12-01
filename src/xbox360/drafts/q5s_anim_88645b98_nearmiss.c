/* nearmiss: 7 off; addi r7,r1,0x58 (y spill slot) is hoisted out of the loop when the copied vector sits at record offset 0; the offset-0x20 sister 0x88645AD8 keeps it in the loop. Tried ~12 access shapes, ltcg route and perm_auto (342 candidates, no gain). */
/* Animation glue: copy per-record vectors out of a 0x30-byte pose buffer (Swing_DLL.xex, plain route).
 * Same shape as ts4_copy_record_positions_88645AD8 (me_copy_record_positions_88645AD8.c). */
#include "vx1_vector.h"

/* 0x30-byte pose record; the first vector is the one copied here. */
typedef struct Q5sRecCopyRec { __vector4 v0; char pad_0010[0x20]; } Q5sRecCopyRec;
typedef struct Q5sRecCopyList { Q5sRecCopyRec *recs; } Q5sRecCopyList;
typedef struct Q5sRecCopySelf { char pad_0000[0x24]; void *buf; /* +0x24 */ } Q5sRecCopySelf;


Q5sRecCopyList *ts4_call_seq_fn_884025C0_88402FB0(void *p);

static __inline float plx(const __vector4 *v) { float f; __stvewx(__vspltw(*v, 0), &f, 0); return f; }
static __inline float ply(const __vector4 *v) { float f; __stvewx(__vspltw(*v, 1), &f, 0); return f; }
static __inline float plz(const __vector4 *v) { float f; __stvewx(__vspltw(*v, 2), &f, 0); return f; }
static __inline __vector4 make(float x, float y, float z, float w)
{
    __vector4 t;
    t.v[0] = x;
    t.v[1] = y;
    t.v[2] = z;
    t.v[3] = w;
    return t;
}

/* 0x88645B98: out[i] = (x, y, z, 0) of the first vector of record i, for i < n. */
void ts4_anim_copy_record_xyz_88645B98(Q5sRecCopySelf *s, __vector4 *out, unsigned n)
{
    Q5sRecCopyList *l = ts4_call_seq_fn_884025C0_88402FB0(s->buf);
    unsigned i;
    for (i = 0; i < n; i++) {
        const __vector4 *p = &l->recs[i].v0;
        out[i] = make(plx(p), ply(p), plz(p), 0.0f);
    }
}
