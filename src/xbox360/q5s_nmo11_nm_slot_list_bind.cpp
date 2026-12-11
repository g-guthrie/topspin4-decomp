/* Slot-list hash binding (auto_03_88929BD8 text object): called at the end of the slot-list
 * constructors (q5s_nmo11_nm_slot_list_ctors.c). For each slot i it pushes a named node for the
 * slot's hash into the owner's node vector (+0x10) through the per-class push helper
 * (ts4_if_call_seq_u32_lbl_88D45B38_88929BD8 / _88929D18 / _88929DB8), then fills node i
 * (owner, kind, slot pointer) and the slot's hash, +0x0C word and +0x04 halfword.
 *
 * Swing_DLL.xex 0x8892A200 (0xA8, 2 slots, kind 8, push 88929BD8)
 * Swing_DLL.xex 0x8892A518 (0xA8, 2 slots, kind 8, push 88929D18)
 * Swing_DLL.xex 0x8892A728 (0xE8, 3 slots, kind 3, push 88929DB8)
 *
 * Codegen notes: the hash goes to the push helper by const reference (a C++ temporary). Both calls
 * then share the stack slot 0x50 and the next hash store is scheduled above the node stores; a named
 * C local (one or two) either keeps the store late or gives each hash its own slot. LTCG route. */
typedef unsigned int u32;
typedef unsigned short u16;
struct Q5sNmo11SbSlot { u32 w0; u16 h4; u16 h6; u32 w8; u32 wc; u32 w10; u32 w14; u32 w18; };
struct Q5sNmo11SbNode { const void *vt; u32 hash; u32 kind; Q5sNmo11SbSlot *slot; void *owner; };
struct Q5sNmo11SbVec { Q5sNmo11SbNode **first; Q5sNmo11SbNode **last; Q5sNmo11SbNode **end; };
struct Q5sNmo11SbObj { const void *vt; u32 w[3]; Q5sNmo11SbVec *trip; Q5sNmo11SbSlot s[3]; };
extern "C" u32 ts4_if_call_seq_u32_lbl_88D45B38_88929BD8(Q5sNmo11SbVec *a0, const u32 &a1);
extern "C" u32 ts4_if_call_seq_u32_lbl_88D45B38_88929D18(Q5sNmo11SbVec *a0, const u32 &a1);
extern "C" u32 ts4_if_call_seq_u32_lbl_88D45B38_88929DB8(Q5sNmo11SbVec *a0, const u32 &a1);

extern "C" void ts4_slot_list2_bind_8892A200(Q5sNmo11SbObj *o)
{
    Q5sNmo11SbNode *n;
    ts4_if_call_seq_u32_lbl_88D45B38_88929BD8(o->trip, 0x96AA70A8u);
    n = o->trip->first[0];
    n->owner = o;
    n->kind = 8;
    o->s[0].w14 = 0x96AA70A8;
    o->s[0].wc = 0;
    o->s[0].h4 = 4;
    n->slot = &o->s[0];
    ts4_if_call_seq_u32_lbl_88D45B38_88929BD8(o->trip, 0x59C2372Bu);
    n = o->trip->first[1];
    n->owner = o;
    n->kind = 8;
    o->s[1].w14 = 0x59C2372B;
    o->s[1].wc = 4;
    o->s[1].h4 = 4;
    n->slot = &o->s[1];
}

extern "C" void ts4_slot_list2_bind_8892A518(Q5sNmo11SbObj *o)
{
    Q5sNmo11SbNode *n;
    ts4_if_call_seq_u32_lbl_88D45B38_88929D18(o->trip, 0x96AA70A8u);
    n = o->trip->first[0];
    n->owner = o;
    n->kind = 8;
    o->s[0].w14 = 0x96AA70A8;
    o->s[0].wc = 0;
    o->s[0].h4 = 4;
    n->slot = &o->s[0];
    ts4_if_call_seq_u32_lbl_88D45B38_88929D18(o->trip, 0x59C2372Bu);
    n = o->trip->first[1];
    n->owner = o;
    n->kind = 8;
    o->s[1].w14 = 0x59C2372B;
    o->s[1].wc = 4;
    o->s[1].h4 = 4;
    n->slot = &o->s[1];
}

extern "C" void ts4_slot_list3_bind_8892A728(Q5sNmo11SbObj *o)
{
    Q5sNmo11SbNode *n;
    ts4_if_call_seq_u32_lbl_88D45B38_88929DB8(o->trip, 0xB7B2364Bu);
    n = o->trip->first[0];
    n->owner = o;
    n->kind = 3;
    o->s[0].w14 = 0xB7B2364B;
    o->s[0].wc = 0;
    o->s[0].h4 = 4;
    n->slot = &o->s[0];
    ts4_if_call_seq_u32_lbl_88D45B38_88929DB8(o->trip, 0xC0B506DDu);
    n = o->trip->first[1];
    n->owner = o;
    n->kind = 3;
    o->s[1].w14 = 0xC0B506DD;
    o->s[1].wc = 4;
    o->s[1].h4 = 4;
    n->slot = &o->s[1];
    ts4_if_call_seq_u32_lbl_88D45B38_88929DB8(o->trip, 0x59BC5767u);
    n = o->trip->first[2];
    n->owner = o;
    n->kind = 3;
    o->s[2].w14 = 0x59BC5767;
    o->s[2].wc = 8;
    o->s[2].h4 = 0;
    n->slot = &o->s[2];
}
