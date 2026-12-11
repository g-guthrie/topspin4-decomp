/* q5s anlz 0x887F79B0: re-run pass. Calls vslot 0x34 (self, 0, i) for each nonzero entry of the int vector at
 * +0x14/+0x18, zero-fills the "done" int vector at +0x38/+0x3C, then for every group (12-byte vectors at
 * +0x50/+0x54) runs each node whose done slot (index node+0x8, 1-based) is still clear: update (slot 3, ORed into
 * the u8 result) then commit (slot 4), marking the slot; the group is then cleared with the inlined erase(begin,end)
 * (memmove fn_88562DC0 of the empty tail). Returns whether any update reported a change.
 * Plain route, /Oc. Codegen: cached loop ends compared `end != it`; the fill reads first/last through one
 * `int **` and re-reads first through a volatile view for the memset pointer; the erase result goes through
 * its own local so the begin pointer stays in r11. */
typedef unsigned int u32;
typedef unsigned char u8;

void *ts4_memset(void *dst, int c, u32 n);
void *fn_88562DC0(void *dst, const void *src, u32 n); /* memmove */

typedef struct Q5sAnlzRedoNode Q5sAnlzRedoNode;
typedef struct Q5sAnlzRedoNodeVt {
    void *slot0[3];
    u8 (*update)(Q5sAnlzRedoNode *self);
    void (*commit)(Q5sAnlzRedoNode *self);
} Q5sAnlzRedoNodeVt;
struct Q5sAnlzRedoNode {
    const Q5sAnlzRedoNodeVt *vt;
    u32 pad04;
    int index;
};

typedef struct Q5sAnlzRedoGroup {
    Q5sAnlzRedoNode **first;
    Q5sAnlzRedoNode **last;
    Q5sAnlzRedoNode **end;
} Q5sAnlzRedoGroup;

typedef struct Q5sAnlzRedo Q5sAnlzRedo;
typedef struct Q5sAnlzRedoVt {
    void *slot0[13];
    void (*reset)(Q5sAnlzRedo *self, int a, int i);
} Q5sAnlzRedoVt;
struct Q5sAnlzRedo {
    const Q5sAnlzRedoVt *vt;
    u8 pad04[0x10];
    int *flags_first;
    int *flags_last;
    u8 pad1c[0x1c];
    int *done_first;
    int *done_last;
    u8 pad40[0x10];
    Q5sAnlzRedoGroup *groups_first;
    Q5sAnlzRedoGroup *groups_last;
};

static Q5sAnlzRedoNode **q5s_anlz_redo_erase(Q5sAnlzRedoGroup *g, Q5sAnlzRedoNode **where, Q5sAnlzRedoNode **last)
{
    Q5sAnlzRedoNode **res;
    if (last != g->last) {
        u32 n = (u32)((char *)g->last - (char *)last);
        res = (Q5sAnlzRedoNode **)((char *)fn_88562DC0(where, last, n) + n);
    } else {
        res = where;
    }
    g->last = res;
    return where;
}

u8 ts4_anlz_redo_groups_887F79B0(Q5sAnlzRedo *self)
{
    u8 result = 0;
    int i = 0;
    int *p, *pe;
    Q5sAnlzRedoGroup *g, *ge;

    pe = self->flags_last;
    for (p = self->flags_first; pe != p; ++p, ++i) {
        if (*p != 0)
            self->vt->reset(self, 0, i);
    }
    {
        int **pv = &self->done_first;
        int *b = pv[0];
        int *e = pv[1];
        if (b != e)
            ts4_memset(*(int *volatile *)pv, 0, (u32)(e - b) * 4);
    }
    ge = self->groups_last;
    for (g = self->groups_first; ge != g; ++g) {
        Q5sAnlzRedoNode **it, **ie;
        ie = g->last;
        for (it = g->first; ie != it; ++it) {
            Q5sAnlzRedoNode *n = *it;
            int *slot = &self->done_first[n->index] - 1;
            if (*slot == 0) {
                result = n->vt->update(n) || result;
                n->vt->commit(n);
                *slot = 1;
            }
        }
        q5s_anlz_redo_erase(g, g->first, g->last);
    }
    return result;
}
