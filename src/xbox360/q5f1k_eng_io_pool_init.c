/* Q5 F1k: Swing_DLL.xex 0x88622E88 (eng): set up a buffered I/O pool.
 * Stores the user word (+0x14B0), clears the running flag (+0x14AC), resizes the buffer vector at +0x24 to count
 * 0x14-byte entries, stores the owner (+0x1C) and the buffer alignment (+0x20: the requested value when it is one
 * of 0x10, 0x40, 0x80, 0x10000, 0x100000, else 4), allocates a buffer of size bytes for every entry from the heap
 * lbl_88D45B38, and resets the six request slots at +0x30 and the three at +0xD98 (0x23C bytes each; each gets an
 * event from fn_8857B6D8). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f1kIoBuf { u8 busy; u8 dirty; u8 pad2[2]; u32 used; u32 size; void *data; u32 w10; } Q5f1kIoBuf; /* 0x14 */
typedef struct Q5f1kIoBufVec { Q5f1kIoBuf *first; Q5f1kIoBuf *last; Q5f1kIoBuf *end; } Q5f1kIoBufVec;
typedef struct Q5f1kIoSlot {
    u32 w0;                 /* +0x000 */
    u8 b4;                  /* +0x004 */
    u8 pad5[3];
    u32 state;              /* +0x008 */
    u8 padc[0x210 - 0xc];
    u32 event;              /* +0x210 */
    u32 w214;
    u32 w218;
    u32 w21c;
    u32 w220;
    u32 w224;
    u32 w228;
    u32 w22c;               /* +0x22C */
    u32 w230;
    u8 b234;                /* +0x234 */
    u8 pad235[7];
} Q5f1kIoSlot;              /* 0x23C */
typedef struct Q5f1kIoPool {
    u8 pad0[0x1c];
    void *owner;            /* +0x001C */
    u32 align;              /* +0x0020 */
    Q5f1kIoBufVec bufs;     /* +0x0024 */
    Q5f1kIoSlot slots[6];   /* +0x0030 */
    Q5f1kIoSlot slots2[3];  /* +0x0D98 */
    u8 pad144c[0x14ac - 0x144c];
    u8 running;             /* +0x14AC */
    u8 pad14ad[3];
    u32 user;               /* +0x14B0 */
} Q5f1kIoPool;
extern void *lbl_88D45B38;
void fn_88280428(Q5f1kIoBufVec *v, u32 n);
void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 align, int a, int b);
u32 fn_8857B6D8(u32, u32, u32, u32);

static __inline void q5f1k_io_slot_reset(Q5f1kIoSlot *s)
{
    s->w0 = 0;
    s->b4 = 0;
    s->b234 = 0;
    s->w22c = 0;
    s->state = 4;
    s->event = fn_8857B6D8(0, 0, 0, 0);
    s->w214 = 0;
    s->w218 = 0;
    s->w220 = 0;
    s->w224 = 0;
}

void ts4_io_pool_init_88622E88(Q5f1kIoPool *self, u32 count, void *owner, u32 align, u32 size, u32 user)
{
    Q5f1kIoBuf *b;
    Q5f1kIoSlot *s;
    self->user = user;
    self->running = 0;
    fn_88280428(&self->bufs, count);
    self->owner = owner;
    if (align == 0x10) self->align = 0x10;
    else if (align == 0x40) self->align = 0x40;
    else if (align == 0x80) self->align = 0x80;
    else if (align == 0x10000) self->align = 0x10000;
    else if (align == 0x100000) self->align = 0x100000;
    else self->align = 4;
    {
        Q5f1kIoBuf *last = self->bufs.last;
        b = self->bufs.first;
        if (last != b) {
            do {
                b->size = size;
                b->dirty = 0;
                b->busy = 0;
                b->used = 0;
                b->data = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, size, self->align, 0, 2);
                b++;
            } while (b != last);
        }
    }
    {
        Q5f1kIoSlot *last = self->slots + 6;
        s = self->slots;
        if (last != s) {
            do { q5f1k_io_slot_reset(s); s++; } while (s != last);
        }
    }
    {
        Q5f1kIoSlot *last = self->slots2 + 3;
        s = self->slots2;
        if (last != s) {
            do { q5f1k_io_slot_reset(s); s++; } while (s != last);
        }
    }
}
