/* nmo34 2026-12-03: nearmiss 2 off (one adjacent swap). Erase via an inline move(first,last,dest) helper
 * (`move(at+1, v->last, at); v->last--;`) fixes the it/it+1 register swap of the anlz draft (4 -> 2 off). Remaining:
 * target `mr r27,r4` (key copy) before `addi r28,r3,0x4c` (&self->jobs); ours the reverse. Tried: jobs-pointer local
 * before/after key, key after it, const key, for-loop, block-scoped last/at, int pads 1-6 in body and in erase helper,
 * inline remove(owners,&owner) helper (2/18 off), C++ member drop() with member vector erase (2 off with key local,
 * 9 without). Check: fn_check_ltcg.py <this> ts4_anlz_drop_owner_887ED808=0x887ED808 --flags /Oc */
/* nmo6 2026-12-02: next=it+1 at loop top with it=next/it++ in else (42 off), a named &self->jobs pointer, continue + ++it form: still 4 off (same two swaps). */
/* nearmiss: 4 off (two adjacent swaps): target copies the owner key (mr r27,r4) before forming &self->jobs (addi r28), and bumps the it+1 induction register before it; stable over key-copy position, inline loop helper, erase-returning-iterator, C++ and perm_auto --targeted (115 candidates, best 4). Plain route; LTCG auto-context is worse. */
/* q5s anlz: submit and drop every queued job owned by `owner`, then remove
 * the owner from the owner list. */
typedef unsigned int u32;

typedef struct Q5sAnlzDrop_Job { char pad[8]; u32 owner; } Q5sAnlzDrop_Job;
typedef struct Q5sAnlzDrop_JobVec { Q5sAnlzDrop_Job **first; Q5sAnlzDrop_Job **last; Q5sAnlzDrop_Job **cap; } Q5sAnlzDrop_JobVec;
typedef struct Q5sAnlzDrop_IdVec { u32 *first; u32 *last; u32 *cap; } Q5sAnlzDrop_IdVec;
typedef struct Q5sAnlzDrop_Self {
    char pad[0x40];
    Q5sAnlzDrop_IdVec owners;
    Q5sAnlzDrop_JobVec jobs;
} Q5sAnlzDrop_Self;

extern void ts4_job_submit_887ED280(Q5sAnlzDrop_Self *self, Q5sAnlzDrop_Job *job);
extern void *fn_88562DC0(void *dst, const void *src, u32 n);
extern u32 *fn_881ABC10(u32 *first, u32 *last, const u32 *value);
extern void ts4_vec_erase_one_881AAE10(Q5sAnlzDrop_IdVec *vec, u32 *at);

static __inline Q5sAnlzDrop_Job **q5s_anlz_drop_move(Q5sAnlzDrop_Job **f, Q5sAnlzDrop_Job **l, Q5sAnlzDrop_Job **d)
{
    if (f != l) fn_88562DC0(d, f, (u32)((char *)l - (char *)f));
    return d + (l - f);
}
static __inline void q5s_anlz_drop_erase(Q5sAnlzDrop_JobVec *v, Q5sAnlzDrop_Job **at)
{
    q5s_anlz_drop_move(at + 1, v->last, at);
    v->last--;
}

void ts4_anlz_drop_owner_887ED808(Q5sAnlzDrop_Self *self, u32 owner)
{
    u32 key = owner;
    Q5sAnlzDrop_Job **it = self->jobs.first;
    u32 *last;
    u32 *at;
    while (it != self->jobs.last) {
        if ((*it)->owner == key) {
            ts4_job_submit_887ED280(self, *it);
            q5s_anlz_drop_erase(&self->jobs, it);
        } else {
            it++;
        }
    }
    last = self->owners.last;
    at = fn_881ABC10(self->owners.first, last, &owner);
    if (at != last) {
        ts4_vec_erase_one_881AAE10(&self->owners, at);
    }
}
