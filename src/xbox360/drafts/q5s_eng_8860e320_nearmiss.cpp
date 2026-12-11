/* nearmiss: ~15 off (fn_check_ltcg /Oc, pp1_pool_primer context); concrete blocker: the target loads begin (+0x24) before
 * end (+0x28) for size() and then emits a CL1 'clrrwi r11,r8,0' copy as the base of the touched store; ours loads end first
 * and reuses the register. perm_auto (-j 1) stayed at baseline 23; hidden-return-struct forms swap r29/r30. */
typedef unsigned char u8;
typedef unsigned int u32;
struct Ts4FsLock { virtual void s0(); virtual void Lock(); virtual void Unlock(); };
struct Ts4FsEntry { char pad_000[0x200]; u32 key; u32 pad_204; u32 value; char pad_20c[8]; u8 touched; };
struct Ts4FsResult { u32 v; Ts4FsResult() : v(0) {} };
struct Ts4FsTable {
    char pad_000[0x24];
    Ts4FsEntry **begin;      /* +0x24 */
    Ts4FsEntry **end;        /* +0x28 */
    char pad_02c[0x2dd0 - 0x2c];
    Ts4FsLock lock;          /* +0x2DD0 */
    int size() const { return end - begin; }
    Ts4FsEntry *at(int i) const { return begin[i]; }
};
extern "C" u32 *ts4_fs_lookup(u32 *out, Ts4FsTable *t, u32 key, u8 touch)
{
    t->lock.Lock();
    int n = t->size();
    *out = 0;
    for (int i = 0; i < n; ++i) {
        if (t->at(i)->key == key) {
            Ts4FsEntry *e = t->at(i);
            *out = e->value;
            if (touch)
                e->touched = 1;
            break;
        }
    }
    t->lock.Unlock();
    return out;
}
