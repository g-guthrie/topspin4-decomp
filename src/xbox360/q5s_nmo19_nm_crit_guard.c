/* q5s_nmo19: two critical-section guard helpers: a flag byte picks between the enter path
 * (ts4_if_call_seq_u32_off150_887C79E8) and the inlined leave (cf. ts4_crit_leave_887C78F0 in cx38_a.c). */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef unsigned int q5s_nmo19_lk_uptr;
void __emit(unsigned);
#pragma intrinsic(__emit)
#define q5s_nmo19_lk_eieio() __emit(0x7c0006ac)
#else
typedef unsigned long q5s_nmo19_lk_uptr;
#define q5s_nmo19_lk_eieio() ((void)0)
#endif
q5s_nmo19_lk_uptr RtlLeaveCriticalSection(q5s_nmo19_lk_uptr);
typedef struct Q5sNmo19LkCrit { char pad[0x114]; char *owner; char pad2[0x1c]; char cs[0x1c]; int cnt; } Q5sNmo19LkCrit;
typedef struct Q5sNmo19LkGuard { u32 f0; Q5sNmo19LkCrit *crit; u8 flag; } Q5sNmo19LkGuard;
extern void ts4_if_call_seq_u32_off150_887C79E8(Q5sNmo19LkCrit *c);
static __inline void q5s_nmo19_lk_leave(Q5sNmo19LkCrit *self)
{
    int n = self->cnt - 1;
    self->cnt = n;
    if (n < 0) return;
    if (n == 0) {
        char *o = self->owner;
        q5s_nmo19_lk_eieio();
        *(volatile int *)(o + 0x2a88) = 0;
    }
    RtlLeaveCriticalSection((q5s_nmo19_lk_uptr)(self->cs));
}
void ts4_crit_guard_restore_88211EE0(Q5sNmo19LkGuard *g)
{
    if (g->flag) ts4_if_call_seq_u32_off150_887C79E8(g->crit);
    else q5s_nmo19_lk_leave(g->crit);
}
void ts4_crit_guard_apply_88211F30(Q5sNmo19LkGuard *g)
{
    if (g->flag) q5s_nmo19_lk_leave(g->crit);
    else ts4_if_call_seq_u32_off150_887C79E8(g->crit);
}
