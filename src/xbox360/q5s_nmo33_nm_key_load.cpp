/* nmo33 2026-12-03: 887F1E18 key-list load. Stores the list into self->cur
 * (+0xe0), walks its self-relative u32 key array, resolves each key through
 * fn_887F0CA0 and calls vt slot 0x18 (select) with `first` for index 0.
 * Lever: begin helper is early-return form, end helper is p-init form; any
 * other combination moves begin through a scratch reg (35-44 off).
 * Check: tools/fn_check_ltcg.py src/xbox360/q5s_nmo33_nm_key_load.cpp
 *        ts4_kl_load_887F1E18=0x887F1E18 --flags /Oc
 */
typedef unsigned int u32;
struct Q5sNmo33KlArr { int off; u32 n; };
struct Q5sNmo33KlRel { int off; Q5sNmo33KlArr *get() { return (Q5sNmo33KlArr *)((char *)this + off); } };
struct Q5sNmo33KlEnt { char pad[0x10]; int id; };
struct Q5sNmo33KlVt { void *s[6]; void (*s18)(void *, int, int, int, int); };
struct Q5sNmo33KlObj { Q5sNmo33KlVt *vt; char pad[0xe0 - 4]; Q5sNmo33KlRel *cur; };
extern "C" Q5sNmo33KlEnt *fn_887F0CA0(void *, const u32 *);
static __inline u32 *q5s_nmo33_kl_begin(Q5sNmo33KlArr *a)
{
    if (a->off == -1)
        return 0;
    return (u32 *)((char *)a + a->off);
}
static __inline u32 *q5s_nmo33_kl_end(Q5sNmo33KlArr *a)
{
    u32 *p = 0;
    if (a->off != -1)
        p = (u32 *)((char *)a + a->off) + a->n;
    return p;
}
extern "C" void ts4_kl_load_887F1E18(Q5sNmo33KlObj *self, Q5sNmo33KlRel *list, int first)
{
    u32 *it;
    u32 *end;
    int i;
    if (!list)
        return;
    self->cur = list;
    if (list->off == -1)
        return;
    if (!(self->cur->get()->n > 0))
        return;
    it = q5s_nmo33_kl_begin(self->cur->get());
    end = q5s_nmo33_kl_end(self->cur->get());
    i = 0;
    for (; it != end; it++, i++) {
        Q5sNmo33KlEnt *e = fn_887F0CA0(self, it);
        if (e && e->id != -1) {
            if (i == 0)
                self->vt->s18(self, e->id, first, 0, 0);
            else
                self->vt->s18(self, e->id, 0, 0, 0);
        }
    }
}
