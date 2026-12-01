/* World subsystem, round 5: body-hit lookup across scene actors (LTCG, /Oc). */
#include "include/ts4/ts4.h"
typedef unsigned int u32; typedef unsigned char u8;
typedef struct Q5R5Body { char p0[0x24]; u32 id; } Q5R5Body;
typedef struct Q5R5Link { char p0[8]; Q5R5Body *body; u32 tag; } Q5R5Link;
struct Q5R5Iface;
typedef struct Q5R5Info { char p0[0xc]; u32 tag; } Q5R5Info;
typedef struct Q5R5IfaceVt { void *s[19]; Q5R5Info *(*info)(struct Q5R5Iface *, int); } Q5R5IfaceVt;
typedef struct Q5R5Iface { Q5R5IfaceVt *vt; } Q5R5Iface;
typedef struct Q5R5Actor { char p0[8]; Q5R5Iface iface; char pc[0x25c]; Q5R5Link **lb, **le; } Q5R5Actor;
typedef struct Q5R5Scene { char p0[0x1c]; Q5R5Actor **ab, **ae; } Q5R5Scene;
typedef struct Q5R5Hit { u32 kind; u32 tag; u32 id; Q5R5Body *body; Q5R5Link *link; u32 link_tag; } Q5R5Hit;
static __inline Q5R5Link *q5r5_find_link(Q5R5Actor *a, u32 id)
{
    Q5R5Link **e = a->le, **it;
    Q5R5Link *r = 0;
    for (it = a->lb; e != it; it++)
        if (id == (*it)->body->id) {
            r = *it;
            break;
        }
    return r;
}
u8 ts4_world_find_body_hit(Q5R5Scene *s, u32 id, Q5R5Hit *out)
{
    Q5R5Actor **e = s->ae;
    u8 found = 0;
    Q5R5Actor **it;
    for (it = s->ab; it != e; it++) {
        Q5R5Link *l = q5r5_find_link(*it, id);
        if (l) {
            Q5R5Body *b = l->body;
            if (b) {
                Q5R5Link *l2;
                out->kind = 0x3cb779b9;
                out->tag = (*it)->iface.vt->info(&(*it)->iface, 0)->tag;
                out->id = b->id;
                out->body = b;
                l2 = q5r5_find_link(*it, id);
                out->link = l2;
                if (l2)
                    out->link_tag = l2->tag;
                else
                    out->link_tag = 0;
                found = 1;
            }
        }
    }
    return found;
}
