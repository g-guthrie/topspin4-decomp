/* NEAR-MISS draft, Swing_DLL.xex 0x888E01E0 (pub, 0x2e4): 2 instructions off (plain route, flags []).
 * Publishes a found world item: default/int "64A3FDE0" slot set to -1, three floats on the
 * 725D27D9/2D870A80 child, then on the root's DA16420F child the item id (81180FED) and two bytes.
 * Only remaining diff, at 0x888E0438: target emits `lis r9,0x8118` before `lwz r7,0x94(r1)`
 * (item.f4); this source emits them swapped. Everything else (frame, slots, branches) matches.
 * Levers found: every temporary handle and the u32 value live in their own block scope (slots
 * then pack after the named locals, in the target order); the root at self+0x4c tests f0 as a
 * signed int (cmpwi) and is filled field-wise. Sibling 0x888E04C8 has the same shape.
 * Keep the fn_ name: d2e_script_number_arg_calls_88782F60.c calls it. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2mPaH { void *f0; u32 f4, f8; } Q5f2mPaH;
typedef struct Q5f2mPaRoot { int f0; u32 f4, f8; } Q5f2mPaRoot;
typedef struct Q5f2mPaSelf { char pad00[0x4c]; Q5f2mPaRoot root; } Q5f2mPaSelf;
extern float lbl_88C6D0D4;
extern const u8 lbl_880CBA07[];
extern const char lbl_880DAE20[];
extern Q5f2mPaH *ts4_world_find_handle_888C92A0(Q5f2mPaH *out, Q5f2mPaSelf *self, int value);
extern Q5f2mPaH *ts4_handle_forward_88150770(Q5f2mPaH *out, Q5f2mPaH *in, u32 *key);
extern Q5f2mPaH *ts4_handle_forward_88610A48(Q5f2mPaH *out, Q5f2mPaH *in, u32 *key);
extern Q5f2mPaH *ts4_handle_forward_88610778(Q5f2mPaH *out, Q5f2mPaH *in, u32 *key);
extern Q5f2mPaH *ts4_init_range_and_run_service_opt_881644F0(Q5f2mPaH *out, Q5f2mPaH *in, u32 *key, u32 count);
extern Q5f2mPaH *ts4_init_range_and_run_service_opt_88164450(Q5f2mPaH *out, Q5f2mPaH *in, u32 *key, u32 count);
extern Q5f2mPaH *ts4_init_range_and_run_service_8816C8A0(Q5f2mPaH *out, Q5f2mPaH *in, u32 *key);
extern Q5f2mPaH *ts4_if_set_u32_off0_8862C0E8(Q5f2mPaH *out, const char *path);
extern void ts4_get_u32_off0_8822AFE8(Q5f2mPaH *h, const u32 *value);
extern void ts4_get_u32_off0_8816CD98(Q5f2mPaH *h, const float *value);
extern void ts4_clone_byte_with_object_context(Q5f2mPaH *h, const u8 *value);
static __forceinline u8 q5f2m_pa_root_invalid(const Q5f2mPaRoot *h) { if (h->f0 == 0 || h->f4 == 0xFFFFF) return 1; return 0; }
static __forceinline u8 q5f2m_pa_invalid(const Q5f2mPaH *h) { if (h->f0 == 0 || h->f4 == 0xFFFFF) return 1; return 0; }

void fn_888E01E0(Q5f2mPaSelf *self, int id)
{
    Q5f2mPaH item, a, c, d, e;
    Q5f2mPaRoot *root;
    u32 k0, k1, k3, k4, k5, k6, k7, k8, k9, k10, k11;
    ts4_world_find_handle_888C92A0(&item, self, id);
    if (q5f2m_pa_invalid(&item))
        return;
    k0 = 0x64A3FDE0;
    ts4_handle_forward_88150770(&a, &item, &k0);
    if (q5f2m_pa_invalid(&a)) {
        k1 = 0x64A3FDE0;
        { Q5f2mPaH tmp; a = *ts4_init_range_and_run_service_opt_881644F0(&tmp, &item, &k1, 4); }
    }
    { u32 v = 0xFFFFFFFF;
    ts4_get_u32_off0_8822AFE8(&a, &v); }
    k3 = 0x725D27D9;
    ts4_handle_forward_88610A48(&c, &item, &k3);
    if (!q5f2m_pa_invalid(&a)) {
        k4 = 0x2D870A80;
        ts4_handle_forward_88610A48(&d, &c, &k4);
        if (!q5f2m_pa_invalid(&d)) {
            k5 = 0xB7B2364B;
            { Q5f2mPaH tmp; ts4_get_u32_off0_8816CD98(ts4_handle_forward_88150770(&tmp, &d, &k5), &lbl_88C6D0D4); }
            k6 = 0xC0B506DD;
            { Q5f2mPaH tmp; ts4_get_u32_off0_8816CD98(ts4_handle_forward_88150770(&tmp, &d, &k6), &lbl_88C6D0D4); }
            k7 = 0x59BC5767;
            { Q5f2mPaH tmp; ts4_get_u32_off0_8816CD98(ts4_handle_forward_88150770(&tmp, &d, &k7), &lbl_88C6D0D4); }
        }
    }
    root = &self->root;
    if (q5f2m_pa_root_invalid(root)) {
        { Q5f2mPaH tmp; Q5f2mPaH *r = ts4_if_set_u32_off0_8862C0E8(&tmp, lbl_880DAE20);
        root->f0 = (int)r->f0; root->f4 = r->f4; root->f8 = r->f8; }
    }
    k8 = 0xDA16420F;
    ts4_handle_forward_88610778(&e, (Q5f2mPaH *)root, &k8);
    { Q5f2mPaH tmp; u32 v; k9 = 0x81180FED; v = (&item)->f4; ts4_get_u32_off0_8822AFE8(ts4_init_range_and_run_service_8816C8A0(&tmp, &e, &k9), &v); }
    k10 = 0x31CFEB8D;
    { Q5f2mPaH tmp; ts4_clone_byte_with_object_context(ts4_init_range_and_run_service_opt_88164450(&tmp, &e, &k10, 0), lbl_880CBA07); }
    k11 = 0xB01F4F95;
    { Q5f2mPaH tmp; ts4_clone_byte_with_object_context(ts4_init_range_and_run_service_opt_88164450(&tmp, &e, &k11, 0), lbl_880CBA07); }
}
