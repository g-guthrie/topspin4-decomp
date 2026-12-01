/* nearmiss: 2 off (plain /Oc, check: fn_check.py <this> '?Apply@Obj@@QAAXH@Z=0x886F1A70' --flags /Oc); the two loads
 * after the find call are swapped: the target loads map.head (lwz r8,0x18(r31)) before the found node
 * (lwz r11,0x54(r1)) and compares cmplw node,head; registers already agree. This is the C++ member form the
 * earlier C draft described but did not keep. Not moved by (2026-12-01): iterator class with member operator!=
 * (const ref or by value), operator!= through operator==, end iterator local, aggregate iterator copied by
 * initialiser or by assignment in a block, one-word Map copy, free ne() helper by value / by address. */
typedef unsigned short u16;
struct Node { char p0[0x12]; u16 base; unsigned char bits; };
struct Map;
struct It { Node *p; It() {} It(Node *n) : p(n) {} bool operator!=(const It &o) const { return p != o.p; } };
extern "C" void fn_8821FC68(It *out, Map *m, const u16 *key);
struct Map { Node *head; It end() { return It(head); } It find(const u16 &k) { It r; fn_8821FC68(&r, this, &k); return r; } };
struct Slot { char p0[0x8e]; u16 v; char p90[0x20]; };
struct Ren { char p0[0x1d54]; Slot *slots; };
extern "C" Ren *lbl_88D45AD4;
struct Obj { u16 *remap; char p4[8]; u16 *keys; char p10[8]; Map map; void Apply(int i); };
void Obj::Apply(int i)
{
    u16 key = keys[i]; It it = map.find(key); if (it != map.end()) lbl_88D45AD4->slots[i].v = remap[(u16)((it.p->bits >> 6) + it.p->base)];
}
