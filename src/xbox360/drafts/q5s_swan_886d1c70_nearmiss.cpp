/* nearmiss: 81 off (size 0x138 vs 0x148); blocker: target keeps &layers (addi r11,r6,0x5c) and reloads begin after the loop, duplicates the addi 0x68 table address per select, mfcr bit order differs; only one C++ iterator variant tried. */
extern "C" float __fself(float, float, float);
#ifdef _MSC_VER
#pragma intrinsic(__fself)
#endif
static const float kZero = 0.0f;
typedef struct Elem28 { char p[0x10]; float t; char p2[0x28 - 0x14]; } Elem28;
typedef struct Info { char p[0x14]; float len; char p2[0x70 - 0x18]; int off; int count; } Info;
typedef struct Ref { char p[8]; Info *info; } Ref;
typedef struct Key { char p[0x2c]; unsigned char from_end; } Key;
typedef struct Layer { char p[4]; Ref *ref; char p2[0x14 - 8]; float start; char p3[0x24 - 0x18]; float lo; float hi; char p4[0x6c - 0x2c]; Key *key; } Layer;
struct LayerIt { Layer **p; LayerIt(Layer **q) : p(q) {} LayerIt &operator+=(int off) { p += off; return *this; } LayerIt operator+(int off) const { return LayerIt(p + off); } Layer *&operator*() const { return *p; } };
struct LayerVec { Layer **begin_; Layer **end_; LayerIt begin() { return LayerIt(begin_); } int size() const { return (int)(end_ - begin_); } Layer *&operator[](int i) { return *(begin() + i); } };
typedef struct Owner { char p[0x18]; float limit; char p2[0x5c - 0x1c]; LayerVec layers; } Owner;
typedef struct Disp { char p[0x2c]; Owner *owner; } Disp;
static __inline float sel(float c, float x, float y) { return __fself(c - kZero, x, y); }
static __inline float fmax_(float a, float b) { return sel(a - b, a, b); }
static __inline float fmin_(float a, float b) { return sel(a - b, b, a); }
extern "C" unsigned char fn_886D1C70(Disp *d, Key *k)
{
    Owner *o = d->owner;
    int n = o->layers.size();
    int i;
    for (i = 0; i < n; i++)
        if (o->layers[i]->key == k)
            break;
    if (i == n)
        return 0;
    {
        Layer *l = o->layers[i];
        Info *info = l->ref->info;
        Elem28 *e;
        float t;
        if (info->count == 0)
            return 0;
        if (l->key->from_end)
            e = (Elem28 *)((char *)&info->off + info->off) + info->count - 1;
        else
            e = (Elem28 *)((char *)&info->off + info->off);
        t = (e->t - l->start) * (info->len - 1.0f) + l->lo;
        t = fmin_(fmax_(t, l->lo), l->hi);
        return !(t > o->limit);
    }
}
