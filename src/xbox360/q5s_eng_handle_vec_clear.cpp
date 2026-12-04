/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): release and clear a vector of 16-byte handle entries (eng subsystem,
 * Q5S round 3; callers me_ts4_match_state_teardown_886B0F18.c, w7c_a.c). Walks the vector from the back
 * twice: first calling virtual slot 5 through the MSVC vcall thunk (??_9TS4VcallClass88271E68@@$BBE@AA),
 * then deleting each handle (slot 0 with flags 1), and finally erases [begin, end).
 * Route: LTCG (/Oc), context src/xbox360/pp1_pool_primer.c. Spec: work/specs/Q5S/q5s_eng_handle_vec_clear.json.
 *
 * Signed address walk as in hkb_release_handles.cpp. The erase is the inline vector erase/copy
 * (`n = v->end - last` is not folded to 0); the element copy must be field by field (lbz/stb first).
 */
class TS4VcallClass88271E68 {
public:
    virtual void slot_000();
    virtual void slot_001();
    virtual void slot_002();
    virtual void slot_003();
    virtual void slot_004();
    virtual void slot_005();
    virtual void slot_006();
    virtual void slot_007();
    virtual void slot_008();
    virtual void slot_009();
    virtual void slot_00a();
    virtual void slot_00b();
    virtual void slot_00c();
    virtual void slot_00d();
    virtual void slot_00e();
    virtual void slot_00f();
};
struct Ts4HOwned { virtual void Delete(int flags); };   /* slot 0: scalar deleting destructor */
typedef long Ts4Addr;
struct Ts4HEnt { unsigned char b; int x; int y; void *h; };   /* 16 bytes, handle at +0xC */
struct Ts4HVec { Ts4HEnt *begin; Ts4HEnt *end; };
static inline Ts4HEnt *hent_copy(const Ts4HEnt *first, const Ts4HEnt *last, Ts4HEnt *dest)
{
    for (int n = last - first; 0 < n; --n, ++dest, ++first)
        { dest->b = first->b; dest->x = first->x; dest->y = first->y; dest->h = first->h; }
    return dest;
}
static inline void hvec_erase(Ts4HVec *v, Ts4HEnt *first, Ts4HEnt *last)
{
    Ts4HEnt *d = hent_copy(last, v->end, first);
    v->end = d;
}
/* Swing_DLL.xex 0x8826B328 */
extern "C" void ts4_handle_vec_release_clear_8826B328(Ts4HVec *v)
{
    Ts4Addr first = (Ts4Addr)v->begin;
    Ts4Addr it;
    for (it = (Ts4Addr)v->end; it != first; it -= 0x10) {
        TS4VcallClass88271E68 *h = *(TS4VcallClass88271E68 **)(it - 4);
        if (h) (h->*(&TS4VcallClass88271E68::slot_005))();
    }
    first = (Ts4Addr)v->begin;
    for (it = (Ts4Addr)v->end; it != first; it -= 0x10) {
        Ts4HOwned *h = *(Ts4HOwned **)(it - 4);
        if (h) h->Delete(1);
    }
    hvec_erase(v, v->begin, v->end);
}
