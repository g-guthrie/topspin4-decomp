/* Swing_DLL.xex 0x887F1D18 (0xfc, LTCG /Oc): re-notify every key of the current entry: the entry (+0xe0) holds a
 * self-relative link (+4, -1 = none) to a self-relative u32 key array {off, n}; for each key, look the entry up
 * (fn_887F0CA0), notify slot 0x18 with flag (i == 0) when it has an id, and make it the current entry.
 * Levers: the count test re-reads the link through self->cur and a C++ member get() on the link (gives the late-CSE
 * clrrwi copy and the off-first add); begin/end re-read the link offset (volatile read); the i == 0 flag is written as
 * the call in both if/else arms (li 1 / beq / li 0 right before bctrl).
 * Check: fn_check_ltcg.py <this> ts4_kr_refresh_887F1D18=0x887F1D18 --flags /Oc */
typedef unsigned int u32;
struct Q5sNmo33KrArr { int off; u32 n; };
struct Q5sNmo33KrRel { int off; Q5sNmo33KrArr *get() { return (Q5sNmo33KrArr *)((char *)this + off); } };
typedef struct Q5sNmo33KrEnt { char pad[4]; Q5sNmo33KrRel rel; char p8[8]; int id; } Q5sNmo33KrEnt;
typedef struct Q5sNmo33KrVt { void *s[6]; void (*s18)(void *, int, int, int, int); } Q5sNmo33KrVt;
typedef struct Q5sNmo33KrObj { Q5sNmo33KrVt *vt; char pad[0xe0 - 4]; Q5sNmo33KrEnt *cur; } Q5sNmo33KrObj;
extern "C" Q5sNmo33KrEnt *fn_887F0CA0(void *, const u32 *);
static __inline Q5sNmo33KrArr *q5s_nmo33_kr_arr(Q5sNmo33KrRel *r)
{
    return (Q5sNmo33KrArr *)((char *)r + *(volatile int *)&r->off);
}
static __inline u32 *q5s_nmo33_kr_begin(Q5sNmo33KrArr *a)
{
    u32 *p = 0;
    if (a->off != -1)
        p = (u32 *)((char *)a + a->off);
    return p;
}
static __inline u32 *q5s_nmo33_kr_end(Q5sNmo33KrArr *a)
{
    u32 *p = 0;
    if (a->off != -1)
        p = (u32 *)((char *)a + a->off) + a->n;
    return p;
}
extern "C" void ts4_kr_refresh_887F1D18(Q5sNmo33KrObj *self)
{
    Q5sNmo33KrRel *r;
    u32 *it;
    u32 *end;
    int i;
    if (!self->cur)
        return;
    r = &self->cur->rel;
    if (r->off == -1)
        return;
    if (!(self->cur->rel.get()->n > 0))
        return;
    it = q5s_nmo33_kr_begin(q5s_nmo33_kr_arr(r));
    end = q5s_nmo33_kr_end(q5s_nmo33_kr_arr(r));
    i = 0;
    for (; it != end; it++, i++) {
        Q5sNmo33KrEnt *e = fn_887F0CA0(self, it);
        if (e && e->id != -1) {
            if (i == 0)
                self->vt->s18(self, e->id, 1, 0, 0);
            else
                self->vt->s18(self, e->id, 0, 0, 0);
        }
        self->cur = e;
    }
}
