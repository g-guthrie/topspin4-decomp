/* World subsystem, round 3 (plain route): range sync reset and copy-set flush.
 * All functions here byte-match with fn_check; see work/specs/Q5S/q5s_world_r3_sync.json. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef unsigned int q5w_uptr;
typedef int q5w_iptr;
extern void *memcpy(void *, const void *, unsigned int);
#pragma function(memcpy)
#define Q5W_MEMCPY memcpy
#else
typedef unsigned long q5w_uptr;
typedef long q5w_iptr;
#define Q5W_MEMCPY __builtin_memcpy /* host syntax checks only */
#endif

/* ---- 0x888C2178 */
typedef struct Q5WRel { int off; } Q5WRel;
typedef struct Q5WSrcA { char pad0[0x35c]; Q5WRel rec; } Q5WSrcA;
typedef struct Q5WSrcB { char pad0[0x24]; Q5WRel rec; } Q5WSrcB;
typedef struct Q5WSrcC { char pad0[0x48]; Q5WRel rec; } Q5WSrcC;
typedef struct Q5WRecA { char pad0[0xf4]; int lo; char padf8[0x228 - 0xf8]; int hi; } Q5WRecA;
typedef struct Q5WRecB { char pad0[0x14]; int lo; char pad18[0x2c - 0x18]; int hi; } Q5WRecB;
typedef struct Q5WRecC { int pad0; u32 tag; } Q5WRecC;
typedef struct Q5WSync {
    char pad0[0x20];
    Q5WSrcA *a;         /* +0x20 */
    char pad24[0x34 - 0x24];
    Q5WSrcB *b;         /* +0x34 */
    Q5WSrcC *c;         /* +0x38 */
    char pad3c[0x98 - 0x3c];
    u8 flag[4];         /* +0x98 */
    u8 tagged;          /* +0x9c */
    char pad9d[3];
    int val[4];         /* +0xa0 */
    int a_lo;           /* +0xb0 */
    int a_hi;           /* +0xb4 */
    int b_lo;           /* +0xb8 */
    int b_hi;           /* +0xbc */
} Q5WSync;
static void *q5w_rel(Q5WRel *r) { return r->off + (char *)r; }

/* Swing_DLL.xex 0x888C2178: copy the lo/hi pair of the self-relative records behind +0x20 (+0x35c) and +0x34 (+0x24)
 * into +0xb0..+0xbc, set flag[0..3] = 1 and val[0..3] = 0, and set tagged when the +0x38 (+0x48) record's tag is
 * 0x317C51B7.
 * Codegen: the target reloads +0x20/+0x34 after every store. Loads through pointer copies made by assignment statements
 * (not initialisers) keep MSVC from forwarding them; the two block locals fix the last register pair. */
void ts4_sync_reset_888C2178(Q5WSync *self)
{
    Q5WSync *s1 = self;
    Q5WSync *s2 = s1;
    Q5WSync *s3;
    Q5WSync *s4;
    int i;
    s4 = s2;
    s3 = s4;
    self->a_lo = ((Q5WRecA *)q5w_rel(&self->a->rec))->lo;
    self->b_lo = ((Q5WRecB *)q5w_rel(&s2->b->rec))->lo;
    { int t = ((Q5WRecA *)q5w_rel(&s1->a->rec))->hi; self->a_hi = t; }
    { int t = ((Q5WRecB *)q5w_rel(&s3->b->rec))->hi; self->b_hi = t; }
    for (i = 0; i < 4; i++) {
        self->flag[i] = 1;
        self->val[i] = 0;
    }
    self->tagged = ((Q5WRecC *)q5w_rel(&self->c->rec))->tag == 0x317C51B7;
}

