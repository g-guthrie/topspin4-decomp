/* nearmiss: 42 off (LTCG, --context src/xbox360/pp1_pool_primer.c, /Oc); every instruction and the clrrwi copy are in place,
 * only the merged 'got' value is allocated to r3 instead of the target's r10 (target copies the Need() result with mr r10,r3),
 * which renumbers the middle block and swaps the last epilogue. Blocker: register allocation of the call-result merge;
 * tried goto/?:/inline Fill()/u32 got/early return and perm_auto --targeted (287 candidates, no gain). 0x88886350. */
typedef unsigned int u32;
struct Q5sBufRange { int start; int size; };
struct Q5sBufSrc {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual int Need(int n);
    char pad4[0x18];
    int align;
    char pad20[0x14b0 - 0x20];
    int avail;
};
struct Q5sBufWin {
    int pad0; u32 begin; u32 end;
    int Left() const { return end - begin; }
    u32 Size() const { return end; }
};
struct Q5sBufReader {
    char pad0[0xc];
    Q5sBufWin *win;
    char pad10[8];
    Q5sBufSrc *src;
    char pad1c[0x24c - 0x1c];
    int pos;
    int lo;
    int hi;
    int Left() { return win->end - win->begin; }
    bool Peek(Q5sBufRange *out, int n, bool reset);
};

static __inline Q5sBufWin *q5s_win(Q5sBufReader *r) { return r->win; }

bool Q5sBufReader::Peek(Q5sBufRange *out, int n, bool reset)
{
    bool full = true;
    int got;
    Q5sBufSrc *s;
    if (reset) {
        win->begin = 0;
        s = src;
        if (s->avail > n) {
            got = s->avail;
            goto have;
        }
    } else
        s = src;
    got = s->Need(n);
have:
    if (pos < lo || pos >= hi)
        out->start = pos / src->align * src->align;
    int left = Left();
    if (left < got) {
        u32 e = win->end;
        if (e >= (u32)got && reset) {
            out->size = e;
            full = (int)e <= n;
        } else {
            out->size = left;
            full = false;
        }
    } else
        out->size = got;
    return full;
}
