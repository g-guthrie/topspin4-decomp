/* Renderer: destructor of the object with vtable lbl_880EFCB4: seven owned buffers (vector triples at
 * +0x40..+0x93) and two tracker sub-objects (+0x94, +0xA8) whose identical vtables the linker folded.
 * LTCG route, /Oc. */
extern void *lbl_880EFCB4;
extern char ts4_vtbl_Ts4TrackerShell880D6B70[];     /* vtable of the +0xA8 sub-object */
extern char lbl_880D6B70_icf_b[];                   /* vtable of the +0x94 sub-object: same address (ICF alias) */
extern void ts4_destroy_owned_object(void *p);
extern void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *self);  /* base-class destructor */

typedef struct Ts4RendOwnedVec {
    void *begin;    /* +0x00 V 887726F0 */
    void *end;
    void *cap;
} Ts4RendOwnedVec;
typedef struct Ts4RendVec7Object {
    void *vt;                   /* +0x00 V 887726F0 */
    char pad_0004[0x3C];
    Ts4RendOwnedVec vec[7];     /* +0x40 V 887726F0 */
    void *tracker_94_vt;        /* +0x94 V 887726F0 */
    char pad_0098[0x10];
    void *tracker_a8_vt;        /* +0xA8 V 887726F0 */
} Ts4RendVec7Object;

#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif
TS4_REND_FI void ts4_rend_owned_vec_free(Ts4RendOwnedVec *v)
{
    if (v->begin) ts4_destroy_owned_object(v->begin);
}

/* 0x887726F0: destructor body: reset the vtables, free the seven buffers last to first, run the base destructor. */
void ts4_rend_vec7_object_dtor_887726F0(Ts4RendVec7Object *o)
{
    o->vt = &lbl_880EFCB4;
    o->tracker_a8_vt = ts4_vtbl_Ts4TrackerShell880D6B70;
    o->tracker_94_vt = lbl_880D6B70_icf_b;
    ts4_rend_owned_vec_free(&o->vec[6]);
    ts4_rend_owned_vec_free(&o->vec[5]);
    ts4_rend_owned_vec_free(&o->vec[4]);
    ts4_rend_owned_vec_free(&o->vec[3]);
    ts4_rend_owned_vec_free(&o->vec[2]);
    ts4_rend_owned_vec_free(&o->vec[1]);
    ts4_rend_owned_vec_free(&o->vec[0]);
    ts4_if_call_seq_lbl_880F7EE4_88617D28(o);
}
