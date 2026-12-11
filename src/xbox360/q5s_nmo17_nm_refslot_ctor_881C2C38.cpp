/* 0x881C2C38: constructor of a small record holding a manager reference. It zeroes the first word, takes the
 * reference from the manager returned by fn_881519D0 (virtual slot +0x10, plus 0x10), zeroes a three-word
 * {begin, end, capacity} span, clears the 4-bit kind field at the top of +0x18 and sets +0x14 to 0.0f
 * (g_ts4_event_value). The span is a member with its own constructor; written as plain members of the
 * record, the +0x18 load is scheduled above the span stores. LTCG route, /Oc. */
struct Q5sNmo17RsMgr;
struct Q5sNmo17RsMgrVtbl {
    void *slot[4];
    char *(*get)(Q5sNmo17RsMgr *self); /* +0x10 */
};
struct Q5sNmo17RsMgr {
    const Q5sNmo17RsMgrVtbl *vt;
};
extern "C" Q5sNmo17RsMgr *fn_881519D0(void);
extern "C" const float g_ts4_event_value; /* 0.0f */

struct Q5sNmo17RsRef {
    char *p;
    Q5sNmo17RsRef()
    {
        Q5sNmo17RsMgr *m = fn_881519D0();
        p = m->vt->get(m) + 0x10;
    }
};

struct Q5sNmo17RsSpan {
    unsigned int begin, end, cap;
    Q5sNmo17RsSpan() : begin(0), end(0), cap(0) {}
};

struct Q5sNmo17RefSlot {
    unsigned int f0;      /* +0x00 */
    Q5sNmo17RsRef ref;    /* +0x04 */
    Q5sNmo17RsSpan span;  /* +0x08 */
    float value;          /* +0x14 */
    unsigned int kind : 4; /* +0x18, top four bits */
    unsigned int rest : 28;
    Q5sNmo17RefSlot();
};

Q5sNmo17RefSlot::Q5sNmo17RefSlot() : f0(0), value(g_ts4_event_value)
{
    kind = 0;
}
