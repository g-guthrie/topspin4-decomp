/* nearmiss: 114 off (/Oc) first compile; Q5sSerStream/Q5sSerObject vtable layouts unconfirmed (missing types), first diff at +0x30 */
/* Input/IO: run a pending save (state 2) or load (state 1) pass over the registered serializable
 * objects and raw blocks of a save stream (Swing_DLL.xex 0x88912B78). Each object reports how many
 * bytes it reserved and the stream is advanced over the unused rest. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef int q5s_iptr;      /* pointer tested with a signed compare */
#else
typedef long q5s_iptr;
#endif

struct Q5sSerStream {
    virtual void v00();
    virtual void write(void *p, u32 n);         /* +0x04 */
    virtual void v08();
    virtual void v0c();
    virtual void read(void *p, u32 n);          /* +0x10 */
    virtual int capacity();                     /* +0x14 */
    virtual int position();                     /* +0x18 */
    virtual void skip(int n, int whence);       /* +0x1C */
};
struct Q5sSerObject {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual int load(Q5sSerStream *s);          /* +0x10 */
    virtual int save(Q5sSerStream *s);          /* +0x14 */
    virtual int reserved();                     /* +0x18 */
};
struct Q5sSerBlock { void *p; u32 n; };
struct Q5sSerModules { char pad[8]; u8 save_failed; };
struct Q5sSerEngine { char pad[0x234]; Q5sSerModules *modules; };
extern "C" Q5sSerEngine *lbl_88D45B1C;

struct Q5sSerializer {
    char pad[0x1c];
    Q5sSerStream *stream;       /* +0x1C */
    char pad20[8];
    Q5sSerObject **obj_begin;   /* +0x28 */
    Q5sSerObject **obj_end;     /* +0x2C */
    char pad30[8];
    q5s_iptr busy;              /* +0x38 u8* tested as a signed word */
    Q5sSerBlock *blk_begin;     /* +0x3C */
    Q5sSerBlock *blk_end;       /* +0x40 */
    char pad44[4];
    int state;                  /* +0x48 1 = load, 2 = save */

    void Run();
};

/* 0x88912B78 (0x208) */
void Q5sSerializer::Run()
{
    if (busy != 0 && *(u8 *)busy)
        return;
    if (state == 1) {
        for (Q5sSerObject **it = obj_begin; it != obj_end; it++) {
            int r = (*it)->reserved();
            int used = (*it)->load(stream);
            stream->skip(r - used, 0);
        }
        for (Q5sSerBlock *b = blk_begin; b != blk_end; b++)
            stream->read(b->p, b->n);
    } else if (state == 2) {
        Q5sSerStream *s = stream;
        int cap = s->capacity();
        if (cap - s->position() > 0) {
            for (Q5sSerObject **it = obj_begin; it != obj_end; it++) {
                int r = (*it)->reserved();
                int used = (*it)->save(stream);
                stream->skip(r - used, 0);
            }
            for (Q5sSerBlock *b = blk_begin; b != blk_end; b++)
                stream->write(b->p, b->n);
        } else {
            state = 0;
            lbl_88D45B1C->modules->save_failed = 1;
        }
    }
}
