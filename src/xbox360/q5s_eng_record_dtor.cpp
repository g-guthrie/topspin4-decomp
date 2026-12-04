/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): destructor of the engine record with four growable arrays
 * (eng subsystem, Q5S round 3). Same layout as the record assigned by 0x881B8B68
 * (src/xbox360/q5s_engb_record_assign.cpp): {data, count, capFlags} arrays at +0x04 and +0x10
 * (0x30-byte elements), +0x1C (u32) and +0x2C (float); capFlags bits 0-29 capacity, bit 31 "not owned".
 * Route: LTCG (/Oc), context src/xbox360/pp1_pool_primer.c. Spec: work/specs/Q5S/q5s_eng_record_dtor.json.
 *
 * 0x881B83E8: members are destroyed last to first; an owned block goes back to the TLS allocator
 * (fn_8841A590, kind 0x17, size capacity * sizeof(T)). Matches only as the out-of-line C++ destructor
 * (decorated name; C callers use the cxx alias ts4_eng_record_dtor_881B83E8).
 * Codegen: read the masked capacity into a local before the KeTlsGetValue call (the target keeps it in a
 * saved register); computing it inside the argument list moves the data load ahead of the call.
 */
typedef unsigned int u32;
typedef unsigned char u8;
extern "C" u32 lbl_88CACF08;
extern "C" void *KeTlsGetValue(u32 index);
extern "C" void fn_8841A590(void *allocator, void *object, u32 size, int kind);

template <class T> struct Ts4GrowArrD {
    T *data;
    int count;
    int capFlags;
    ~Ts4GrowArrD()
    {
        if ((capFlags & (int)0x80000000) == 0) {
            int cap = capFlags & 0x3FFFFFFF;
            void *a = KeTlsGetValue(lbl_88CACF08);
            fn_8841A590(a, data, cap * sizeof(T), 0x17);
        }
    }
};

struct Ts4Triple48 { float v[12]; };            /* 0x30-byte element (three vectors in the assign source) */

struct Ts4EngRecordD {
    u32 f0;
    Ts4GrowArrD<Ts4Triple48> a;                 /* +0x04 */
    Ts4GrowArrD<Ts4Triple48> b;                 /* +0x10 */
    Ts4GrowArrD<u32> c;                         /* +0x1C */
    u8 d, e;                                    /* +0x28 */
    Ts4GrowArrD<float> f;                       /* +0x2C */
    ~Ts4EngRecordD();
};

/* Swing_DLL.xex 0x881B83E8 */
Ts4EngRecordD::~Ts4EngRecordD() {}
