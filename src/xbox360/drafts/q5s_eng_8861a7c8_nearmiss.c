/* nmo5 2026-12-02: still 3 off (plain and LTCG explicit auto-context); tried v before/after last/first loads (6 orders), last via pointer-to-field (lever N), &child pointer local, find helper, /O2; /O1,/Os 55 off. */
/* nearmiss: 3 off; target schedules stw r6,0x8c(r1) and addi r3,r3,0x24 before lwz r10,0x28(r11) (instruction scheduling of first load); perm_auto --targeted 286 candidates found nothing, C++ member form 64 off. */
/* 0x8861A7C8: attach a child to a service's child list (vector of pointers at +0x24). If an entry whose +4 field
 * equals parent exists, insert before it (before != 0) or after it; otherwise append (append != 0) or insert at the
 * front. Called from ts4_load_archive_88626AE8. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifndef _MSC_VER
#define __forceinline inline
#endif

typedef struct EngChild { u32 k0; void *parent; } EngChild;
typedef struct EngPVec { EngChild **first; EngChild **last; EngChild **end; } EngPVec;
typedef struct EngChildSvc { char pad[0x24]; EngPVec kids; } EngChildSvc;

extern EngChild **ts4_wvec_insert_8817ED58(EngPVec *v, EngChild **pos, EngChild **val);
extern void ts4_vector_realloc_insert_8817F4E8(EngPVec *v, EngChild **pos, EngChild **val, u32 n);

static __forceinline EngChild **eng_child_find(EngChild **it, EngChild **last, void *parent)
{
    for (; last != it; ++it) {
        if (parent == (*it)->parent) break;
    }
    return it;
}

void ts4_child_attach_8861A7C8(EngChildSvc *self, void *parent, u8 before, EngChild *child, u8 append)
{
    EngChild **last = self->kids.last;
    EngChild **it = self->kids.first;
    EngPVec *v = &self->kids;
    for (; last != it; ++it) {
        if (parent == (*it)->parent) break;
    }
    if (last != it) {
        if (before) ts4_wvec_insert_8817ED58(v, it, &child);
        else ts4_wvec_insert_8817ED58(v, it + 1, &child);
        return;
    }
    if (append) {
        EngChild **e = v->end;
        EngChild **p = v->last;
        if (p != e) {
            if (p != 0) *p = child;
            v->last++;
        } else {
            ts4_vector_realloc_insert_8817F4E8(v, p, &child, 1);
        }
    } else {
        ts4_wvec_insert_8817ED58(v, v->first, &child);
    }
}
