/* nearmiss: 17 off; target stores the ULARGE_INTEGER lo word through an open stack temporary (addi r10,r1,0x54; stw r31,0(r10)) as in matching-tips CL1, with r31=0, r30=&device_id, r29=ov; ours also stores lbl_88C46F43 through an extra mr r11. Tried memset of bytes, .q=0, *(&hi+1), a dev local, a C++ bool global.
 * check: fn_check_ltcg.py <abs> ts4_show_device_selector_888CB5F8=0x888CB5F8 --flags /Oc --include ts4_pad_record_find_88614938 --context src/xbox360/pr2_signin.c --context src/xbox360/pp1_pool_primer.c */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
extern void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)
#else
#include <string.h>
#endif
typedef union Q5W4ULarge { struct { u32 hi, lo; } u; unsigned long long q; } Q5W4ULarge;
typedef struct Q5W4Overlapped { u32 w[7]; } Q5W4Overlapped;
typedef struct Q5W4DevSel { char pad[0x2c]; u32 pad_index; u32 device_id; Q5W4Overlapped ov; } Q5W4DevSel;
typedef struct Q5W4PadRec { char pad[0x10]; int id; } Q5W4PadRec;
typedef struct Q5W4ModList Q5W4ModList;
typedef struct Q5W4Engine { char pad[0x234]; Q5W4ModList *modules; } Q5W4Engine;
extern Q5W4Engine *lbl_88D45B1C;
extern Q5W4PadRec *ts4_pad_record_find_88614938(Q5W4ModList *m, int pad);
extern u8 lbl_88C46F43;
extern u32 ts4_tailcall_XamShowDeviceSelectorUI_8857A6C8(int user, u32 content_type, u32 flags,
                                                           Q5W4ULarge bytes, u32 *device_id, Q5W4Overlapped *ov);

static void q5w4_zero_words(void *dst, int n)
{
    u32 *p = (u32 *)dst;
    int i;
    for (i = 0; i < n; i++)
        *p++ = 0;
}

void ts4_show_device_selector_888CB5F8(Q5W4DevSel *self)
{
    Q5W4ULarge bytes;
    Q5W4PadRec *rec;
    q5w4_zero_words(&self->ov, 7);
    self->device_id = 0;
    q5w4_zero_words(&bytes, 2);
    rec = ts4_pad_record_find_88614938(lbl_88D45B1C->modules, self->pad_index);
    ts4_tailcall_XamShowDeviceSelectorUI_8857A6C8(rec ? rec->id : -1, 1, 0x200, bytes, &self->device_id, &self->ov);
    lbl_88C46F43 = 0;
}
