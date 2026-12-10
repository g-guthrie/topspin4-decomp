/* Swing_DLL.xex 0x888B1070: release of the camera object built by ts4_cam_handles_emitter_ctor_888B1230.
 * Each valid handle (+0x80, +0x98, +0x8C, in that order) gets the byte lbl_880CA837 written through the
 * 0xB01F4F95 child and is reset to {0, 0xFFFFF, 0}; the +0x8C handle is also assigned an empty handle by
 * value inside the valid arm. Then the objects at +0xA4, +0xAC, +0xA8 are released through vtable slot 6
 * and the emitter base is released.
 * Codegen notes: obj is signed (cmpwi); one shared forward temporary but three distinct key locals; the
 * clone call takes &tmp again, not the forward result; reset order obj, extra, id gives all three store
 * schedules. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2hCrH { int obj; u32 id, extra; } Q5f2hCrH;
typedef struct Q5f2hCrObj Q5f2hCrObj;
struct Q5f2hCrObj { void (**vt)(Q5f2hCrObj *); };
typedef struct Q5f2hCrCam {
    const void *vt;
    char base[0x7c];
    Q5f2hCrH h0, h1, h2;
    Q5f2hCrObj *fa4, *fa8, *fac;
} Q5f2hCrCam;
extern const u8 lbl_880CA837;
extern Q5f2hCrH *ts4_handle_forward_88150770(Q5f2hCrH *out, Q5f2hCrH *in, u32 *key);
extern void ts4_clone_byte_with_object_context(void *wrapper, const u8 *value);
extern void ts4_emit_release_888AF2D0(Q5f2hCrCam *self);
void ts4_cam_handles_emitter_release_888B1070(Q5f2hCrCam *self);
static __forceinline u8 q5f2h_cr_invalid(Q5f2hCrH *h) { if (h->obj == 0 || h->id == 0xFFFFF) return 1; return 0; }
static __forceinline void q5f2h_cr_reset(Q5f2hCrH *t) { t->obj = 0; t->extra = 0; t->id = 0xFFFFF; }
static __forceinline void q5f2h_cr_assign(Q5f2hCrH *t, Q5f2hCrH v) { *t = v; }
static __forceinline void q5f2h_cr_release(Q5f2hCrObj *p) { if (p) p->vt[6](p); }
void ts4_cam_handles_emitter_release_888B1070(Q5f2hCrCam *self)
{
    Q5f2hCrH tmp; u32 k1, k2, k3;
    if (!q5f2h_cr_invalid(&self->h0)) {
        k1 = 0xB01F4F95;
        ts4_handle_forward_88150770(&tmp, &self->h0, &k1);
        ts4_clone_byte_with_object_context(&tmp, &lbl_880CA837);
    }
    q5f2h_cr_reset(&self->h0);
    if (!q5f2h_cr_invalid(&self->h2)) {
        k2 = 0xB01F4F95;
        ts4_handle_forward_88150770(&tmp, &self->h2, &k2);
        ts4_clone_byte_with_object_context(&tmp, &lbl_880CA837);
    }
    q5f2h_cr_reset(&self->h2);
    if (!q5f2h_cr_invalid(&self->h1)) {
        Q5f2hCrH z;
        k3 = 0xB01F4F95;
        ts4_handle_forward_88150770(&tmp, &self->h1, &k3);
        ts4_clone_byte_with_object_context(&tmp, &lbl_880CA837);
        q5f2h_cr_reset(&z);
        q5f2h_cr_assign(&self->h1, z);
    }
    q5f2h_cr_reset(&self->h1);
    q5f2h_cr_release(self->fa4);
    q5f2h_cr_release(self->fac);
    q5f2h_cr_release(self->fa8);
    ts4_emit_release_888AF2D0(self);
}
