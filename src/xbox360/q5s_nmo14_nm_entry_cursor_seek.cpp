/* 0x881E1520: position an entry cursor at index idx. The cursor keeps
 * the owner, a LuaObject and the index. When the owner is script-backed
 * (flag 0x20 in byte +0x7D) the owner's table (0x881E13E8) is fetched,
 * element idx+1 is assigned into the cursor's LuaObject, the index is set
 * to -1 and the result is whether that element is a table (type 5).
 * Otherwise the index is kept when it is below the owner's entry count
 * (0x881E1480), else it becomes -1; returns whether it was in range.
 * Route: LTCG, /Oc. The table temporary is zero-initialized (w0, w1, state,
 * tt, value, in that order); the element temporary is not. */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5sNmo14EcObj;
extern "C" void ts4_lua_ref_reset_881B19A0(Q5sNmo14EcObj *o);
extern "C" void ts4_lua_ref_attach_881B18E0(Q5sNmo14EcObj *o, void *state, void *tv);
struct Q5sNmo14EcTv {
    int tt;
    u32 pad;
    u32 lo;
    u32 hi;
};
struct Q5sNmo14EcObj {
    u32 w0;
    u32 w1;
    Q5sNmo14EcTv v;   /* +0x08 */
    void *state;      /* +0x18 */
    u32 w7;
    Q5sNmo14EcObj() {}
    explicit Q5sNmo14EcObj(int) { w0 = 0; w1 = 0; state = 0; v.tt = 0; v.lo = 0; }
    ~Q5sNmo14EcObj() { ts4_lua_ref_reset_881B19A0(this); }
    Q5sNmo14EcObj &operator=(const Q5sNmo14EcObj &o)
    {
        ts4_lua_ref_reset_881B19A0(this);
        ts4_lua_ref_attach_881B18E0(this, o.state, (void *)&o.v);
        return *this;
    }
};
struct Q5sNmo14EcSelf {
    u8 pad0[0x7D];
    u8 flags7d;   /* +0x7D */
};
struct Q5sNmo14EcIter {
    Q5sNmo14EcSelf *owner;  /* +0x00 */
    Q5sNmo14EcObj obj;      /* +0x04 */
    int idx;                /* +0x24 */
};
extern "C" void ts4_call_seq_u32_off1c_881E13E8(Q5sNmo14EcSelf *self, Q5sNmo14EcObj *out);
extern "C" Q5sNmo14EcObj *ts4_call_seq_u32_off10_88837820(Q5sNmo14EcObj *out, Q5sNmo14EcObj *t, int idx);
extern "C" int ts4_if_call_seq_u8_off7d_881E1480(Q5sNmo14EcSelf *self);

extern "C" u8 ts4_entry_cursor_seek_881E1520(Q5sNmo14EcSelf *self, int idx, Q5sNmo14EcIter *it)
{
    it->owner = self;
    if (self->flags7d & 0x20) {
        Q5sNmo14EcObj t(0);
        ts4_call_seq_u32_off1c_881E13E8(self, &t);
        {
            Q5sNmo14EcObj e;
            it->obj = *ts4_call_seq_u32_off10_88837820(&e, &t, idx + 1);
        }
        it->idx = -1;
        return it->obj.v.tt == 5;
    }
    if (idx < ts4_if_call_seq_u8_off7d_881E1480(self)) {
        it->idx = idx;
        return 1;
    }
    it->idx = -1;
    return 0;
}
