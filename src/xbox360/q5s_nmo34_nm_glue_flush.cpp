/* Swing_DLL.xex 0x887EB080 (0xe8, LTCG /Oc): Q5sNmo34GsOwner::flush. Under the embedded lock at +0x24 (vt slots 1/2), enter each pending glue node (vector at +0x48) with ts4_glue_node_enter_887EAFF8; nodes that are entered (returns 1) are destroyed through vt slot 0 (flag 1) and erased, the rest are kept and flagged. Then steps the list at +0x54 and unlocks; returns whether any node was kept. Lever: erase through an inline move(first,last,dest) helper (move(p+1,last,p); last--) gives the p/p+1 register pair. */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5sNmo34GsLock { virtual void v0(); virtual void lock(); virtual void unlock(); };
struct Q5sNmo34GsNode { virtual void destroy(u32 f); };
extern "C" void *fn_88562DC0(void *dst, const void *src, u32 n);
struct Q5sNmo34GsVec {
    Q5sNmo34GsNode **first; Q5sNmo34GsNode **last; Q5sNmo34GsNode **cap;
    static Q5sNmo34GsNode **move(Q5sNmo34GsNode **f, Q5sNmo34GsNode **l, Q5sNmo34GsNode **d)
    {
        if (f != l) fn_88562DC0(d, f, (u32)((char *)l - (char *)f));
        return d + (l - f);
    }
    Q5sNmo34GsNode **erase(Q5sNmo34GsNode **p)
    {
        move(p + 1, last, p);
        last--;
        return p;
    }
};
struct Q5sNmo34GsOwner;
extern "C" bool ts4_glue_node_enter_887EAFF8(Q5sNmo34GsOwner *self, Q5sNmo34GsNode *node);
extern "C" void ts4_loop_get_u32_off0_887E9660(void *list);
struct Q5sNmo34GsOwner {
    u8 pad[0x24];
    Q5sNmo34GsLock lock;
    u8 pad28[0x48 - 0x28];
    Q5sNmo34GsVec pending;
    u32 list54;
    bool flush();
};
bool Q5sNmo34GsOwner::flush()
{
    lock.lock();
    bool left = false;
    Q5sNmo34GsNode **p = pending.first;
    while (p != pending.last) {
        if (ts4_glue_node_enter_887EAFF8(this, *p) == 1) {
            if (*p) (*p)->destroy(1);
            p = pending.erase(p);
        } else {
            left = true;
            p++;
        }
    }
    ts4_loop_get_u32_off0_887E9660(&list54);
    lock.unlock();
    return left;
}
