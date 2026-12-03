/* nmo30 2026-12-03 near miss: 0x887BA150 (size 0xD8), draw override that zeroes the global tint
   color (lbl_88D41FC4->src+0x190) around the base draw fn_881F1750(this, a) when mode(+0x94)==1.
   Check: TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py
          src/xbox360/drafts/q5s_nmo30_887BA150_nearmiss.cpp '?draw@Q5sNmo30Obj@@QAAXPAX@Z=0x887BA150'
          --flags /Oc --context src/xbox360/pp1_pool_primer.c
   State: 15 off. Frame (0x90), r28 save and the restore block match once the second arg `a`
   (r4, passed through to fn_881F1750) exists. Remaining: the first block's scratch numbering
   (target dead `addi r7,r11,0x190`, c values in r10/r7/r29/r28, zero values r6/r5/r3/r9) and the
   lwz lbl_88D41FC4 / lis g_ts4_event_value order. Reading the global through a volatile lvalue in
   the first block gives the target's r31=this / r30=lis (17 -> 15) but swaps lwz/lis order.
   Tried (nmo30): swap helper / xchg returning struct / field-wise float swap (t stays on stack or
   uses lfs); z and saved sharing slot 0x50 (`saved = s->color; s->color = z;`, best);
   Col* local, Src* local, direct expressions; C and C++ member; C++ ctor temp for zero;
   volatile grid (global in block1/restore, event value); pads 0-8; /O1 /Os /O2. */
struct Q5sNmo30Col { float x, y, z, w; };
struct Q5sNmo30Src { char pad0[0x190]; Q5sNmo30Col color; };
struct Q5sNmo30Root { int pad0; Q5sNmo30Src *src; };
extern "C" Q5sNmo30Root *volatile lbl_88D41FC4;
extern "C" float g_ts4_event_value;
struct Q5sNmo30Obj;
extern "C" void fn_881F1750(Q5sNmo30Obj *o, void *a);
struct Q5sNmo30Obj {
    char pad0[0x94]; unsigned char mode;
    void draw(void *a);
};

void Q5sNmo30Obj::draw(void *a)
{
    Q5sNmo30Col saved;
    if (mode == 1) {
        Q5sNmo30Src *s = lbl_88D41FC4->src;
        Q5sNmo30Col z;
        z.x = g_ts4_event_value; z.y = g_ts4_event_value; z.z = g_ts4_event_value; z.w = g_ts4_event_value;
        saved = s->color;
        s->color = z;
    }
    fn_881F1750(this, a);
    if (mode == 1)
        lbl_88D41FC4->src->color = saved;
}
