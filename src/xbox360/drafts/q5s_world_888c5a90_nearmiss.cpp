/* nearmiss: 44 off (0x888C5A90, build with /DV=14: fn_check_ltcg ?publish@Obj@@QAAXXZ=0x888C5A90 --flags /Oc /DV=14 --include ts4_all_five_words_set_888C0338 --context "flags(/Ob1):src/xbox360/sm3_b.cpp" --context src/xbox360/pp1_pool_primer.c); mode-0 branch exact; blocker: shape of the inlined helper that takes the three pointer triples at +0x3c by value is unknown (target takes &this->g for the first triple, reloads out per row, one nonvolatile r31) */
typedef unsigned int u32; typedef unsigned char u8;
struct V3 { float x, y, z;
  inline V3() {}
  inline V3(const float &a, const float &b, const float &c) { x = a; y = b; z = c; }
  inline V3(const V3 &o) { x = o.x; y = o.y; z = o.z; }
  inline V3 &operator=(const V3 &o) { x = o.x; y = o.y; z = o.z; return *this; }
  inline void setv(float a, float b, float c) { x = a; y = b; z = c; }
  inline void set(const float &a, const float &b, const float &c) { x = a; y = b; z = c; }
 };
struct Out { V3 a, b, c; char p24[0x4c]; float w; };
struct P3 { float *x, *y, *z; 
#if V==3
  inline V3 get() const { return V3(*x, *y, *z); }
#endif
};
struct F9 { P3 r[3]; };
struct Obj {
    char p0[0x28]; V3 *a, *b, *c; float *w; int mode; F9 g; Out *out;
    void publish();
#if V==9
    inline void mput(P3 a, P3 b, P3 c) { out->a.set(*a.x, *a.y, *a.z); out->b.set(*b.x, *b.y, *b.z); out->c.set(*c.x, *c.y, *c.z); }
#elif V==10
    inline void mput(P3 a, P3 b, P3 c) { out->a.setv(*a.x, *a.y, *a.z); out->b.setv(*b.x, *b.y, *b.z); out->c.setv(*c.x, *c.y, *c.z); }
#elif V==11
    inline void mput(const P3 &a, P3 b, P3 c) { out->a.set(*a.x, *a.y, *a.z); out->b.set(*b.x, *b.y, *b.z); out->c.set(*c.x, *c.y, *c.z); }
#elif V==12
    inline void mput(const P3 &a, P3 b, P3 c) { out->a.setv(*a.x, *a.y, *a.z); out->b.setv(*b.x, *b.y, *b.z); out->c.setv(*c.x, *c.y, *c.z); }
#elif V==13
    inline void mput(const P3 &a, P3 b, P3 c) { out->a = V3(*a.x, *a.y, *a.z); out->b = V3(*b.x, *b.y, *b.z); out->c = V3(*c.x, *c.y, *c.z); }
#elif V==15
    inline void mputw(float *ww, P3 a, P3 b, P3 c) { out->w = *ww; out->a = V3(*a.x, *a.y, *a.z); out->b = V3(*b.x, *b.y, *b.z); out->c = V3(*c.x, *c.y, *c.z); }
#elif V==16
    inline void mputw(float *ww, const P3 &a, P3 b, P3 c) { out->w = *ww; out->a = V3(*a.x, *a.y, *a.z); out->b = V3(*b.x, *b.y, *b.z); out->c = V3(*c.x, *c.y, *c.z); }
#elif V==17
    inline void mputw(const float &ww, P3 a, P3 b, P3 c) { out->w = ww; out->a = V3(*a.x, *a.y, *a.z); out->b = V3(*b.x, *b.y, *b.z); out->c = V3(*c.x, *c.y, *c.z); }
#elif V==18
    inline void mputw(float *ww, P3 a, P3 b, P3 c) { P3 t = a; out->w = *ww; out->a = V3(*t.x, *t.y, *t.z); out->b = V3(*b.x, *b.y, *b.z); out->c = V3(*c.x, *c.y, *c.z); }
#elif V==14
    inline void mput(P3 a, P3 b, P3 c) { out->a = V3(*a.x, *a.y, *a.z); out->b = V3(*b.x, *b.y, *b.z); out->c = V3(*c.x, *c.y, *c.z); }
#endif
};
static inline void put(V3 &d, P3 p) { d.set(*p.x, *p.y, *p.z); }
static inline void put3(Out *o, P3 a, P3 b, P3 c) { o->a.set(*a.x, *a.y, *a.z); o->b.set(*b.x, *b.y, *b.z); o->c.set(*c.x, *c.y, *c.z); }
static inline void put9(Out *o, const float &a, const float &b, const float &c, const float &d, const float &e, const float &f, const float &g, const float &h, const float &i) { o->a.set(a,b,c); o->b.set(d,e,f); o->c.set(g,h,i); }
static inline void put3v(Out *o, const V3 &a, const V3 &b, const V3 &c) { o->a = a; o->b = b; o->c = c; }
extern "C" u8 ts4_all_five_words_set_888C0338(char *self);
void Obj::publish()
{
    if (mode == 0) {
        if (ts4_all_five_words_set_888C0338((char *)&a)) {
            out->w = *w;
            out->a = *a;
            out->b = *b;
            out->c = *c;
        }
    } else if ((int)g.r[0].x != 0) {
#if V==1
        out->w = *w;
        out->a.set(*g.r[0].x, *g.r[0].y, *g.r[0].z);
        out->b.set(*g.r[1].x, *g.r[1].y, *g.r[1].z);
        out->c.set(*g.r[2].x, *g.r[2].y, *g.r[2].z);
#elif V==2
        P3 *r = g.r;
        out->w = *w;
        out->a.set(*r[0].x, *r[0].y, *r[0].z);
        out->b.set(*r[1].x, *r[1].y, *r[1].z);
        out->c.set(*r[2].x, *r[2].y, *r[2].z);
#elif V==3
        out->w = *w;
        out->a = g.r[0].get();
        out->b = g.r[1].get();
        out->c = g.r[2].get();
#elif V==4
        float *p0 = g.r[0].x, *p1 = g.r[0].y, *p2 = g.r[0].z;
        float *p3 = g.r[1].x, *p4 = g.r[1].y, *p5 = g.r[1].z;
        float *p6 = g.r[2].x, *p7 = g.r[2].y, *p8 = g.r[2].z;
        out->w = *w;
        out->a.set(*p0, *p1, *p2);
        out->b.set(*p3, *p4, *p5);
        out->c.set(*p6, *p7, *p8);
#elif V==5
        out->w = *w;
        put(out->a, g.r[0]); put(out->b, g.r[1]); put(out->c, g.r[2]);
#elif V==6
        out->w = *w;
        put3(out, g.r[0], g.r[1], g.r[2]);
#elif V==7
        out->w = *w;
        put9(out, *g.r[0].x, *g.r[0].y, *g.r[0].z, *g.r[1].x, *g.r[1].y, *g.r[1].z, *g.r[2].x, *g.r[2].y, *g.r[2].z);
#elif V==8
        out->w = *w;
        put3v(out, V3(*g.r[0].x, *g.r[0].y, *g.r[0].z), V3(*g.r[1].x, *g.r[1].y, *g.r[1].z), V3(*g.r[2].x, *g.r[2].y, *g.r[2].z));
#elif V>=15
        mputw(w, g.r[0], g.r[1], g.r[2]);
#elif V>=9
        out->w = *w;
        mput(g.r[0], g.r[1], g.r[2]);
#endif
    }
}
