/* Swing_DLL.xex 0x8894D298: forwards the global data handle lbl_88C6B428 by hash 0xCCF56403 into *out, writes *b, *a, *c to
 * fields 0xF59526D0, 0x5E3D69DD, 0xB21C82E8 (ts4_handle_set_str_field_8861CE00), clears flag 0xB01F4F95; returns out. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Out { u32 f0, f4, f8; } Out;
typedef struct In { void *svc; u32 tag; } In;
extern Out lbl_88C6B428;
typedef struct Ts4Obj { void **vt; } Ts4Obj;
typedef void *(*Ts4Slot10)(Ts4Obj *self, Out *arg, u32 a, u32 b);
extern void ts4_handle_forward_88610778(Out *out, Out *in, u32 *key);
typedef struct Ts4Hash { u32 v; } Ts4Hash;
void *ts4_handle_set_str_field_8861CE00(Out *out, Out *in, Ts4Hash hash, u32 value);
extern void *ts4_init_range_and_run_service_opt_88164450(Out *out, In *in, u32 *key, u32 count);
#define TS4_SLOT10(q, n) ((Ts4Slot10)((Ts4Obj *)(unsigned long)(q)->f0)->vt[10])((Ts4Obj *)(unsigned long)(q)->f0, (q), (q)->f4, (n))

Out *ts4_make_triple_handle_8894D298(Out *out, const u32 *a, const u32 *b, const u32 *c)
{
    u32 k1, k3;
    Out key;
    Out *p;
    Out tmp;
    k1 = 0xCCF56403u;
    key = lbl_88C6B428;
    ts4_handle_forward_88610778(out, &key, &k1);
    { Ts4Hash h; h.v = 0xF59526D0u; ts4_handle_set_str_field_8861CE00(&tmp, out, h, *b); }
    { Ts4Hash h; h.v = 0x5E3D69DDu; ts4_handle_set_str_field_8861CE00(&tmp, out, h, *a); }
    { Ts4Hash h; h.v = 0xB21C82E8u; ts4_handle_set_str_field_8861CE00(&tmp, out, h, *c); }
    k3 = 0xB01F4F95u;
    p = (Out *)ts4_init_range_and_run_service_opt_88164450(&tmp, (In *)out, &k3, 0);
    *(u8 *)TS4_SLOT10(p, 1) = 0;
    return out;
}
