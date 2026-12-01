/* q5s rules: service destructor 0x88868220 (plain route, C++). The vtable store and instance clear sit in the
 * destructor body; member destructors (reverse order) and the base destructor follow, as in fam3_service_dtor.cpp. */
extern "C" {
void ts4_destroy_owned_object(void *object);
void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *self);
void ts4_if_get_u32_lbl_88C32048_8857A1E0(void *self);
extern char lbl_880E0688[];                         /* this class's vtable */
}
/* Instance pointer. Declared static as in fam3_service_dtor.cpp: with an extern the compiler must assume it may
 * alias the members and keeps the store ahead of the +0xA0 load (5 instructions differ). */
static void *lbl_88D459DC;

#ifndef _MSC_VER
#define __forceinline inline
#endif

/* Owned object pointer, destroyed if set (same shape as fam3_service_dtor.cpp). */
struct Q5sRsOwnedRef {
    void *p;
    __forceinline ~Q5sRsOwnedRef() { if (p) ts4_destroy_owned_object(p); }
};
/* Handle released through 0x8857A1E0 only when the byte at +1 is 1. */
struct Q5sRsFlaggedHandle {
    unsigned char unk0;
    unsigned char owned;
    unsigned char pad2[6];
    void *p;
    __forceinline ~Q5sRsFlaggedHandle() { if (owned == 1) ts4_if_get_u32_lbl_88C32048_8857A1E0(p); }
};
template <void (*BASE_DTOR)(void *)>
struct Q5sRsBase1 {
    __forceinline ~Q5sRsBase1() { BASE_DTOR(this); }
};
struct Q5sRsService88868220 : Q5sRsBase1<ts4_if_call_seq_lbl_880F7EE4_88617D28> {
    void *vt;
    char pad4[0x40];
    Q5sRsOwnedRef m44;
    char pad48[0x8];
    Q5sRsOwnedRef m50;
    char pad54[0x8];
    Q5sRsOwnedRef m5C;
    char pad60[0xC];
    Q5sRsOwnedRef m6C;
    char pad70[0x8];
    Q5sRsOwnedRef m78;
    char pad7C[0x8];
    Q5sRsOwnedRef m84;
    char pad88[0x8];
    Q5sRsFlaggedHandle m90;
    char pad9C[0x4];
    Q5sRsOwnedRef mA0;
    __forceinline ~Q5sRsService88868220()
    {
        *(void *volatile *)&vt = lbl_880E0688;
        lbl_88D459DC = 0;
    }
};
/* 0x88868220: service destructor (vtable 0x880E0688, instance 0x88D459DC): owned members at +0x44..+0xA0,
 * a flagged handle at +0x90 released through 0x8857A1E0, then the base destructor 0x88617D28 */
extern "C" void ts4_service_dtor_88868220(Q5sRsService88868220 *self)
{
    self->Q5sRsService88868220::~Q5sRsService88868220();
}
