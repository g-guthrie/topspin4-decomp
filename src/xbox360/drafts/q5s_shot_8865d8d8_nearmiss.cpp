/* nearmiss: 82-84 off (size 0x15c vs 0x150); concrete blocker: the target keeps a late-removed
 * copy of the tracks pointer (clrrwi r10,r4,0) in track A but a real reload lwz 0x118(r3) in track B,
 * and allocates K/flags into r11/r10/r8 so no r31 save is needed. Every form tried (C helpers,
 * C++ RelArr members, unrolled loop over t[2], member check() helper - that one is not inlined)
 * puts the copy on the key count instead and needs r31. Next lever: the original per-track helper
 * signature (see the w5b caller types) and the id-table accessor shape.
 * 0x8865D8D8: returns (ids[front.first_id] != NONE) && (ids[back.last_id] == NONE) for the last
 * active non-empty track of self->tracks (+0x118), id table at self->table (+0x2C) + 0x24.
 * Check: python3 tools/fn_check_ltcg.py <this> '?bound@Owner@@QAA_NXZ=0x8865d8d8' --flags /Oc --auto-context */
#define Q5S_R7_ID_NONE 0x0F6FB110u
struct Key { char pad_00[0x24]; int first_id; int last_id; char pad_2c[4]; };
template <class T> struct RelArr {
    int offset; int count; int capacity;
    T *begin() { return (T *)((char *)this + offset); }
    T *end() { return (T *)((char *)this + offset) + count; }
    bool empty() { return count == 0; }
    T &front() { return *begin(); }
    T &back() { return *(end() - 1); }
    T &operator[](int i) { return begin()[i]; }
};
struct Track { RelArr<Key> keys; char pad_0c[0xC]; unsigned char active; char pad_19[0x1B]; };
struct Tracks { char pad_00[0x18]; Track a; Track b; };
struct IdTable { char pad_00[0x24]; RelArr<unsigned int> ids; };
struct Owner {
    char pad_000[0x2C]; IdTable *table; char pad_030[0xE8]; Tracks *tracks;
    bool bound();
};
bool Owner::bound()
{
    bool open = false;
    bool closed = false;
    if (tracks->a.active && !tracks->a.keys.empty()) {
        open = table->ids[tracks->a.keys.front().first_id] != Q5S_R7_ID_NONE;
        closed = table->ids[tracks->a.keys.back().last_id] == Q5S_R7_ID_NONE;
    }
    if (tracks->b.active && !tracks->b.keys.empty()) {
        open = table->ids[tracks->b.keys.front().first_id] != Q5S_R7_ID_NONE;
        closed = table->ids[tracks->b.keys.back().last_id] == Q5S_R7_ID_NONE;
    }
    return open && closed;
}
