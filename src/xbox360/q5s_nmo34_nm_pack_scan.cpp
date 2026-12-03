/* Swing_DLL.xex 0x887F65B8: Q5sNmo34PackScan::sweep. Under the owner's lock (embedded object at owner+8, slots 1/2),
 * walk the owner's pending list (head at owner+0x28). Each entry not yet handled (+0x18 == 0) whose key is 0xED7C1BB7
 * names a pack x: when x has a name, format the path (lbl_880E450C, x+1) into a 0x80-byte text field at offset 0x20 of a
 * stack line record. If the file service (lbl_88D45B1C+0x224, slot 17) has the file, open a container on it (slot 14),
 * load it with fn_887F61C8 when slot 12 reports it is ready, then close (slot 5) and delete it. When x has no name, erase
 * every object in the vector at +0x78 whose sub-record (+0x60) has +0x2c == x->w88 and +0x1c != -1. Erasing sets +0x1c
 * to -1, detaches (slot 2), deletes (slot 0, flag 1) and memmoves the tail (fn_88562DC0). Each visited entry is then
 * marked handled.
 * Byte match on LTCG /Oc (nmo34 2026-12-03). It needs the inline move helper with (first, last, dest) for the erase.
 * Naming the p+1 pointer inside erase swaps r29/r30. The 0x20-byte header ahead of the text field gives the 0x170 frame. */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5sNmo34ScLock { virtual void v0(); virtual void lock(); virtual void unlock(); };
struct Q5sNmo34ScNode { Q5sNmo34ScNode *next; Q5sNmo34ScNode *prev; struct Q5sNmo34ScEnt *ent; };
struct Q5sNmo34ScX { u8 b0; char name[0x87]; u32 w88; };
struct Q5sNmo34ScEnt { u32 key; u32 w4; Q5sNmo34ScX *x; u32 wc[3]; u8 b18; };
struct Q5sNmo34ScOwner { u32 w0, w4; Q5sNmo34ScLock lock; u32 pad[7]; Q5sNmo34ScNode *head; };
struct Q5sNmo34ScSub { u32 pad[7]; int w1c; u32 pad20[3]; u32 w2c; };
struct Q5sNmo34ScObj {
    virtual void destroy(u32 f); virtual void v1(); virtual void detach();
    u32 pad[23]; Q5sNmo34ScSub *sub;
};
struct Q5sNmo34ScCont {
    virtual void destroy(u32 f); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void close(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11(); virtual u8 ok(); virtual void v13(); virtual void open(const char *, u32, u32, u32, u32, u32);
};
struct Q5sNmo34ScFs { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual u8 exists(const char *); };
struct Q5sNmo34ScG { u8 pad[0x224]; Q5sNmo34ScFs *fs; };
extern "C" Q5sNmo34ScG *lbl_88D45B1C;
extern "C" const char lbl_880E450C[];
extern "C" int ts4_format_text(char *dst, unsigned size, const char *fmt, ...);
extern "C" Q5sNmo34ScCont *ts4_create_container_factory(void);
extern "C" void fn_887F61C8(struct Q5sNmo34PackScan *self, Q5sNmo34ScCont *c, u32 *key);
extern "C" void *fn_88562DC0(void *dst, const void *src, u32 n);
struct Q5sNmo34ScVec {
    Q5sNmo34ScObj **first; Q5sNmo34ScObj **last;
    static Q5sNmo34ScObj **move(Q5sNmo34ScObj **f, Q5sNmo34ScObj **l, Q5sNmo34ScObj **d)
    {
        if (f != l) fn_88562DC0(d, f, (u32)((char *)l - (char *)f));
        return d + (l - f);
    }
    Q5sNmo34ScObj **erase(Q5sNmo34ScObj **p)
    {
        move(p + 1, last, p);
        last--;
        return p;
    }
};
struct Q5sNmo34PackScan {
    u8 pad[0x70]; Q5sNmo34ScOwner *owner; u32 w74; Q5sNmo34ScVec v;
    void sweep();
};

void Q5sNmo34PackScan::sweep()
{
    Q5sNmo34ScLock *lk = &owner->lock;
    lk->lock();
    Q5sNmo34ScNode *head = owner->head;
    for (Q5sNmo34ScNode *n = head->next; n != head; n = n->next) {
        Q5sNmo34ScEnt *e = n->ent;
        if (e->b18) continue;
        if (e->key != 0xED7C1BB7) continue;
        Q5sNmo34ScX *x = e->x;
        if (x->b0) {
            struct { char pad[0x20]; char t[0x80]; } line;
            char *buf = line.t;
            ts4_format_text(buf, 0x80, lbl_880E450C, x->name);
            if (lbl_88D45B1C->fs->exists(buf)) {
                Q5sNmo34ScCont *c = ts4_create_container_factory();
                if (c) {
                    c->open(buf, 0, 0, 0, 0, 0);
                    if (c->ok()) fn_887F61C8(this, c, &x->w88);
                    c->close();
                    c->destroy(1);
                }
            }
        } else {
            Q5sNmo34ScObj **p = v.first;
            while (p != v.last) {
                Q5sNmo34ScObj *o = *p;
                Q5sNmo34ScSub *s = o->sub;
                if (s->w2c == x->w88 && s->w1c != -1) {
                    s->w1c = -1;
                    o->detach();
                    o->destroy(1);
                    p = v.erase(p);
                } else {
                    p++;
                }
            }
        }
        n->ent->b18 = 1;
    }
    lk->unlock();
}
