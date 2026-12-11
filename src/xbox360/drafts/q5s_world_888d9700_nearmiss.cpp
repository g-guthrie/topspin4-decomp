/* nearmiss: 33 off with /DT=3 (0x888D9700, plain, C++ ctor ??0TS4Obj880DB2B4@@QAA@I@Z, vtable lbl_880DB2B4); loop body and all stores exact; blocker: scheduling only - position of li 0x64 / lis hash / lis 0.0 among the list zeroing in the prologue, and the load order of the three limit constants (target 0x75c,0x35c,0x458 into f0,f13,f12; 12 source orders tried) */
/* Constructor of the world tracker class with vtable lbl_880DB2B4 (Swing_DLL.xex). */
typedef unsigned int u32;

extern "C" float g_ts4_script_constants[];

struct Q5sWorldTrk_List {
    u32 w[5];
    Q5sWorldTrk_List() { for (int i = 0; i < 5; i++) w[i] = 0; }
};

struct Q5sWorldTrk_Ref {
    u32 obj;
    u32 key;
    Q5sWorldTrk_Ref() : obj(0), key(0) {}
};

struct Q5sWorldTrk_V3 {
    float x, y, z;
#if W == 1
    Q5sWorldTrk_V3() {}
    Q5sWorldTrk_V3(float a, float b, float c) : x(a), y(b), z(c) {}
#endif
    void set(float a, float b, float c) { x = a; y = b; z = c; }
    void setr(float c, float b, float a) { x = a; y = b; z = c; }
    void set2(const float &a, const float &b, const float &c) { x = a; y = b; z = c; }
    void set3(float a, float b, float c) { float ta = a, tb = b, tc = c; x = ta; y = tb; z = tc; }
};

struct Q5sWorldTrk_Slot {
    Q5sWorldTrk_V3 a, b, c;
    Q5sWorldTrk_Ref ref;
    int index;
    Q5sWorldTrk_Slot()
    {
#if W == 1
        a = Q5sWorldTrk_V3(0.0f, 0.0f, 0.0f);
        b = Q5sWorldTrk_V3(0.0f, 0.0f, 0.0f);
        c = Q5sWorldTrk_V3(0.0f, 0.0f, 0.0f);
#else
        a.set(0.0f, 0.0f, 0.0f);
        b.set(0.0f, 0.0f, 0.0f);
        c.set(0.0f, 0.0f, 0.0f);
#endif
        ref.obj = 0;
        ref.key = 0xDFA2AFF1;
        index = -1;
    }
};

struct Q5sWorldTrk_Block {
#if B == 2
    u32 a, b, c, d, e, f, g, h, i, j, k, l;
#else
    u32 w[12];
#endif
#if B == 1
    Q5sWorldTrk_Block() { for (int i = 0; i < 12; i++) w[i] = 0; }
#elif B == 2
    Q5sWorldTrk_Block() : a(0), b(0), c(0), d(0), e(0), f(0), g(0), h(0), i(0), j(0), k(0), l(0) {}
#else
    Q5sWorldTrk_Block() { w[0] = 0; w[1] = 0; w[2] = 0; w[3] = 0; w[4] = 0; w[5] = 0; w[6] = 0; w[7] = 0; w[8] = 0; w[9] = 0; w[10] = 0; w[11] = 0; }
#endif
};

struct TS4Obj880DB2B4 {
    u32 owner;                      /* +0x04 */
    Q5sWorldTrk_List l0, l1, l2, l3, l4, l5, l6; /* +0x08 */
    Q5sWorldTrk_Block blk;          /* +0x94 */
    char padc4[0x25c - 0xc4];
    Q5sWorldTrk_Slot slots[100];    /* +0x25c */
    Q5sWorldTrk_V3 lim;             /* +0x151c */

    TS4Obj880DB2B4(u32 o);
    virtual void m0();
};

TS4Obj880DB2B4::TS4Obj880DB2B4(u32 o) : owner(o)
{
#if W == 1
    lim = Q5sWorldTrk_V3(g_ts4_script_constants[0x75c / 4], g_ts4_script_constants[0x35c / 4], g_ts4_script_constants[0x458 / 4]);
#else
#if T == 1
    Q5sWorldTrk_V3 t;
    t.x = g_ts4_script_constants[0x75c / 4];
    t.y = g_ts4_script_constants[0x35c / 4];
    t.z = g_ts4_script_constants[0x458 / 4];
    lim = t;
#elif T == 2
    lim.set2(g_ts4_script_constants[0x75c / 4], g_ts4_script_constants[0x35c / 4], g_ts4_script_constants[0x458 / 4]);
#elif T == 3
    float lz = g_ts4_script_constants[0x458 / 4];
    float lx = g_ts4_script_constants[0x75c / 4];
    float ly = g_ts4_script_constants[0x35c / 4];
    lim.set(lx, ly, lz);
#elif T == 5
    lim.setr(g_ts4_script_constants[0x458 / 4], g_ts4_script_constants[0x35c / 4], g_ts4_script_constants[0x75c / 4]);
#elif T == 6
    float lx = g_ts4_script_constants[0x75c / 4];
    float ly = g_ts4_script_constants[0x35c / 4];
    float lz = g_ts4_script_constants[0x458 / 4];
    lim.x = lx; lim.y = ly; lim.z = lz;
#elif T == 10
    float lx = g_ts4_script_constants[0x75c / 4];
    float ly = g_ts4_script_constants[0x35c / 4];
    float lz = g_ts4_script_constants[0x458 / 4];
    lim.x = lx; lim.y = ly; lim.z = lz;
#elif T == 11
    float lx = g_ts4_script_constants[0x75c / 4];
    float lz = g_ts4_script_constants[0x458 / 4];
    float ly = g_ts4_script_constants[0x35c / 4];
    lim.x = lx; lim.y = ly; lim.z = lz;
#elif T == 12
    float ly = g_ts4_script_constants[0x35c / 4];
    float lx = g_ts4_script_constants[0x75c / 4];
    float lz = g_ts4_script_constants[0x458 / 4];
    lim.x = lx; lim.y = ly; lim.z = lz;
#elif T == 13
    float ly = g_ts4_script_constants[0x35c / 4];
    float lz = g_ts4_script_constants[0x458 / 4];
    float lx = g_ts4_script_constants[0x75c / 4];
    lim.x = lx; lim.y = ly; lim.z = lz;
#elif T == 14
    float lz = g_ts4_script_constants[0x458 / 4];
    float lx = g_ts4_script_constants[0x75c / 4];
    float ly = g_ts4_script_constants[0x35c / 4];
    lim.x = lx; lim.y = ly; lim.z = lz;
#elif T == 15
    float lz = g_ts4_script_constants[0x458 / 4];
    float ly = g_ts4_script_constants[0x35c / 4];
    float lx = g_ts4_script_constants[0x75c / 4];
    lim.x = lx; lim.y = ly; lim.z = lz;
#elif T == 4
    lim.set3(g_ts4_script_constants[0x75c / 4], g_ts4_script_constants[0x35c / 4], g_ts4_script_constants[0x458 / 4]);
#else
    float lx = g_ts4_script_constants[0x75c / 4];
    float ly = g_ts4_script_constants[0x35c / 4];
    float lz = g_ts4_script_constants[0x458 / 4];
    lim.set(lx, ly, lz);
#endif
#endif
}
