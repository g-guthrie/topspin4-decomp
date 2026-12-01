/* Engine core: publish a tuning record into the XData tree (subsystem eng, Q5S round 3, solver engb).
 * Swing_DLL.xex 0x8863C708, LTCG route, /Oc. Called from 0x8863D068 when the owner's dirty byte +0x1A1 is set.
 * The XData node's "set bytes" call is a real C++ virtual (slot 11); a C function-pointer cast schedules the
 * next key store 4 instructions differently. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned long long u64;
/* XData node object behind a handle; slot 11 copies n bytes into the node. */
struct Out;
struct Ts4Obj {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void set_bytes(struct Out *h, u32 a, const void *s, u64 n);
};
/* 12-byte XData handle {node, offset (0xFFFFF = none), extra}. */
typedef struct Out { struct Ts4Obj *f0; u32 f4, f8; } Out;
typedef struct In { void *svc; u32 tag; } In;
/* lbl_88D45A60: engine globals; +0x2C4 is the XData root handle. */
typedef struct Glob { char pad[0x2c4]; Out root; } Glob;
/* Record at owner+0xA4: self-relative six-field block at +0x00 (-1 = none), then scalar settings. */
typedef struct Rec {
    int rel;               /* +0x00 self-relative offset of the optional block */
    char p04[0x40];
    u32 f44, f48, f4c, f50, f54, f58, f5c, f60, f64;
    u32 p68;
    u32 f6c;
    void *data;            /* +0x70 */
    u32 f74, f78, f7c, f80;
    char p84[0x18];
    u32 f9c;
} Rec;
/* Owner object: +0xA4 record, +0x114 payload bytes (record +0x70), +0x140 u32 published first. */
typedef struct SelfV { char p00[0x114]; void *data; char p118[0x28]; u32 f140; } SelfV;
extern "C" Glob *lbl_88D45A60;
extern "C" const u8 lbl_880C88D2[];
extern "C" void ts4_handle_forward_88610778(Out *out, Out *in, u32 *key);
extern "C" Out *ts4_init_range_and_run_service_opt_88164450(Out *out, In *in, u32 *key, u32 count);
extern "C" Out *ts4_init_range_and_run_service_opt_88164F60(Out *out, In *in, u32 *key, u32 count);
extern "C" Out *ts4_init_range_and_run_service_opt_88176F70(Out *out, In *in, u32 *key, u32 count);
extern "C" Out *ts4_init_range_and_run_service_opt_881B2948(Out *out, In *in, u32 *key, u32 count);
extern "C" Out *ts4_init_range_and_run_service_88164ED0(Out *out, In *in, u32 *key);
extern "C" Out *ts4_init_range_and_run_service_8816C8A0(Out *out, In *in, u32 *key);
extern "C" void ts4_clone_byte_with_object_context(Out *p, const u8 *src);
extern "C" void ts4_get_u32_off0_8822AFE8(Out *p, const void *src);
extern "C" void ts4_get_u32_off0_8816CD98(Out *p, const void *src);

/* Unless the payload pointer is null: forward the XData root by hash 0x721F9BEA, then write the payload
 * ((count+1)*2 bytes), the owner u32 and each record field under its hash key; the self-relative block is
 * written only when present. */
