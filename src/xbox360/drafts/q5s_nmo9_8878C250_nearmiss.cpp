/* nearmiss: 14 off; blocker: the target frame is 0x30 bytes larger (stwu -0x2b0; event at r1+0x80, text buffer at
 * r1+0xa0; ours -0x280 with 0x50/0x70), and the vtable `subi r31` is scheduled after `lis r5,0x5f1d` there.
 * Swing_DLL.xex 0x8878C250 (0xB0): unless lbl_88D45A60->+0x1F9 is set, format lbl_880EE76C with
 * lbl_88D41FC4->+0xC and self->+0x18 into a zeroed 0x200-byte buffer, then build a stack message (base ctor
 * 0x88617D88, vtable lbl_880F8188), post it with 0x8862B028(msg, text, 0x5F1D4916, engine time), and destroy it
 * (vtable store again, base dtor 0x88617D28).
 * nmo9 2026-12-02 tried: this C++ local-object form (14 off); an extra unused 0x30-byte local (no change: removed);
 * the message as a temporary passed to an inline helper (no change). Not tried: other local types for the text.
 * Lead: sibling 0x887844C0 has the same frame (-0x2b0) and calls 0x88626AE8 with 13 arguments (stack slots
 * 0x54..0x67), so the extra 0x30 here may be an outgoing-argument area left from a longer call, e.g. a wider
 * declaration of 0x8862B028 whose extra arguments LTCG dropped.
 * check: fn_check_ltcg.py <this> ts4_post_text_event_8878C250=0x8878C250 --flags /Oc
 *        --context src/xbox360/pp1_pool_primer.c */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
extern "C" {
void fn_88617D88(void *self);
void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *self);
void fn_8862B028(void *ev, const char *text, u32 hash, u32 time);
void ts4_memset(void *d, int c, u32 n);
int ts4_format_text(char *dst, u32 size, const char *fmt, ...);
extern char lbl_880F8188[];
extern const char lbl_880EE76C[];
struct Q5sNmo9EvFlags { u8 pad[0x1f9]; u8 busy; };
struct Q5sNmo9EvName { u8 pad[0xc]; const char *name; };
struct Q5sNmo9EvEng { u8 pad[0x27c]; u32 time; };
extern Q5sNmo9EvFlags *lbl_88D45A60;
extern Q5sNmo9EvName *lbl_88D41FC4;
extern Q5sNmo9EvEng *lbl_88D45B1C;
}
struct Q5sNmo9EvMsg {
    void *vt;
    char pad4[0x1c];
    __forceinline Q5sNmo9EvMsg() { fn_88617D88(this); vt = lbl_880F8188; }
    __forceinline ~Q5sNmo9EvMsg() { vt = lbl_880F8188; ts4_if_call_seq_lbl_880F7EE4_88617D28(this); }
};
struct Q5sNmo9EvSelf { u8 pad[0x18]; u32 f18; };
extern "C" void ts4_post_text_event_8878C250(Q5sNmo9EvSelf *self)
{
    if (!lbl_88D45A60->busy) {
        char buf[0x200];
        ts4_memset(buf, 0, sizeof buf);
        ts4_format_text(buf, 0x200, lbl_880EE76C, lbl_88D41FC4->name, self->f18);
        {
            Q5sNmo9EvMsg ev;
            fn_8862B028(&ev, buf, 0x5F1D4916u, lbl_88D45B1C->time);
        }
    }
}
