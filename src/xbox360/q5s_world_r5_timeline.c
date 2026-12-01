/* World subsystem, round 5: delta-timed event list insert (LTCG, /Oc). */
#include "include/ts4/ts4.h"
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5R5TNode { struct Q5R5TNode *next, *prev; short dt; } Q5R5TNode;
typedef struct Q5R5TEvt { short dt; } Q5R5TEvt;
typedef struct Q5R5TList { Q5R5TNode *head; } Q5R5TList;
typedef struct Q5R5TOwner { char p0[0x9c]; Q5R5TList lists[1]; } Q5R5TOwner;
typedef struct Q5R5Heap { char p0[0x24]; void *fallback; } Q5R5Heap;
extern Q5R5Heap *lbl_88D45B38;
extern void *ts4_find_range_owner_8860D360(Q5R5Heap *h, void *p);
extern void ts4_node_visit_8860DBC8(void *h, void *p);
extern void fn_885651F8(void *p);
extern void *ts4_list_insert_before_head_8817E3C0(Q5R5TList *l, const Q5R5TEvt *e);
void ts4_world_timeline_insert(Q5R5TOwner *o, Q5R5TEvt *ev, unsigned char idx)
{
    Q5R5TList *l = &o->lists[idx];
    Q5R5TNode *n;
    for (n = l->head->next; n != l->head; n = n->next) {
        if (n->dt > ev->dt) {
            Q5R5TNode *end = l->head;
            Q5R5TNode *m = n;
            Q5R5Heap *h;
            if (m == end) break;
            h = lbl_88D45B38;
            do {
                Q5R5TNode *cur = m;
                m = m->next;
                {
                    Q5R5TNode *nx = cur->next, *pv = cur->prev;
                    pv->next = nx;
                    nx->prev = pv;
                }
                if (h) {
                    void *ow = ts4_find_range_owner_8860D360(h, cur);
                    if (ow) {
                        ts4_node_visit_8860DBC8(ow, cur);
                        h = lbl_88D45B38;
                    } else {
                        ts4_node_visit_8860DBC8(h->fallback, cur);
                        h = lbl_88D45B38;
                    }
                } else fn_885651F8(cur);
            } while (m != end);
            break;
        }
        {
            short d = n->dt;
            ev->dt -= d;
        }
    }
    ts4_list_insert_before_head_8817E3C0(l, ev);
}