extern "C" void ts4_xdata_publish_record_8863C708(SelfV *self)
{
    Rec *r = (Rec *)((char *)self + 0xa4);
    void *data = self->data;
    u32 k1, k2, k3, k4, k5, k6, k7, k8, k9, k10, k11, k12, k13, k14, k15, k16, k17, k18, k19, k20, k21, k22, k23, k24, k25;
    u32 neg;
    u32 n;
    u8 b;
    Out x, o1, t;
    if (data == 0)
        return;
    k1 = 0x721F9BEAu;
    ts4_handle_forward_88610778(&o1, &lbl_88D45A60->root, &k1);
    k2 = 0xB01F4F95u;
    ts4_init_range_and_run_service_opt_88164450(&x, (In *)&o1, &k2, 0);
    ts4_clone_byte_with_object_context(&x, &lbl_880C88D2[1]);
    k3 = 0xA6D492A4u;
    n = (r->f7c + 1) * 2;
    {
        Out *p = ts4_init_range_and_run_service_opt_881B2948(&t, (In *)&o1, &k3, n);
        x = *p;
        x.f0->set_bytes(&x, x.f4, data, n);
    }
    k4 = 0x3B6C7797u;
    x = *ts4_init_range_and_run_service_opt_88164F60(&t, (In *)&o1, &k4, 0);
    ts4_get_u32_off0_8822AFE8(&x, &self->f140);
    k5 = 0x70A6A7ECu;
    x = *ts4_init_range_and_run_service_opt_88164F60(&t, (In *)&o1, &k5, 0);
    ts4_get_u32_off0_8822AFE8(&x, &r->f78);
    k6 = 0x9F6EE213u;
    x = *ts4_init_range_and_run_service_88164ED0(&t, (In *)&o1, &k6);
    ts4_get_u32_off0_8816CD98(&x, &r->f44);
    k7 = 0xFF10C545u;
    x = *ts4_init_range_and_run_service_88164ED0(&t, (In *)&o1, &k7);
    ts4_get_u32_off0_8816CD98(&x, &r->f48);
    k8 = 0x85E93AE5u;
    x = *ts4_init_range_and_run_service_88164ED0(&t, (In *)&o1, &k8);
    ts4_get_u32_off0_8816CD98(&x, &r->f4c);
    k9 = 0x273C0454u;
    x = *ts4_init_range_and_run_service_88164ED0(&t, (In *)&o1, &k9);
    ts4_get_u32_off0_8816CD98(&x, &r->f50);
    k10 = 0x3F8A88A3u;
    x = *ts4_init_range_and_run_service_88164ED0(&t, (In *)&o1, &k10);
    ts4_get_u32_off0_8816CD98(&x, &r->f74);
    k11 = 0xF22DC3F9u;
    x = *ts4_init_range_and_run_service_opt_88176F70(&t, (In *)&o1, &k11, 0);
    b = (u8)r->f54;
    ts4_clone_byte_with_object_context(&x, &b);
    k12 = 0x98ABBA59u;
    x = *ts4_init_range_and_run_service_opt_88164450(&t, (In *)&o1, &k12, 0);
    b = r->f58 == 1;
    ts4_clone_byte_with_object_context(&x, &b);
    k13 = 0x402BC402u;
    x = *ts4_init_range_and_run_service_opt_88176F70(&t, (In *)&o1, &k13, 0);
    b = (u8)r->f5c;
    ts4_clone_byte_with_object_context(&x, &b);
    k14 = 0x95411E54u;
    x = *ts4_init_range_and_run_service_opt_88176F70(&t, (In *)&o1, &k14, 0);
    b = (u8)r->f60;
    ts4_clone_byte_with_object_context(&x, &b);
    k15 = 0x7F3DEB60u;
    x = *ts4_init_range_and_run_service_8816C8A0(&t, (In *)&o1, &k15);
    ts4_get_u32_off0_8822AFE8(&x, &r->f64);
    k16 = 0x7D79A84Du;
    {
        Out *p = ts4_init_range_and_run_service_8816C8A0(&t, (In *)&o1, &k16);
        neg = 0xFFFFFFFFu;
        x = *p;
    }
    ts4_get_u32_off0_8822AFE8(&x, &neg);
    k17 = 0xE2D559C6u;
    x = *ts4_init_range_and_run_service_88164ED0(&t, (In *)&o1, &k17);
    ts4_get_u32_off0_8816CD98(&x, &r->f6c);
    k18 = 0x8C5675EAu;
    x = *ts4_init_range_and_run_service_88164ED0(&t, (In *)&o1, &k18);
    ts4_get_u32_off0_8816CD98(&x, &r->f80);
    if (r->rel != -1) {
        k19 = 0x337B2242u;
        x = *ts4_init_range_and_run_service_opt_88164450(&t, (In *)&o1, &k19, 0);
        ts4_clone_byte_with_object_context(&x, &lbl_880C88D2[0]);
        k20 = 0x9571E6A6u;
        x = *ts4_init_range_and_run_service_88164ED0(&t, (In *)&o1, &k20);
        ts4_get_u32_off0_8816CD98(&x, (char *)r + r->rel);
        k21 = 0x6130B528u;
        x = *ts4_init_range_and_run_service_88164ED0(&t, (In *)&o1, &k21);
        ts4_get_u32_off0_8816CD98(&x, (char *)r + r->rel + 4);
        k22 = 0x217285DDu;
        x = *ts4_init_range_and_run_service_8816C8A0(&t, (In *)&o1, &k22);
        ts4_get_u32_off0_8822AFE8(&x, (char *)r + r->rel + 8);
        k23 = 0xAC56585Au;
        x = *ts4_init_range_and_run_service_88164ED0(&t, (In *)&o1, &k23);
        ts4_get_u32_off0_8816CD98(&x, (char *)r + r->rel + 0xc);
        k24 = 0xA4396AC8u;
        x = *ts4_init_range_and_run_service_88164ED0(&t, (In *)&o1, &k24);
        ts4_get_u32_off0_8816CD98(&x, (char *)r + r->rel + 0x10);
        k25 = 0x5D0B214Au;
        x = *ts4_init_range_and_run_service_opt_88164450(&t, (In *)&o1, &k25, 0);
        ts4_clone_byte_with_object_context(&x, (const u8 *)r + r->rel + 0x14);
    }
}
