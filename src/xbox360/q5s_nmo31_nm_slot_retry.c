/* 0x887DF420: resolve two object slots (filling empty slots with the object)
 * and call the pair handler; if the handler fails and a second object was
 * given, retry once with the second object alone. Matched on the LTCG route
 * with /Oc. Key form: compute the first slot into a local before the second
 * (the inline call order in the argument list evaluates right-to-left). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo31SbObj { char pad[0x60]; u32 idx; } Q5sNmo31SbObj;
typedef struct Q5sNmo31SbSlot { u32 f0; Q5sNmo31SbObj *obj; u32 f8, fc; } Q5sNmo31SbSlot;
typedef struct Q5sNmo31SbSelf { Q5sNmo31SbSlot slots[1]; } Q5sNmo31SbSelf;
extern u8 fn_887DD8D8(Q5sNmo31SbSelf *s, void *a, void *b, Q5sNmo31SbObj **p, Q5sNmo31SbObj **q, void *x);

static Q5sNmo31SbObj **q5s_nmo31_sb_slot(Q5sNmo31SbSelf *s, Q5sNmo31SbObj *o)
{
    if (!o)
        return 0;
    if (!s->slots[o->idx].obj)
        s->slots[o->idx].obj = o;
    return &s->slots[o->idx].obj;
}

void ts4_slot_retry_887DF420(Q5sNmo31SbSelf *s, void *a, void *b, Q5sNmo31SbObj *p, Q5sNmo31SbObj *q, void *x)
{
    for (;;) {
        Q5sNmo31SbObj **ps = q5s_nmo31_sb_slot(s, p);
        Q5sNmo31SbObj **qs = q5s_nmo31_sb_slot(s, q);
        u8 r = fn_887DD8D8(s, a, b, ps, qs, x);
        if (!q || r)
            break;
        p = q;
        q = 0;
    }
}
