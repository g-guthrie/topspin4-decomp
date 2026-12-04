/* nearmiss: 8 off; (1) the "Unnamed" literal ld at +0x54 has no relocation in the split (lis r9,0x880e / ld -0x2a54), so fn_check reports a relocation-layout difference whatever the source (tool limit); (2) r5/r6/r7 rotation between the flag ori temp and the two -1 constants. */
/* cont r10: constructor of a named object bound to a per-thread slot table ("Unnamed" default name). */
typedef unsigned char u8;
typedef unsigned int u32;
#ifdef _MSC_VER
extern "C" char *strcpy(char *, const char *);
#pragma intrinsic(strcpy)
#else
#include <string.h>
#endif
extern "C" {
extern void *lbl_88D459B4;
u8 *ts4_input_thread_slot_data_88883CD0(void *g);
}
struct Q5sContNamedBase {
    u32 f04;
    char name[0x64];
    u32 slot_off;
    u32 f70;
    int f74;
    u8 hi : 1;
    u8 lo : 7;
    Q5sContNamedBase() { hi = 1; f04 = 0; }
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
struct Q5sContNamedObj880DD5B8 : Q5sContNamedBase {
    Q5sContNamedObj880DD5B8();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
/* 0x88197E10 */
Q5sContNamedObj880DD5B8::Q5sContNamedObj880DD5B8()
{
    slot_off = (u32)-1;
    f70 = 0;
    f74 = -1;
    strcpy(name, "Unnamed");
    {
        u8 *base = ts4_input_thread_slot_data_88883CD0(lbl_88D459B4) + 0x18;
        u8 *q = slot_off + base;
        q[1] = 0;
    }
}
