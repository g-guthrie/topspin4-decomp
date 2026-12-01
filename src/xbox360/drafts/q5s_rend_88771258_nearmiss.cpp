/* nearmiss: 18 off; ctor storing vtable lbl_880EFD14; blocker: constants hoisted in a different order and the vtable store is scheduled too early, in both C (inline init/reset helpers) and C++ (real virtual class). Missing: the member sub-object types whose inlined ctors set the order. */
#include "include/ts4/render.h"
typedef unsigned char u8;
struct Ts4RendHandleD : Ts4RendHandle {
    Ts4RendHandleD() { offset = 0xFFFFF; node = 0; extra = 0; }
    void reset() { node = 0; extra = 0; offset = 0xFFFFF; }
};
struct Base {
    int w04, w08, w0c, w10;
    u8 b14, b15;
    int w18;
    u8 b1c;
    unsigned int hash_20;
    Base() : w04(0), w08(0), w0c(0), w10(0), b14(0), b15(0), w18(0), b1c(0), hash_20(0xB6C65665) {}
    virtual void v0();
};
struct TS4Rend880EFD14 : Base {
    int w24;
    Ts4RendHandleD h;
    TS4Rend880EFD14();
    virtual void v0();
};
TS4Rend880EFD14::TS4Rend880EFD14() : w24(0) { h.reset(); }
