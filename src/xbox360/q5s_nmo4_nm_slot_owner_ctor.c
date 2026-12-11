/* 0x888FD948: constructor of the owner of four slot records. Runs the base constructor 0x88617D88, sets the vtable
 * lbl_880DBD08, constructs the four 0x3C-byte records at +0x1C (ts4_slot_rec_ctor_888FA078), clears the window at
 * +0x10C (end word +0x11C = 0xFFFFF), clears +0x124/+0x128 and the flag +0x154, and sets +0x15C to 1.
 * Match (nmo4 2026-12-02, LTCG /Oc, context pp1_pool_primer.c): the +0x154 clear is stored through a pointer to the
 * field (lever N), which keeps `li r8,1` for +0x15C after the first window store.
 * The equivalence port in eq_q5_gameplay_small_e.c calls this ts4_slot_obj_ctor_888FD948. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct SlotOwner_Rec { char b[0x3c]; } SlotOwner_Rec;
typedef struct SlotOwner_Window { u32 a, b, c, d, end, e; } SlotOwner_Window;
typedef struct SlotOwner {
    const void *vt;
    char base[0x18];
    SlotOwner_Rec recs[4];      /* +0x01C */
    SlotOwner_Window window;    /* +0x10C */
    u32 f124, f128;             /* +0x124 */
    char pad12c[0x28];
    u8 f154;                    /* +0x154 */
    char pad155[7];
    u8 f15c;                    /* +0x15C */
} SlotOwner;

extern void fn_88617D88(void *self); /* base constructor, not matched yet */
extern SlotOwner_Rec *ts4_slot_rec_ctor_888FA078(SlotOwner_Rec *r);
extern const char lbl_880DBD08[];

static __inline void slot_owner_window_init(SlotOwner_Window *w)
{
    w->a = 0; w->b = 0; w->c = 0; w->d = 0; w->e = 0; w->end = 0xFFFFF;
}

SlotOwner *ts4_slot_owner_ctor_888FD948(SlotOwner *o)
{
    SlotOwner_Rec *p;
    int i;
    fn_88617D88(o);
    o->vt = lbl_880DBD08;
    p = o->recs;
    i = 3;
    do {
        ts4_slot_rec_ctor_888FA078(p);
        p++;
    } while (--i >= 0);
    slot_owner_window_init(&o->window);
    o->f124 = 0;
    o->f128 = 0;
    {
        u8 *pb = &o->f154;
        *pb = 0;
    }
    o->f15c = 1;
    return o;
}
