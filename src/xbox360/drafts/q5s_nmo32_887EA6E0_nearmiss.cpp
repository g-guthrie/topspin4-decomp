/* q5s nmo32 near miss 0x887EA6E0 (9 off): the target stores the {u8 ok; u32 v} temp after the dispatch call
 * (li r4,1 after bl, then lwz/stw v, lbz/stb ok); every C/C++ volatile form hoists the `stb 1` above the call.
 * Tried: volatile locals, volatile struct, C++ ctor + member-wise operator= with volatile members, forceinline and
 * plain helpers, r5_script_ui.c context. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct NmoIs_Slot { u32 w0; u32 w4; u32 w8; u32 wc; u32 w10; } NmoIs_Slot;
typedef struct NmoIs_G { char pad[0x20]; u8 b20; } NmoIs_G;
typedef struct NmoIs_Lock NmoIs_Lock;
typedef struct NmoIs_LockVt { void *s0; void (*lock)(NmoIs_Lock *l); void (*unlock)(NmoIs_Lock *l); } NmoIs_LockVt;
struct NmoIs_Lock { NmoIs_LockVt *vt; };
typedef struct NmoIs_Msg { u32 a; u32 b; u32 type; } NmoIs_Msg;
typedef struct NmoIs_Queue { NmoIs_Msg *head; } NmoIs_Queue;
typedef struct NmoIs_Dev { char pad[8]; NmoIs_Lock lock; char p1[0x28 - 0xc]; NmoIs_Queue *queue; } NmoIs_Dev;
struct NmoIs_St {
    volatile u8 ok; volatile u32 v;
    NmoIs_St(u8 o, u32 x) : ok(o), v(x) {}
    NmoIs_St &operator=(const NmoIs_St &o) { v = o.v; ok = o.ok; return *this; }
};
typedef struct NmoIs_Self {
    char pad[0x1c]; NmoIs_Dev *dev; char p1[0x3c - 0x20]; u32 w3c; u32 w40; char p2[0x48 - 0x44];
    NmoIs_St st;
} NmoIs_Self;
extern "C" NmoIs_G *lbl_88D45B38;
extern "C" NmoIs_Slot *ts4_input_thread_slot_data_88883CD0(void *g);
extern "C" u32 ts4_r5_dispatch_message_by_type_887E9AA0(NmoIs_Self *self, u32 type);
extern "C" void fn_887EA6E0(NmoIs_Self *self)
{
    u32 a = self->w3c;
    NmoIs_G *g = lbl_88D45B38;
    NmoIs_Slot *s = ts4_input_thread_slot_data_88883CD0(0);
    u32 type;
    if (s) { s->wc = a; s->w4 = a; }
    if (a) g->b20 = 0;
    a = self->w40;
    s = ts4_input_thread_slot_data_88883CD0(0);
    if (s) { s->w10 = a; s->w8 = a; }
    {
        NmoIs_Lock *l = &self->dev->lock;
        l->vt->lock(l);
        type = self->dev->queue->head->type;
        l->vt->unlock(l);
    }
    {
        self->st = NmoIs_St(1, ts4_r5_dispatch_message_by_type_887E9AA0(self, type));
    }
}
