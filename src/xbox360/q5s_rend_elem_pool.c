/* Renderer element pool (vector of 0x134-byte elements at lbl_88D45A74; see cx44_a.c
 * ts4_elem_state_ready_886F5CB8 for the +0x10C key and +0x11C state). LTCG route, /Oc. */
typedef unsigned int u32;
#ifdef _MSC_VER
typedef unsigned int ts4_uptr;
#else
typedef unsigned long ts4_uptr;
#endif

typedef struct Ts4RendElem {
    char pad_0000[0x110];
    int owner;              /* +0x110 V 88719330: compared (signed) with the requester's key pointer */
    char pad_0114[8];
    u32 state;              /* +0x11C V 886F5CB8 88719330: set to 3 on request */
    char pad_0120[0x14];
} Ts4RendElem;              /* 0x134 V 88719330 (stride) */

typedef struct Ts4RendElemVec { Ts4RendElem *first; Ts4RendElem *last; } Ts4RendElemVec;
extern Ts4RendElemVec *lbl_88D45A74;

typedef struct Ts4RendElemObj Ts4RendElemObj;
typedef struct Ts4RendElemObjVt {
    void *slot_00[22];
    u32 (*request)(Ts4RendElemObj *obj);        /* +0x58 V 88719330 */
} Ts4RendElemObjVt;
struct Ts4RendElemObj { Ts4RendElemObjVt *vt; };

typedef struct Ts4RendElemKey { int f_00; Ts4RendElemObj *obj; /* +0x04 V 88719330 */ } Ts4RendElemKey;
typedef struct Ts4RendElemReq { Ts4RendElemKey *key; /* +0x00 V 88719330 */ } Ts4RendElemReq;

extern u32 ts4_if_get_u32_off110_88713880(Ts4RendElem *elem, Ts4RendElemReq *req);

/* 0x88719330: if a pool element is owned by the request's key, mark it state 3 and continue with
 * 0x88713880 on that element; otherwise forward to the key object's virtual slot +0x58. */
u32 ts4_rend_elem_request_88719330(Ts4RendElemReq *req)
{
    Ts4RendElemVec *v = lbl_88D45A74;
    u32 n = (u32)(v->last - v->first);
    u32 i;
    for (i = 0; i < n; i++) {
        Ts4RendElem *e = &v->first[i];
        if (e->owner == (int)(ts4_uptr)req->key) {
            e->state = 3;
            return ts4_if_get_u32_off110_88713880(e, req);
        }
    }
    return req->key->obj->vt->request(req->key->obj);
}
