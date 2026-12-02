/* nearmiss: 7 off; blocker: register choice. The target materializes the text lbl_880E4B08 first (lis r9, r29) and
 * the event vtable lbl_880F8188 second (lis r8, subi r28 after lis 0x68df); here the vtable takes r29 and the text r28.
 * Same symptom as q5s_nmo9_8878C250_nearmiss.cpp (vtable subi scheduled after the hash lis there too).
 * Function 0x887ED9F0 (0xfc, LTCG /Oc): clear +0x304; if +0x1bc is set and gate +0x1dc says ready (vslot 12):
 * reset the gate (vslot 5), build a stack event (base ctor 88617D88, vtable 0x880F8188) and post it with
 * 8862B028(ev, lbl_880E4B08, self->+0x1c8, 0x68DFA68D); send a formatted text of the same name to service
 * find_service(self->+0x1c4) (vslot 15); clear +0x230 and +0x1bc; call 887E9E28(self); destroy the event.
 * nmo9 2026-12-02 tried: 0x10-byte event (15 off, frame 0xa0); 0x20-byte event (7 off, this file); volatile
 * vtable store in the ctor, dtor or both (7); a named `name` local before or after the event (7); swapped
 * extern order (7); text object in an inline helper (7); out-of-line event ctor or ctor+dtor (7); an event
 * ctor that takes (name, arg, hash) and posts (36 off, size 0x100).
 * Check: fn_check_ltcg ts4_event_close_887ED9F0=0x887ED9F0 --flags /Oc --context pp1_pool_primer.c. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
extern "C" {
void fn_88617D88(void *self);
void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *self);
void fn_8862B028(void *ev, const char *text, u32 arg, u32 hash);
void *ts4_find_service(u32 id);
void ts4_assign_formatted_text(void *dst, const char *text);
void ts4_destroy_owned_object(void *p);
void fn_887E9E28(void *self);
extern char lbl_880F8188[];
extern const char lbl_880E4B08[];
}
struct Q5sNmo9PeEv {
    void *vt; char pad4[0x1c];
    __forceinline Q5sNmo9PeEv() { fn_88617D88(this); vt = lbl_880F8188; }
    __forceinline ~Q5sNmo9PeEv() { vt = lbl_880F8188; ts4_if_call_seq_lbl_880F7EE4_88617D28(this); }
};
struct Q5sNmo9PeText {
    void *p; char pad4[0xc];
    __forceinline Q5sNmo9PeText(const char *s) { ts4_assign_formatted_text(this, s); }
    __forceinline ~Q5sNmo9PeText() { ts4_destroy_owned_object(p); }
};
struct Q5sNmo9PeSink;
struct Q5sNmo9PeSinkVt { void *s[15]; void (*post)(Q5sNmo9PeSink *self, Q5sNmo9PeText *t); };
struct Q5sNmo9PeSink { Q5sNmo9PeSinkVt *vt; };
struct Q5sNmo9PeGate;
struct Q5sNmo9PeGateVt { void *s[5]; void (*reset)(Q5sNmo9PeGate *self); void *s6[6]; u8 (*ready)(Q5sNmo9PeGate *self); };
struct Q5sNmo9PeGate { Q5sNmo9PeGateVt *vt; };
struct Q5sNmo9PeObj {
    char pad0[0x1bc];
    void *w1bc;
    char pad1c0[4];
    u32 w1c4;
    u32 w1c8;
    char pad1cc[0x10];
    Q5sNmo9PeGate g1dc;
    char pad1e0[0x50];
    u32 w230;
    char pad234[0xd0];
    u8 b304;
};
extern "C" void ts4_event_close_887ED9F0(Q5sNmo9PeObj *self)
{
    bool on;
    self->b304 = 0;
    on = self->w1bc != 0 && self->g1dc.vt->ready(&self->g1dc);
    if (on) {
        self->g1dc.vt->reset(&self->g1dc);
        Q5sNmo9PeEv ev;
        fn_8862B028(&ev, lbl_880E4B08, self->w1c8, 0x68DFA68Du);
        Q5sNmo9PeSink *s = (Q5sNmo9PeSink *)ts4_find_service(self->w1c4);
        {
            Q5sNmo9PeText t(lbl_880E4B08);
            s->vt->post(s, &t);
        }
        self->w230 = 0;
        self->w1bc = 0;
        fn_887E9E28(self);
    }
}
