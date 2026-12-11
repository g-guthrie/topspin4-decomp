/* nearmiss: 9 off (perm best 9); blocker: pure r30/r31 swap - target keeps parameter a in r30 (reused for lbl_880D9388) and name in r31. 0x888E4D50, 0x1A4 bytes. */
typedef unsigned int u32;
typedef unsigned char u8;
int strcmp(const char *, const char *);
#pragma intrinsic(strcmp)
typedef struct Out { u32 f0, f4, f8; } Out;
extern const char lbl_880D9360[];
extern const char lbl_880D9388[];
extern void ts4_if_set_u32_off0_8862C0E8(Out *out, const char *name);
extern Out *ts4_handle_forward_88610A48(Out *out, Out *in, u32 *key);
extern Out *ts4_handle_forward_88150770(Out *out, Out *in, u32 *key);
extern void fn_888CB140(Out *h, u32 key, const char *text);
extern void ts4_clone_byte_with_object_context(void *wrapper, const u8 *value);
static __forceinline u8 ref_invalid(Out *h) { if (h->f0 == 0 || h->f4 == 0xFFFFF) return 1; return 0; }
Out *f(Out *out, const char *a, const char *name)
{
    u8 b;
    u32 k1, k2, k3, k4, k5;
    Out h88, h68, h78, h98;
    ts4_if_set_u32_off0_8862C0E8(out, lbl_880D9360);
    k1 = 0x8D9C8933;
    ts4_handle_forward_88610A48(&h88, out, &k1);
    k2 = 0xABED8E08;
    ts4_handle_forward_88610A48(&h68, &h88, &k2);
    fn_888CB140(&h68, 0xAB662431, a);
    fn_888CB140(&h68, 0xFE11D138, name);
    k3 = 0x0D7D1D50;
    ts4_handle_forward_88150770(&h78, &h68, &k3);
    if (!ref_invalid(&h78)) {
        if (strcmp(lbl_880D9388, name) != 0) {
            b = 0;
            ts4_clone_byte_with_object_context(&h78, &b);
        } else {
            b = 1;
            ts4_clone_byte_with_object_context(&h78, &b);
        }
    }
    if (strcmp(lbl_880D9388, name) == 0) {
        b = 0;
        k4 = 0xB43E7DA2;
        ts4_clone_byte_with_object_context(ts4_handle_forward_88150770(&h98, &h68, &k4), &b);
    } else {
        b = 1;
        k5 = 0xB43E7DA2;
        ts4_clone_byte_with_object_context(ts4_handle_forward_88150770(&h98, &h68, &k5), &b);
    }
    return out;
}
