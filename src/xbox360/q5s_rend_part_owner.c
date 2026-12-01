/* Renderer: membership test of a part in the part arrays of an owner's sources. LTCG route, /Oc. */
#include "include/ts4/ts4.h"
typedef unsigned int u32;
typedef unsigned char u8;
/* 0x74-byte element of a source's self-relative part array. */
typedef struct Ts4RendPart { char pad_0000[0x74]; } Ts4RendPart;
typedef struct Ts4RendPartSource Ts4RendPartSource;
typedef struct Ts4RendPartSourceVtbl {
    void *slots_00[0x30 / 4];
    u8 (*has_parts)(Ts4RendPartSource *self);                    /* +0x30 */
    void *slots_34[(0x4C - 0x34) / 4];
    Ts4RelArray *(*parts)(Ts4RendPartSource *self, int index);   /* +0x4C */
} Ts4RendPartSourceVtbl;
struct Ts4RendPartSource { Ts4RendPartSourceVtbl *vt; };
/* Owner with a vector of part sources at +0x20/+0x24. */
typedef struct Ts4RendPartOwner { char pad_0000[0x20]; Ts4RendPartSource **begin; Ts4RendPartSource **end; } Ts4RendPartOwner;
/* 0x886E8548: 1 when `part` is an element of the part array (index 0) of any source that reports parts. */
u8 ts4_rend_part_owner_contains_886E8548(Ts4RendPartOwner *self, Ts4RendPart *part)
{
    Ts4RendPartSource **end = self->end;
    Ts4RendPartSource **it;
    u8 found = 0;
    for (it = self->begin; end != it; it++) {
        if (found) break;
        if ((*it)->vt->has_parts(*it)) {
            Ts4RelArray *a = (*it)->vt->parts(*it, 0);
            Ts4RendPart *pe;
            Ts4RendPart *p;
            Ts4RendPart *pb;
            pe = 0;
            if (a->offset != -1) pe = (Ts4RendPart *)((char *)a + a->offset) + a->count;
            pb = 0;
            if (a->offset != -1) pb = (Ts4RendPart *)((char *)a + a->offset);
            for (p = pb; pe != p; p++) {
                if (p == part) { found = 1; break; }
            }
        }
    }
    return found;
}
