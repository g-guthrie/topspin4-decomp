/* Display (g_Display, lbl_88D45AD4) flags read from xdata. LTCG route, /Oc. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Ts4Handle16 { u32 a, b, c, d; } Ts4Handle16;
typedef struct Ts4XdataRef { u32 node; u32 offset; u32 extra; } Ts4XdataRef;

/* Pam Display renderer object (docs/renderer-map.md 1.1). */
typedef struct Ts4Display {
    char pad_00000[0x15649];
    u8 f_15649;             /* +0x15649 V 88701CE0: inverse of the xdata bool 0xF40CCD04 */
} Ts4Display;

extern Ts4Display *lbl_88D45AD4;
extern Ts4XdataRef *ts4_handle_forward_88150770(Ts4XdataRef *out, Ts4Handle16 *handle, u32 *type_hash);
extern u32 ts4_gp0_xdata_get_bool_88163C60(Ts4XdataRef *ref);

/* Typed child `key` of the handle read as a bool; 0 when the child does not exist. */
static __inline u32 ts4_rend_xdata_bool(Ts4Handle16 *handle, u32 key)
{
    u32 hash = key;
    Ts4XdataRef tmp;
    Ts4XdataRef *r = ts4_handle_forward_88150770(&tmp, handle, &hash);
    if (r->offset == 0xfffff)
        return 0;
    return ts4_gp0_xdata_get_bool_88163C60(r);
}

/* 0x88701CE0: set the display flag at +0x15649 to "xdata bool 0xF40CCD04 is false". */
void ts4_rend_display_set_flag_15649_88701CE0(Ts4Handle16 handle)
{
    lbl_88D45AD4->f_15649 = 0 == (u8)ts4_rend_xdata_bool(&handle, 0xF40CCD04);
}