/* ---- 0x888C3678 */
extern char lbl_88D45CC0[];
typedef struct Q5WSink { void **vt; } Q5WSink;
typedef void (*Q5WSinkFn)(Q5WSink *, u32);
typedef struct Q5WCopyJob {
    void *dst;          /* +0x00 */
    int pad4;
    int src;            /* +0x08 (tested signed: cmpwi) */
    char padc[0x1c - 0xc];
    int count;          /* +0x1c, in 12-byte items */
    char pad20[0x38 - 0x20];
} Q5WCopyJob;           /* 0x38 bytes */
typedef struct Q5WCopySet {
    u32 key;            /* +0x00 */
    u8 sent;            /* +0x04 */
    u8 pad5[2];
    u8 done;            /* +0x07 */
    char pad8[0x1c - 8];
    Q5WCopyJob job[5];  /* +0x1c */
} Q5WCopySet;

/* Swing_DLL.xex 0x888C3678: once every job has a source and the set is not done, copy each job's count * 12 bytes,
 * notify the sink at lbl_88D45CC0+0x68c (virtual +0xc) with key, and set sent/done. */
void ts4_copyset_flush_888C3678(Q5WCopySet *self)
{
    int i;
    u8 ready = 1;
    for (i = 0; i < 5; i++) {
        if (self->job[i].src == 0) {
            ready = 0;
            break;
        }
    }
    if (!self->done && ready) {
        for (i = 0; i < 5; i++)
            Q5W_MEMCPY(self->job[i].dst, (const void *)(q5w_uptr)self->job[i].src, self->job[i].count * 12);
        {
            Q5WSink *k = *(Q5WSink **)(lbl_88D45CC0 + 0x68c);
            ((Q5WSinkFn)k->vt[3])(k, self->key);
        }
        self->sent = 1;
        self->done = 1;
    }
}

/* ---- 0x888CEFD8 */
struct Q5WSlotObj;
typedef struct Q5WSlot { struct Q5WSlotObj *obj; u32 id; u32 w8; } Q5WSlot;     /* 12 bytes */
typedef void (*Q5WSlotFn)(struct Q5WSlotObj *, Q5WSlot *);
typedef struct Q5WSlotObj { void **vt; } Q5WSlotObj;
typedef struct Q5WSlotVec { Q5WSlot *first; Q5WSlot *last; Q5WSlot *cap; } Q5WSlotVec;
typedef struct Q5WSlotOwner {
    char pad0[8];
    u8 busy;            /* +0x08 */
    char pad9[0x10 - 9];
    char sub[0xc];      /* +0x10, vector handed to 881B9148 */
    Q5WSlotVec slots;   /* +0x1c */
} Q5WSlotOwner;
extern void ts4_vec204_move_tail_881B9148(void *v);
/* the object word is tested signed (cmpwi) */
static u8 q5w_slot_empty(const Q5WSlot *s) { return (q5w_iptr)s->obj == 0 || s->id == 0xFFFFF; }
static void q5w_slot_erase(Q5WSlotVec *v, Q5WSlot *f, Q5WSlot *l)
{
    Q5WSlot *d = f;
    int n;
    for (n = v->last - l; 0 < n; --n, ++l, ++d)
        *d = *l;
    v->last = d;
}

/* Swing_DLL.xex 0x888CEFD8: call virtual +0x5c(obj, slot) for every live slot (obj set, id != 0xFFFFF), erase all
 * slots, clear busy and run 881B9148 on the +0x10 vector.
 * Codegen: `e != p` and the late `v = &self->slots` fix the r27/r29/r30 assignment. */
void ts4_slots_flush_888CEFD8(Q5WSlotOwner *self)
{
    Q5WSlot *e = self->slots.last;
    Q5WSlot *p = self->slots.first;
    Q5WSlotVec *v;
    for (; e != p; p++) {
        if (!q5w_slot_empty(p))
            ((Q5WSlotFn)p->obj->vt[0x5c / 4])(p->obj, p);
    }
    v = &self->slots;
    q5w_slot_erase(v, v->first, v->last);
    self->busy = 0;
    ts4_vec204_move_tail_881B9148(self->sub);
}
