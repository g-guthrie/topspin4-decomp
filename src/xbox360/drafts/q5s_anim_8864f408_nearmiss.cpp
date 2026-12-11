/* nearmiss: 10 off; blocker: saved-register tie between p (target r29) and the cached count n (target r28); ours swaps them. Literal 0.0f is g_ts4_event_value. Tried: int n, decl moves, Shape *first local, const ref vector, while loop, inverted if, LTCG (worse), 264-candidate targeted perm (--func Closest). Vtable 0x880F5890 slot 5. */
struct Vec3 {
    float x, y, z;
    Vec3 &operator=(const Vec3 &o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct Shape {
    virtual ~Shape();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bool IsEmpty();
    virtual float Closest(const Vec3 *p, Vec3 *out);
};

struct ShapeVec {
    Shape **first;
    Shape **last;
    unsigned int size() const { return last - first; }
    Shape *operator[](unsigned int i) const { return first[i]; }
};

struct ShapeList : Shape {
    char pad_0004[0xC];
    ShapeVec items;
    float Closest(const Vec3 *p, Vec3 *out);
};

float ShapeList::Closest(const Vec3 *p, Vec3 *out)
{
    if (IsEmpty()) {
        *out = *p;
        return 0.0f;
    }
    unsigned int n = items.size();
    float best = items[0]->Closest(p, out);
    for (unsigned int i = 1; i < n; i++) {
        Vec3 tmp;
        float d = items[i]->Closest(p, &tmp);
        if (d < best) {
            best = d;
            *out = tmp;
        }
    }
    return best;
}
