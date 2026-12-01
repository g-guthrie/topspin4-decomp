/* World subsystem, round 4 (LTCG route, /Oc): slot table release.
 * Check: python3 tools/fn_check_ltcg.py <abs path>/src/xbox360/q5s_world_r4_slot_release.cpp
 *        ts4_slot_release_888C9940=0x888C9940 --flags /Oc --auto-context
 * The vector bounds use an inline size() and an operator[] returning a reference: that reproduces the target's
 * clrrwi copy of begin (matching-tips, "Vector size()"). */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5W4IdSlot { int id; };
struct Q5W4Stat;

template <class T> struct Q5W4PtrVec {
    T **first; T **last; T **cap;
    u32 size() const { return (u32)(last - first); }
    T *&operator[](u32 i) { return first[i]; }
};

struct Q5W4SlotTables {
    char pad[0xac];
    Q5W4PtrVec<Q5W4IdSlot> ids;     /* +0xac: per-slot id records */
    Q5W4PtrVec<Q5W4Stat> stats;     /* +0xb8: per-slot stats objects */
    char padc4[0x1531 - 0xc4];
    u8 dirty;                       /* +0x1531 */
};

extern "C" void ts4_set_state_4_8887C9A8(Q5W4Stat *t);

/* Swing_DLL.xex 0x888C9940: release slot idx: set its id record to -1, put its stats object back to state 4
 * (each only when idx is inside that vector), then mark the tables dirty (+0x1531). */
extern "C" void ts4_slot_release_888C9940(Q5W4SlotTables *self, u32 idx)
{
    if (idx < self->ids.size())
        self->ids[idx]->id = -1;
    if (idx < self->stats.size())
        ts4_set_state_4_8887C9A8(self->stats[idx]);
    self->dirty = 1;
}
