/* Move manager destructor (move subsystem). Swing_DLL.xex, LTCG route /Oc.
 * The manager (vtable lbl_880F4308, 0xAC bytes, registered in lbl_88D45AFC) is built by 0x886B12D0
 * (drafts/me_886B12D0_nearmiss.c) and destroyed element-wise by the vector deleting destructor in
 * d2a_vector_deleting_destructor_88270E28.c. */
typedef unsigned int u32;
extern const void *lbl_880F4308[];
extern void *lbl_88D45AFC;
extern void ts4_if_call_seq_ts4_object_finalize_886A7F38(void *list);
extern void ts4_tsu_cleanup_end(void *object);
extern void ts4_destroy_owned_object(void *p);

/* Polymorphic child: slot 0 is the deleting destructor (flag 1 = free). */
typedef struct Q5sMoveVObj { void (**vt)(struct Q5sMoveVObj *, int); } Q5sMoveVObj;
/* Owned-pointer member; its destructor runs after the body, which keeps its loads below the body's stores. */
typedef struct Q5sMoveOwned { void *p; } Q5sMoveOwned;
static __inline void q5s_owned_dtor(Q5sMoveOwned *o)
{
    if (o->p)
        ts4_destroy_owned_object(o->p);
}
typedef struct Q5sMoveMgr {
    const void **vt;                        /* +0x00 V 886ACB08 lbl_880F4308 */
    Q5sMoveOwned f04;                       /* +0x04 V 886ACB08 */
    u32 f08, f0c;
    Q5sMoveOwned f10;                       /* +0x10 V 886ACB08 */
    char pad_14[0x4c - 0x14];
    Q5sMoveVObj *ctor_obj;                  /* +0x4C V 886ACB08 (0x3B0 object, 886AC130) */
    char pad_50[8];
    void *list;                             /* +0x58 V 886ACB08 (0x120 object, 886A7FC0) */
    char pad_5c[0x68 - 0x5c];
    Q5sMoveVObj *a;                         /* +0x68 V 886ACB08 (vtable lbl_880F4508) */
    Q5sMoveVObj *b;                         /* +0x6C V 886ACB08 (vtable lbl_880F4518) */
    Q5sMoveVObj *big;                       /* +0x70 V 886ACB08 (0x90 Ts4TrackerShell) */
    Q5sMoveVObj *addr_obj;                  /* +0x74 V 886ACB08 (8867E7B0) */
} Q5sMoveMgr;

static void q5s_release(Q5sMoveVObj *o)
{
    if (o)
        o->vt[0](o, 1);
}

/* 0x886ACB08 */
void ts4_move_mgr_dtor_886ACB08(Q5sMoveMgr *m)
{
    void *list = m->list;
    m->vt = lbl_880F4308;
    if (list) {
        ts4_if_call_seq_ts4_object_finalize_886A7F38(list);
        ts4_tsu_cleanup_end(list);
    }
    q5s_release(m->ctor_obj);
    q5s_release(m->b);
    q5s_release(m->a);
    q5s_release(m->big);
    q5s_release(m->addr_obj);
    m->b = 0;
    m->a = 0;
    m->big = 0;
    m->addr_obj = 0;
    lbl_88D45AFC = 0;
    q5s_owned_dtor(&m->f10);
    q5s_owned_dtor(&m->f04);
}
