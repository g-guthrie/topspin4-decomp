/* Swing_DLL.xex 0x888BF938 (cam): bind the handle (888B8F58), then read two extras. +0x28 = int value of the
 * handle named by the text child 0x92052CB5 (0 when the child, the text or the named handle is missing);
 * +0x38 = u32 child 0xA5C40805, 0 when missing. Plain route.
 * Codegen notes: (1) the named handle is returned BY VALUE from an inline lookup and passed BY VALUE to an
 * inline int reader; the two inline scopes are disjoint, so MSVC packs both 12-byte objects into one slot
 * and leaves the self-copy (stw r9/r10/r11 to the slot just read). (2) the +0x38 store is a ternary; an
 * if/else adds a fourth use of 0 and the zero is hoisted into r29. (3) the text object is 12 bytes. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2iCbHandle { void *tree; u32 id; u32 extra; } Q5f2iCbHandle;
typedef struct Q5f2iCbStr { char *first; char *last; char *cap; } Q5f2iCbStr;
typedef struct Q5f2iCbSelf { char p0[0x28]; int f28; char p2c[0xc]; u32 f38; } Q5f2iCbSelf;
extern void ts4_bind_read_fe11d138_888B8F58(Q5f2iCbSelf *self, Q5f2iCbHandle h);
extern Q5f2iCbHandle *ts4_handle_forward_88150770(Q5f2iCbHandle *out, Q5f2iCbHandle *in, u32 *key);
extern void ts4_pool_str8_ctor_8816D1A8(Q5f2iCbStr *s);
extern void ts4_text_assign_xref_88176E18(Q5f2iCbStr *s, Q5f2iCbHandle h);
extern void ts4_if_set_u32_off0_8862BE08(Q5f2iCbHandle *out, const char *path);
extern int ts4_gp0_xdata_get_int32_88163D18(Q5f2iCbHandle *h);
extern u32 ts4_if_get_u32_off0_8816CE90(Q5f2iCbHandle *h);
extern void ts4_destroy_owned_object(void *p);
#ifndef _MSC_VER
#define __forceinline inline
#endif
static __forceinline u8 q5f2i_cb_invalid(const Q5f2iCbHandle *h) { if (h->tree == 0 || h->id == 0xFFFFF) return 1; return 0; }
static __forceinline int q5f2i_cb_int(Q5f2iCbHandle h) { return ts4_gp0_xdata_get_int32_88163D18(&h); }
static __forceinline Q5f2iCbHandle q5f2i_cb_lookup(const char *path) { Q5f2iCbHandle x; ts4_if_set_u32_off0_8862BE08(&x, path); return x; }
static __forceinline void q5f2i_cb_read28(Q5f2iCbSelf *self, const char *path)
{
    Q5f2iCbHandle r = q5f2i_cb_lookup(path);
    if (!q5f2i_cb_invalid(&r))
        self->f28 = q5f2i_cb_int(r);
}
static __forceinline void q5f2i_cb_read38(Q5f2iCbSelf *self, Q5f2iCbHandle *h, u32 *key)
{
    Q5f2iCbHandle y;
    Q5f2iCbHandle *r = ts4_handle_forward_88150770(&y, h, key);
    self->f38 = r->id == 0xFFFFF ? 0 : ts4_if_get_u32_off0_8816CE90(r);
}
void ts4_cam_bind_read_extras_888BF938(Q5f2iCbSelf *self, Q5f2iCbHandle h)
{
    Q5f2iCbHandle child;
    u32 k1, k2;
    ts4_bind_read_fe11d138_888B8F58(self, h);
    self->f28 = 0;
    k1 = 0x92052CB5;
    ts4_handle_forward_88150770(&child, &h, &k1);
    if (!q5f2i_cb_invalid(&child)) {
        Q5f2iCbStr s;
        ts4_pool_str8_ctor_8816D1A8(&s);
        ts4_text_assign_xref_88176E18(&s, child);
        if (s.first != s.last)
            q5f2i_cb_read28(self, s.first);
        ts4_destroy_owned_object(s.first);
    }
    k2 = 0xA5C40805;
    q5f2i_cb_read38(self, &h, &k2);
}
