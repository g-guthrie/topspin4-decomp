/* nmo31: allocate an event for a message (name, target, arg) and post it on the owner queue at +0x34C. LTCG route, no context. */
typedef unsigned int u32;

typedef struct Q5sNmo31Ev_Pay { u32 name; u32 target; int a; int b; int c; float value; } Q5sNmo31Ev_Pay;
typedef struct Q5sNmo31Ev_Rec { u32 name; u32 size; Q5sNmo31Ev_Pay *pay; } Q5sNmo31Ev_Rec;
typedef struct Q5sNmo31Ev_Pair { int first; int second; } Q5sNmo31Ev_Pair;
typedef struct Q5sNmo31Ev_Msg { u32 f0; u32 name; u32 target; int c; } Q5sNmo31Ev_Msg;
typedef struct Q5sNmo31Ev_Self { char pad[0x34c]; void *queue; } Q5sNmo31Ev_Self;

extern Q5sNmo31Ev_Rec *ts4_event_alloc_88181240(void *q, u32 name, Q5sNmo31Ev_Pair extra);
extern void ts4_loop_get_u32_off8_8861DDB0(void *q, Q5sNmo31Ev_Rec *e);
extern const float lbl_8814B910;

u32 ts4_evt_post_msg_887D7608(Q5sNmo31Ev_Self *s, Q5sNmo31Ev_Msg *m)
{
    Q5sNmo31Ev_Pair z;
    Q5sNmo31Ev_Rec *e;
    Q5sNmo31Ev_Pay *p;
    z.first = 0;
    z.second = 0;
    e = ts4_event_alloc_88181240(s->queue, m->name, z);
    p = e->pay;
    p->name = m->name;
    p->target = m->target;
    p->a = 0;
    p->b = 0;
    p->c = m->c;
    p->value = lbl_8814B910;
    ts4_loop_get_u32_off8_8861DDB0(s->queue, e);
    return 1;
}
