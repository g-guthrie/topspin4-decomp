/* nearmiss: 34 off (no perm run); plain route; fn_888C3768 (world, weighted delta accumulation).
 * Open: (1) callee-saved order (target r27 out, r29 ids, r30 count, r28 weights); (2) the target strength-reduces
 * the delta index into a byte offset (lvx v13,r11,r8; addi r11,r11,0x10) with deltas loaded once after the
 * j < last guard and the loop on ctr; here the index is rebuilt each iteration and deltas reloaded.
 * Tried: u32/int offset, local deltas pointer, explicit do/while with guard, separate k counter, __lvx form. */
/* Swing_DLL.xex 0x888C3768 (world): accumulate weighted delta vectors. When enabled (+0x51): zero `n`
 * output vectors, then for every (id, weight) pair with a positive weight and an id other than 0xFF walk
 * the 8-byte entries from `id` while their group byte stays the same, adding weight * delta to the output
 * range of the entry's part (first +0xE, count +0xC of the 16-byte part record). */
#include "vx1_vector.h"
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct Q5f2jBlPart { char p0[0xc]; u16 count; u16 first; } Q5f2jBlPart;
typedef struct Q5f2jBlEntry { u8 part; u8 group; u8 p2[2]; int offset; } Q5f2jBlEntry;
typedef struct Q5f2jBlSelf {
    Q5f2jBlPart *parts;
    char p4[0x20];
    Q5f2jBlEntry *first, *last;
    char p2c[8];
    __vector4 *deltas;
    char p38[0x19];
    u8 enabled;
} Q5f2jBlSelf;
extern void *ts4_memset(void *dst, int c, u32 n);
void fn_888C3768(Q5f2jBlSelf *self, __vector4 *out, int n, const u16 *ids, int count, const float *weights);

void fn_888C3768(Q5f2jBlSelf *self, __vector4 *out, int n, const u16 *ids, int count, const float *weights)
{
    if (!self->enabled)
        return;
    ts4_memset(out, 0, n * sizeof(__vector4));
    if (count > 0) {
        do {
            __vector4 w = __vspltw(__lvlx(weights, 0), 0);
            u8 id = (u8)*ids;
            if (*weights > 0.0f && id != 0xff) {
                Q5f2jBlEntry *first_e = self->first;
                Q5f2jBlEntry e = first_e[id];
                u32 size = self->last - first_e;
                if (id < size) {
                    u8 group = e.group;
                    do {
                        Q5f2jBlPart *part;
                        int first, last, j;
                        e = first_e[id];
                        if (e.group != group)
                            break;
                        part = &self->parts[e.part];
                        first = part->first;
                        last = (u16)(part->count + first);
                        for (j = first; j < last; ++j)
                            out[j] = __vmaddfp(self->deltas[e.offset - first + j], w, out[j]);
                        id = (u8)(id + 1);
                    } while (id < size);
                }
            }
            ++ids;
            ++weights;
        } while (--count != 0);
    }
}
