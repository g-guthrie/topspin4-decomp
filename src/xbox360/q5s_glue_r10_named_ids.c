/*
 * glue: hand a self-relative list of named ids to a service (Swing_DLL.xex 0x887EAB90).
 */
typedef unsigned int u32;

#ifdef _MSC_VER
extern char *strcpy(char *, const char *);
#pragma intrinsic(strcpy)
#else
#include <string.h>
#endif

/* List entry: id and a self-relative name (-1 = none). */
typedef struct Q5sGlueNiEntry {
    u32 id;                       /* +0x00 887EAB90 */
    int name;                     /* +0x04 887EAB90 */
} Q5sGlueNiEntry;

/* Self-relative entry list followed by the hash of the receiving service. */
typedef struct Q5sGlueNiList {
    int offset;                   /* +0x00 887EAB90 (-1 = empty) */
    int count;                    /* +0x04 887EAB90 */
    char pad08[4];
    u32 service;                  /* +0x0C 887EAB90 */
} Q5sGlueNiList;

/* Element handed to the service: name text and id. */
typedef struct Q5sGlueNiItem {
    char name[0x200];             /* +0x000 887EAB90 */
    u32 id;                       /* +0x200 887EAB90 */
} Q5sGlueNiItem;

typedef struct Q5sGlueNiVec {
    Q5sGlueNiItem *first;
    Q5sGlueNiItem *last;
    Q5sGlueNiItem *cap;
} Q5sGlueNiVec;

typedef struct Q5sGlueNiSvc Q5sGlueNiSvc;
typedef struct Q5sGlueNiSvcVtbl {
    void *slot0;
    void (*set_items)(Q5sGlueNiSvc *self, Q5sGlueNiVec *items); /* +0x04 887EAB90 */
} Q5sGlueNiSvcVtbl;
struct Q5sGlueNiSvc {
    Q5sGlueNiSvcVtbl *vt;
};

extern Q5sGlueNiSvc *ts4_find_service(u32 hash);
extern Q5sGlueNiItem *ts4_vector_emplace_back_881B9270(Q5sGlueNiVec *v);
extern void ts4_vec204_move_tail_881B9148(Q5sGlueNiVec *v);
extern void ts4_destroy_owned_object(void *owned);
extern const char lbl_880C1320[]; /* "" */

static __inline Q5sGlueNiEntry *q5s_glue_ni_begin(Q5sGlueNiList *l)
{
    Q5sGlueNiEntry *r = 0;
    if (l->offset != -1)
        r = (Q5sGlueNiEntry *)((char *)l + l->offset);
    return r;
}

static __inline Q5sGlueNiEntry *q5s_glue_ni_end(Q5sGlueNiList *l)
{
    Q5sGlueNiEntry *r = 0;
    if (l->offset != -1)
        r = (Q5sGlueNiEntry *)((char *)l + (l->count * 8 + l->offset));
    return r;
}

/* Text of a self-relative name, "" when absent. */
static __inline const char *q5s_glue_ni_text(const int *rel)
{
    return *rel != -1 ? (const char *)rel + *rel : lbl_880C1320;
}

/* 0x887EAB90: copy every {id, name} entry into a vector of 0x204-byte items and pass it to the service
 * named by the list (virtual slot 1). */
void ts4_named_ids_send_887EAB90(Q5sGlueNiList *list)
{
    Q5sGlueNiSvc *svc = ts4_find_service(list->service);
    if (svc) {
        Q5sGlueNiVec items;
        Q5sGlueNiEntry *it;
        Q5sGlueNiEntry *end;
        items.first = 0;
        items.last = 0;
        items.cap = 0;
        end = q5s_glue_ni_end(list);
        for (it = q5s_glue_ni_begin(list); it != end; it++) {
            Q5sGlueNiItem *item = ts4_vector_emplace_back_881B9270(&items);
            const char *name;
            item->id = it->id;
            name = q5s_glue_ni_text(&it->name);
            strcpy(item->name, name);
        }
        svc->vt->set_items(svc, &items);
        ts4_vec204_move_tail_881B9148(&items);
        if (items.first)
            ts4_destroy_owned_object(items.first);
    }
}
