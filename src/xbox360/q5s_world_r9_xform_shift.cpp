/* World transform history: shift the records up by one slot (Swing_DLL.xex, LTCG, /Oc). */
#include "include/ts4/ts4.h"
#include "include/ts4/classes.h"

struct Q5sWorldXf_Arr {
    volatile int off;   /* self-relative, -1 = none; read once per accessor */
    int count;
    Ts4XformRecord *begin()
    {
        int o = off;
        Ts4XformRecord *p = 0;
        if (o != -1)
            p = (Ts4XformRecord *)((char *)this + o);
        return p;
    }
    Ts4XformRecord *end()
    {
        int o = off;
        Ts4XformRecord *p = 0;
        if (o != -1)
#if 0
            p = (Ts4XformRecord *)((char *)this + (count * (int)sizeof(Ts4XformRecord) + o));
#else
            p = (Ts4XformRecord *)((char *)this + o) + count;
#endif
        return p;
    }
};
struct Q5sWorldXf_Self {
    char pad00[0x1c];
    Q5sWorldXf_Arr *recs;
};

extern "C" void ts4_world_xform_history_shift_888D6A30(Q5sWorldXf_Self *self);

/* 0x888D6A30: copy every record into the next slot, last to first */
void ts4_world_xform_history_shift_888D6A30(Q5sWorldXf_Self *self)
{
    Q5sWorldXf_Arr *a = self->recs;
    Ts4XformRecord *cur = a->end() - 1;
    Ts4XformRecord *first = a->begin();
    if (first != cur) {
        do {
            Ts4XformRecord *prev = cur - 1;
            cur->Set(*prev);
            cur = prev;
        } while (cur != first);
    }
}
