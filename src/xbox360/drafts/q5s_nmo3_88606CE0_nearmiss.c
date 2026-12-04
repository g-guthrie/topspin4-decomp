/* nearmiss (nmo3 2026-12-02): 0x88606CE0 3 off on LTCG /Oc: clears 6 u32 at +0x84 with an stwu loop from o+0x80.
 * Best form (below, *++p pointer loop) schedules `li r11,0` after mtctr; the target has it before.
 * Index loops give addi 0x84 + subi 4 and size 0x20. Also tried: a sub-struct at +0x80, w[i+1] over a 7-word array,
 * do/while/for count-down forms, a zero local, a C++ member, /O1 /O2 /Ox. 0x88609830 inlines the same loop
 * (base 0x80), so matching this probably needs the original inline helper. Scratch: work/q5/tmp_nm/nmo3/cl*.c. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo3Six { u8 pad[0x84]; u32 w[6]; } Q5sNmo3Six;

void ts4_clear_six_88606CE0(Q5sNmo3Six *o)
{
    int n = 6;
    u32 *p = (u32 *)((u8 *)o + 0x80);
    do {
        *++p = 0;
    } while (--n);
}
