/* nearmiss: 13 off (same size 0x24c), 0x8869F510, plain route, no flags.
 * check: python3 tools/fn_check.py <this> ts4_input_paddle_record_teardown_8869F510=0x8869F510
 * blocker: pure r26/r27 register swap (target keeps the zero constant in r26 and the
 * entries count base in r27; this source gets them the other way round). All else exact.
 * Note the two zero-store orders (free_objs vs free_objs_b) are required.
 * Tried: declaration order of base/n/e, base recomputed at the call, named zero local. */
/* 0x8869F510 (input): tear down a paddle driver record: empty and free the three byte vectors at +0x48,
 * +0x18 and +0x30, release the owner's array and finalize the object, free the block of the head vector,
 * then empty the +0x60 vector and destroy its 0xAC-byte entries (two 0x44 objects plus an owned pointer). */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2pPdObj Q5f2pPdObj;
typedef struct Q5f2pPdObjVt { void (*destroy)(Q5f2pPdObj *self, u32 flags); } Q5f2pPdObjVt;
struct Q5f2pPdObj { Q5f2pPdObjVt *vt; };
typedef struct Q5f2pPdObj44 { char pad00[0x44]; } Q5f2pPdObj44;
typedef struct Q5f2pPdText { void *p; u32 a, b; } Q5f2pPdText;
typedef struct Q5f2pPdSub { void *vt; Q5f2pPdText text; } Q5f2pPdSub;
typedef struct Q5f2pPdEntry {
    Q5f2pPdObj44 a;      /* +0x00 */
    Q5f2pPdObj44 b;      /* +0x44 */
    Q5f2pPdSub sub;      /* +0x88: vt, text */
    char pad98[0x14];
} Q5f2pPdEntry;          /* 0xac */
typedef struct Q5f2pPdVec {
    u8 *first;           /* +0x00 */
    u8 *last;            /* +0x04 */
    u8 *end;             /* +0x08 */
    void *data;          /* +0x0c */
    u32 capacity;        /* +0x10 */
    u32 pad14;
} Q5f2pPdVec;            /* 0x18 */
typedef struct Q5f2pPdSelf {
    Q5f2pPdVec head;     /* +0x00 */
    Q5f2pPdVec v18;      /* +0x18 */
    Q5f2pPdVec v30;      /* +0x30 */
    Q5f2pPdVec v48;      /* +0x48 */
    Q5f2pPdVec entries;  /* +0x60 */
} Q5f2pPdSelf;

extern u8 *fn_88562DC0(void *dst, const void *src, u32 n);
extern void ts4_registry_dispatch_888860A0(void *p);
extern void ts4_owner_free_array_882695F8(Q5f2pPdSelf *self);
extern void ts4_object_finalize(Q5f2pPdSelf *self);
extern void ts4_destroy_owned_object(void *p);
extern void ts4_obj44_dtor_8890F1E8(Q5f2pPdObj44 *p);
extern char lbl_880D75FC[];

static __forceinline u8 *q5f2p_pd_copy(u8 *first, u8 *last, u8 *d)
{
    if (first != last) {
        int n = (int)(last - first);
        d = fn_88562DC0(d, first, n) + n;
    }
    return d;
}
static __forceinline void q5f2p_pd_erase(Q5f2pPdVec *v, u8 *first, u8 *last)
{
    v->last = q5f2p_pd_copy(last, v->last, first);
}
static __forceinline void q5f2p_pd_clear(Q5f2pPdVec *v) { q5f2p_pd_erase(v, v->first, v->last); }
static __forceinline void q5f2p_pd_free_objs(Q5f2pPdVec *v, int header)
{
    Q5f2pPdObj *p = (Q5f2pPdObj *)v->data;
    if (p != 0) {
        int *base = (int *)((char *)p - header);
        if (*base != 0)
            p->vt->destroy(p, 3);
        else
            ts4_registry_dispatch_888860A0(base);
    }
    v->data = 0;
    v->capacity = 0;
}
static __forceinline void q5f2p_pd_free_objs_b(Q5f2pPdVec *v, int header)
{
    Q5f2pPdObj *p = (Q5f2pPdObj *)v->data;
    if (p != 0) {
        int *base = (int *)((char *)p - header);
        if (*base != 0)
            p->vt->destroy(p, 3);
        else
            ts4_registry_dispatch_888860A0(base);
    }
    v->capacity = 0;
    v->data = 0;
}

static __forceinline void q5f2p_pd_text_free(Q5f2pPdText *t)
{
    if (t->p)
        ts4_destroy_owned_object(t->p);
}

static __forceinline void q5f2p_pd_sub_dtor(Q5f2pPdSub *s)
{
    s->vt = lbl_880D75FC;
    q5f2p_pd_text_free(&s->text);
}
static __forceinline void q5f2p_pd_entry_dtor(Q5f2pPdEntry *e)
{
    q5f2p_pd_sub_dtor(&e->sub);
    ts4_obj44_dtor_8890F1E8(&e->b);
    ts4_obj44_dtor_8890F1E8(&e->a);
}

static __forceinline void q5f2p_pd_free_entries(Q5f2pPdVec *v)
{
    Q5f2pPdEntry *p = (Q5f2pPdEntry *)v->data;
    if (p != 0) {
        int *base = (int *)p - 1;
        int n = *base;
        Q5f2pPdEntry *e = p + n;
        int i;
        for (i = n - 1; i >= 0; --i) {
            Q5f2pPdSub *sub;
            --e;
            sub = &e->sub;
            q5f2p_pd_sub_dtor(sub);
            ts4_obj44_dtor_8890F1E8((Q5f2pPdObj44 *)((char *)&sub->text - 0x48));
            ts4_obj44_dtor_8890F1E8((Q5f2pPdObj44 *)((char *)&sub->text - 0x8c));
        }
        ts4_registry_dispatch_888860A0(base);
    }
    v->data = 0;
    v->capacity = 0;
}

static __forceinline void q5f2p_pd_destroy(Q5f2pPdVec *v, int header) { q5f2p_pd_clear(v); q5f2p_pd_free_objs(v, header); }
static __forceinline void q5f2p_pd_destroy_b(Q5f2pPdVec *v, int header) { q5f2p_pd_clear(v); q5f2p_pd_free_objs_b(v, header); }

static __forceinline void q5f2p_pd_destroy_entries(Q5f2pPdVec *v) { q5f2p_pd_clear(v); q5f2p_pd_free_entries(v); }

void ts4_input_paddle_record_teardown_8869F510(void *unused, Q5f2pPdSelf *self)
{
    (void)unused;
    q5f2p_pd_destroy(&self->v48, 0x10);
    q5f2p_pd_destroy_b(&self->v18, 4);
    q5f2p_pd_destroy(&self->v30, 4);
    ts4_owner_free_array_882695F8(self);
    ts4_object_finalize(self);
    q5f2p_pd_free_objs_b(&self->head, 0x10);
    q5f2p_pd_destroy_entries(&self->entries);
}
