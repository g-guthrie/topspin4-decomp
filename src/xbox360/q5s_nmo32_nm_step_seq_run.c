/* Swing_DLL.xex 0x887EBEB8: run a step sequence - status = 0xDFA2AFF1 (store via a field pointer, lever N, keeps
 * it ahead of the range loads); for each step: stop with 0xCA5BCC90 if cancelled (+0xc == 1), make it current
 * (+0x2c), call vtbl[3], and stop with its status if that is not 0xDFA2AFF1. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#define Q_INLINE __forceinline
#else
#define Q_INLINE static inline
#endif
typedef struct NmoRs_Step { void **vt; char pad[0x14]; u32 status; } NmoRs_Step;
typedef struct NmoRs_Seq {
    char pad[0xc]; u8 cancel; char p1[0x18 - 0xd]; u32 status; char p2[0x20 - 0x1c];
    NmoRs_Step **first; NmoRs_Step **last; char p3[0x2c - 0x28]; NmoRs_Step *cur;
} NmoRs_Seq;
Q_INLINE u8 nmors_cancelled(NmoRs_Seq *s)
{
    if (s->cancel == 1) {
        s->status = 0xCA5BCC90;
        return 1;
    }
    return 0;
}
void ts4_step_seq_run_887EBEB8(NmoRs_Seq *self)
{
    NmoRs_Step **it;
    { u32 *p = &self->status; *p = 0xDFA2AFF1; }
    for (it = self->first; it != self->last; ) {
        NmoRs_Step *st;
        if (nmors_cancelled(self) == 1)
            return;
        st = *it++;
        self->cur = st;
        ((void (*)(NmoRs_Step *))st->vt[3])(st);
        if (st->status != 0xDFA2AFF1) {
            self->status = st->status;
            return;
        }
    }
}
