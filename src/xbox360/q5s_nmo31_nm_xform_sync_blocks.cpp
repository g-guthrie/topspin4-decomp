/* nmo31: copy the first record's transform block into every other record of the self-relative 0xD0-stride array at owner+0xB0 (begin/end helpers each re-read owner->recs, giving the second offset load). LTCG route, no context. */
#include "include/ts4/ts4.h"
#include "include/ts4/classes.h"

struct Q5sNmo31Xb_Owner { char pad[0xb0]; Ts4RelArr<Ts4XformRecord> *recs; };

static inline Ts4XformRecord *q5s_nmo31_xb_begin(Ts4RelArr<Ts4XformRecord> *a)
{
    Ts4XformRecord *r = 0;
    if (a->offset != -1)
        r = a->Data();
    return r;
}
static inline Ts4XformRecord *q5s_nmo31_xb_end(Ts4RelArr<Ts4XformRecord> *a)
{
    Ts4XformRecord *r = 0;
    if (a->offset != -1)
        r = a->Data() + a->count;
    return r;
}

extern "C" void ts4_xform_sync_blocks_887D7FB0(Q5sNmo31Xb_Owner *o)
{
    if (o->recs) {
        Ts4XformRecord *it = q5s_nmo31_xb_begin(o->recs);
        Ts4XformRecord *end = q5s_nmo31_xb_end(o->recs);
        Ts4XformBlock *first = 0;
        for (; it != end; ++it) {
            if (!first)
                first = &it->block;
            else
                it->block.Set(*first);
        }
    }
}
