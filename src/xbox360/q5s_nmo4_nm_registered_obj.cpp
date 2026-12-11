/* 0x888C80A0: constructor of a game object that registers itself as the single instance in lbl_88D4595C.
 * Runs the common base constructor 0x88617D88, clears +0x1C and sets the vtable lbl_880DB92C, initialises two
 * 12-byte id ranges at +0x20/+0x2C ({0, 0xFFFFF, 0}), clears the words +0x38..+0x58, +0x64 and the flag +0x4C,
 * then stores this in lbl_88D4595C.
 * Match (nmo4 2026-12-02, plain /Oc, C++ constructor ??0Ts4Nmo4RegObj@@QAA@XZ): the 0xFFFFF id of the range is stored
 * through a pointer to the field (lever N), which moves the `lis` of lbl_88D4595C after the vtable store.
 * The vtable is the extern label lbl_880DB92C, so no vtable or other function is emitted here. */
extern "C" void *fn_88617D88(void *self); /* common base constructor, not matched yet */
extern "C" char lbl_880DB92C[];

struct Ts4Nmo4RegObjBase {
    const void *vt;
    char p4[0x18];
    int w1c;
    Ts4Nmo4RegObjBase() { fn_88617D88(this); }
};
struct Ts4Nmo4RegObjMid : Ts4Nmo4RegObjBase {
    Ts4Nmo4RegObjMid() { w1c = 0; vt = lbl_880DB92C; }
};
struct Ts4Nmo4RegObjRange {
    int lo, id, cur;
    Ts4Nmo4RegObjRange()
    {
        int *p;
        lo = 0;
        cur = 0;
        p = &id;
        *p = 0xfffff;
    }
};
struct Ts4Nmo4RegObj : Ts4Nmo4RegObjMid {
    Ts4Nmo4RegObjRange r20;   /* +0x20 */
    Ts4Nmo4RegObjRange r2c;   /* +0x2C */
    int a38, a3c, a40, a44, a48;
    unsigned char b4c;        /* +0x4C */
    int a50, a54, a58, a5c, a60, a64;
    Ts4Nmo4RegObj();
};
extern "C" Ts4Nmo4RegObj *lbl_88D4595C;

Ts4Nmo4RegObj::Ts4Nmo4RegObj()
{
    a38 = 0; a3c = 0; a40 = 0; a44 = 0; a48 = 0;
    b4c = 0;
    a50 = 0; a54 = 0; a58 = 0; a64 = 0;
    lbl_88D4595C = this;
}
