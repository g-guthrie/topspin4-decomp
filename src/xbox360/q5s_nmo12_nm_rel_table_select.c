/* nmo12 2026-12-02: Swing_DLL.xex 0x88941DC8: when ts4_rel_table_find16_88941C68 finds key in the
 * self-relative table at +0x24, store key as the table's current id (+0xC).
 * Route: LTCG "/Oc /Ob1" with the callee's source as context: LTCG knows the callee leaves r4/r5 alone, so
 * self is parked in r5 and key is reused from r4 after the call; /Ob1 keeps the callee out of line. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo12RtEnt { int a, b, c, key; } Q5sNmo12RtEnt;
typedef struct Q5sNmo12RtTab { int off; u32 n; u8 pad8[4]; int cur; } Q5sNmo12RtTab;
typedef struct Q5sNmo12RtObj { char pad[0x24]; Q5sNmo12RtTab *r; } Q5sNmo12RtObj;
extern Q5sNmo12RtEnt *ts4_rel_table_find16_88941C68(Q5sNmo12RtObj *o, int key);

void ts4_rel_table_select16_88941DC8(Q5sNmo12RtObj *o, int key)
{
    if (ts4_rel_table_find16_88941C68(o, key))
        o->r->cur = key;
}
