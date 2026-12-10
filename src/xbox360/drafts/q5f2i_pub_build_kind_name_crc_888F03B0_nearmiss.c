/* nearmiss: 0 code bytes off; fn_check FAILs only on the split's false relocation (perm not needed).
 * Blocker (tool/config): the kind hash 0x88C0F552 at +0xF8 (lis/ori) is taken by the split as
 * REFHI/REFLO lbl_88C0F552 (.data). It is a constant; add ".data:0x88C0F552" to
 * config/54540859/block_relocations.json, then this source should MATCH unchanged (plain route).
 * Swing_DLL.xex 0x888F03B0 (pub): build "<root><lbl_880DA188><lbl_880DA190><kind tag>" where root depends on
 * lbl_88D45A48+0x84 and the tag on info(+0x40)->kind(+0x6F8), and store its CRC at info+0x6EC.
 * Codegen note: the root pick is an if/else with two ctor calls (tail-merged; a ternary moves `addi r3`). */
#ifndef _MSC_VER
#include <string.h>
#else
unsigned int strlen(const char *s);
#pragma intrinsic(strlen)
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2iNkSbuf { char *first; char *last; char buf[0x34]; char *limit; } Q5f2iNkSbuf;
typedef struct Q5f2iNkText { char *first; char *last; } Q5f2iNkText;
typedef struct Q5f2iNkCfg { char p0[0x84]; u8 f84; } Q5f2iNkCfg;
typedef struct Q5f2iNkInfo { char p0[0x6ec]; u32 name_crc; char p6f0[8]; u32 kind; } Q5f2iNkInfo;
typedef struct Q5f2iNkSelf { char p0[0x40]; Q5f2iNkInfo *info; } Q5f2iNkSelf;
extern Q5f2iNkCfg *lbl_88D45A48;
extern const char lbl_880DA120[], lbl_880DA138[], lbl_880DA14C[], lbl_880DA150[], lbl_880DA158[], lbl_880DA160[], lbl_880DA168[], lbl_880DA174[], lbl_880DA180[], lbl_880DA188[], lbl_880DA190[];
extern void ts4_sbuf_ctor_init_88181138(Q5f2iNkSbuf *s);
extern void ts4_sbuf_ctor_881810D0(Q5f2iNkSbuf *s, const char *text);
extern void ts4_byte_string_assign_8817D8B8(Q5f2iNkSbuf *dst, const Q5f2iNkSbuf *src);
extern void ts4_assign_formatted_text(Q5f2iNkText *dst, const char *text);
extern void fn_8816CAA0(Q5f2iNkText *dst, const char *text);
extern void ts4_fixed_string_append_88186C00(Q5f2iNkSbuf *self, const char *from, const char *to);
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
extern void ts4_destroy_owned_object(void *p);
void ts4_pub_build_kind_name_crc_888F03B0(Q5f2iNkSelf *self);

void ts4_pub_build_kind_name_crc_888F03B0(Q5f2iNkSelf *self)
{
    Q5f2iNkSbuf name, root;
    Q5f2iNkText kind;
    ts4_sbuf_ctor_init_88181138(&name);
    if (lbl_88D45A48->f84) ts4_sbuf_ctor_881810D0(&root, lbl_880DA120);
    else ts4_sbuf_ctor_881810D0(&root, lbl_880DA138);
    ts4_byte_string_assign_8817D8B8(&name, &root);
    ts4_assign_formatted_text(&kind, lbl_880DA14C);
    switch (self->info->kind) {
    case 0x1D067E6E: fn_8816CAA0(&kind, lbl_880DA14C); break;
    case 0x532D75EC: fn_8816CAA0(&kind, lbl_880DA150); break;
    case 0x84C3A0ED: fn_8816CAA0(&kind, lbl_880DA158); break;
    case 0xA7D3D87F: fn_8816CAA0(&kind, lbl_880DA160); break;
    case 0x402D8125: fn_8816CAA0(&kind, lbl_880DA168); break;
    case 0x242BE9EF: fn_8816CAA0(&kind, lbl_880DA174); break;
    case 0x88C0F552: fn_8816CAA0(&kind, lbl_880DA180); break;
    }
    ts4_fixed_string_append_88186C00(&name, lbl_880DA188, lbl_880DA188 + 4);
    ts4_fixed_string_append_88186C00(&name, lbl_880DA190, lbl_880DA190 + 7);
    {
        const char *e = kind.first + (int)strlen(kind.first);
        if (kind.first != e)
            ts4_fixed_string_append_88186C00(&name, kind.first, e);
    }
    self->info->name_crc = ts4_crc32_cstr_seed_88608590(0, name.first);
    ts4_destroy_owned_object(kind.first);
}
