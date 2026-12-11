/* nearmiss: 29 off; blocker: target computes &in->recs with an explicit addi 0x5a0, loads first/last off it and reloads first inside size() with clrrwi on last; ours folds the offsets. Points at the real std::vector<Rec> layout/accessor (unmatched shared type for Inner at +0x5a0). Tried iterator forms, &first pointers, inline valid_index helper, LTCG route. Sister 0x886609E0 has the same shape. */
/* 0x88660940: Cursor::init(owner, n): reset, then if 0 <= n < recs.size() reassign *this = Cursor(owner, n). Check name: ?init@Cur@@QAAXPAUOwn@@H@Z */
struct Rec { unsigned char data[0x30]; };
struct RecVec {
    Rec *first; Rec *last;
    bool empty() const { return first == last; }
    int size() const { Rec *e = last; Rec *b = first; return (int)(e - b); }
};
struct Inner { unsigned char pad[0x5a0]; RecVec recs; };
struct Own { unsigned char pad[0x88]; Inner *in; unsigned int x8c; };
struct Cur {
    int idx; Own *o; float f; unsigned int x;
    Cur(Own *own, int i) : idx(i), o(own), f(0.0f) { x = own->x8c; }
    void init(Own *own, int n);
};
void Cur::init(Own *own, int n)
{
    o = own; idx = 0; f = 0.0f; x = own ? own->x8c : 0;
    RecVec &v = own->in->recs;
    if (v.empty()) return;
    if (n < 0) return;
    if (n >= v.size()) return;
    *this = Cur(own, n);
}
