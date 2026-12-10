/* Swing_DLL.xex 0x88658DC8: destructor of a stat service class (vtable lbl_880F5170) derived from a singleton
   base (vtable lbl_880F5118, instance pointer lbl_88D45B08). Members as real C++ subobjects, after the
   fam3_service_dtor.cpp VT_SERVICE model: the sub-object at +0x54, the owned object at +0x44 and the interface
   at +0x24 are destroyed in reverse order, then the base reinstalls its vtable, clears the instance pointer
   and runs the root destructor 0x88617D28. LTCG route (/Oc); the instance pointer stays extern there. */
extern "C" {
void ts4_loop_call_seq_lbl_880D6268_8892AF80(void *p);
void ts4_destroy_owned_object(void *p);
void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *p);
extern char lbl_880F5170[];
extern char lbl_880F5118[];
extern char lbl_880D19F0[];
}
#ifndef _MSC_VER
#define __forceinline inline
#endif
extern "C" void *lbl_88D45B08;
struct Q5f2Root { __forceinline ~Q5f2Root() { ts4_if_call_seq_lbl_880F7EE4_88617D28(this); } };
struct Q5f2Iface { void *vt; __forceinline ~Q5f2Iface() { *(void *volatile *)&vt = lbl_880D19F0; } };
struct Q5f2Owned { void *p; __forceinline ~Q5f2Owned() { if (p) ts4_destroy_owned_object(p); } };
struct Q5f2Sub54 { void *u; __forceinline ~Q5f2Sub54() { ts4_loop_call_seq_lbl_880D6268_8892AF80(this); } };
struct Q5f2StatBase : Q5f2Root {
    void *vt;
    __forceinline ~Q5f2StatBase() { *(void *volatile *)&vt = lbl_880F5118; lbl_88D45B08 = 0; }
};
struct Q5f2Stat : Q5f2StatBase {
    char pad04[0x20];
    Q5f2Iface iface;   /* +0x24 */
    char pad28[0x1c];
    Q5f2Owned owned;   /* +0x44 */
    char pad48[0xc];
    Q5f2Sub54 sub54;   /* +0x54 */
    __forceinline ~Q5f2Stat() { *(void *volatile *)&vt = lbl_880F5170; }
};
extern "C" void ts4_stat_service_dtor_88658DC8(Q5f2Stat *self) { self->Q5f2Stat::~Q5f2Stat(); }
