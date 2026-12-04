/* nmo34 2026-12-03: nearmiss 24 off (size 0x124 vs 0x11c). Swing_DLL.xex 0x887EC7A0 (LTCG /Oc): release the job, erasing it
 * from the 8-byte element vector at +0x18 (copy loop) and freeing it.
 * Blocker: the erase copy loop has an extra mr r10,r9 (same as 887F20D0), and the branch layout before it is 8 bytes longer.
 * Tried jr-jr_h; the permuter's best is this source.
 * Check: TS4_MATCHING_DIR=$PWD/work/matching-b215 python3 tools/fn_check_ltcg.py <this file> ts4_job_release_887EC7A0=0x887EC7A0 --flags /Oc
 */
typedef unsigned int u32;
struct Q5sNmo34JrEl { u32 a, b; };

struct Q5sNmo34JrVec {
    Q5sNmo34JrEl *first, *last;
};
struct Q5sNmo34JrJob { char pad[0x14]; Q5sNmo34JrVec v; };
struct Q5sNmo34JrSlot { u32 id; u32 f4; Q5sNmo34JrJob *job; u32 fc, f10; };
struct Q5sNmo34JrSlotVec {
    Q5sNmo34JrSlot *volatile first;
    Q5sNmo34JrSlot *volatile last;
    u32 size() const { return last - first; }
    Q5sNmo34JrSlot &operator[](u32 i) const { return first[i]; }
};
struct Q5sNmo34JrSelf { char pad[0x30]; Q5sNmo34JrSlotVec slots; };
extern "C" void ts4_destroy_owned_object(void *p);
extern "C" void ts4_tsu_cleanup_end(void *p);
static inline Q5sNmo34JrEl *q5s_nmo34_jr_move(Q5sNmo34JrEl *first, Q5sNmo34JrEl *last, Q5sNmo34JrEl *dest)
{
    for (int n = last - first; n > 0; --n, ++first, ++dest) { dest->a = first->a; dest->b = first->b; }
    return dest;
}
static inline void q5s_nmo34_jr_erase(Q5sNmo34JrVec *v, Q5sNmo34JrEl *first, Q5sNmo34JrEl *last)
{
    v->last = q5s_nmo34_jr_move(last, v->last, first);
}
extern "C" void ts4_job_release_887EC7A0(Q5sNmo34JrSelf *self, Q5sNmo34JrJob *job)
{ Q5sNmo34JrJob* job_82 = job; 
    for (Q5sNmo34JrSlot *s = self->slots.first; s != self->slots.last; ++s) {
        if (s->job == job_82) {
            u32 h = s->id;
            u32 idx = h & 0x3FFF;
            bool ok = idx < self->slots.size() && self->slots[idx].id == h;
            if (ok == true) self->slots[idx].id = 0;
        }
    }
    if (job_82) {
        q5s_nmo34_jr_erase(&job_82->v, job->v.first, job_82->v.last);
        if (job_82->v.first) ts4_destroy_owned_object(job->v.first);
        ts4_tsu_cleanup_end(job_82);
    }
}
