/* Top Spin 4 (Xbox 360, Swing_DLL.xex) - world: registered service object constructor, 0x888DE300.
 * Base-construct (88617D88), clear +0x1C, set the vtable lbl_880DB508, default-construct two
 * three-word vectors at +0x20/+0x2C, clear the flag byte +0x38 and publish the instance in
 * lbl_88D4594C. Byte-matched with tools/fn_check.py (/Oc) as the C++ constructor
 * ??0Q5f2qRegObj@@QAA@XZ; the two vectors as member sub-objects place the `lis` of lbl_88D4594C
 * after the vtable `addi` (plain C field stores hoist it above the `li`). */
extern "C" void *fn_88617D88(void *self);
extern "C" char lbl_880DB508[];
struct Q5f2qRegObjBase {
    const void *vt;
    char p4[0x18];
    int w1c;
    Q5f2qRegObjBase() { fn_88617D88(this); }
};
struct Q5f2qRegObjMid : Q5f2qRegObjBase {
    Q5f2qRegObjMid() { w1c = 0; vt = lbl_880DB508; }
};
struct Q5f2qVec { int a, b, c; Q5f2qVec() { a=0;b=0;c=0; } };
struct Q5f2qRegObj : Q5f2qRegObjMid {
    Q5f2qVec v20, v2c;
    unsigned char b38;
    Q5f2qRegObj();
};
extern "C" Q5f2qRegObj *lbl_88D4594C;
Q5f2qRegObj::Q5f2qRegObj()
{
    
    b38 = 0;
    lbl_88D4594C = this;
}
