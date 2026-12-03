/* q5s nmo32 near miss 0x887C99F0 (2 off): the target schedules `lis r29,lbl_88D45A4C@ha` before the `std r4,0xb0(r1)`
 * spill of the by-value handle; every form tried (C, C++ member, 16-byte handle, global local) spills first. Known open
 * class (matching-tips: parameter spill vs lis). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct NmoBh_Node NmoBh_Node;
typedef struct NmoBh_H { NmoBh_Node *node; u32 offset; u32 extra; } NmoBh_H;
typedef struct NmoBh_NodeVt { void *s[20]; void *(*resolve)(NmoBh_Node *n, NmoBh_H *h, u32 off, int flag); } NmoBh_NodeVt;
struct NmoBh_Node { NmoBh_NodeVt *vt; };
typedef struct NmoBh_Lock NmoBh_Lock;
typedef struct NmoBh_LockVt { void *s0; void (*lock)(NmoBh_Lock *l); void (*unlock)(NmoBh_Lock *l); } NmoBh_LockVt;
struct NmoBh_Lock { NmoBh_LockVt *vt; };
typedef struct NmoBh_G { char pad[0x114]; u32 w114; char p1[0x154 - 0x118]; NmoBh_Lock lock; } NmoBh_G;
typedef struct NmoBh_Self { char pad[0x1c]; char sub[0xc8 - 0x1c]; u8 bound; } NmoBh_Self;
extern NmoBh_G *lbl_88D45A4C;
extern u32 lbl_88D45A44;
extern NmoBh_H *ts4_handle_forward_88150770(NmoBh_H *out, NmoBh_H *in, u32 *key);
extern int fn_887C8A78(void *sub, void *v);
extern int ts4_if_call_seq_lbl_880EA42C_887C9978(void *sub);
void fn_887C99F0(NmoBh_Self *self, NmoBh_H h)
{
    NmoBh_Lock *lk = &lbl_88D45A4C->lock;
    NmoBh_H tmp;
    NmoBh_H *r;
    u32 key;
    void *v;
    lk->vt->lock(lk);
    self->bound = 0;
    key = 0x654F240D;
    r = ts4_handle_forward_88150770(&tmp, &h, &key);
    v = r->node->vt->resolve(r->node, r, r->offset, 1);
    lbl_88D45A44 = lbl_88D45A4C->w114;
    if (fn_887C8A78(self->sub, v) >= 0 && ts4_if_call_seq_lbl_880EA42C_887C9978(self->sub) == 0)
        self->bound = 1;
    lk->vt->unlock(lk);
}
