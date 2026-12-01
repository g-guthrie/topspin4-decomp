/* nearmiss: 3 off (register only); the table pointer `d->rt` is in r8, the target keeps it in r10 and reuses
 * r10 for `last` (lwz r10,0x10(r31); lwz r11,4(r10); lwz r10,8(r10)). LTCG /Oc, auto-context. No concrete
 * later-improving reason (register reuse, regalloc.md R3). Tried: inline begin/end/find helpers, end read in
 * the loop condition, one `void *` variable reused for table and end, re-reading d->rt, C++ reference to the
 * table, member find (the link deletes the loop when the result is returned from an inline). */
/* 0x88701998: looks up the render-texture table entry whose CRC32 is that of the string xdata 0x81728B86 of
 * the handle; the result is not used (the search loop is all that is left in the retail build). */
typedef unsigned int u32;
typedef struct Ts4Handle16 { u32 a, b, c, d; } Ts4Handle16;
typedef struct RtPair { u32 crc; u32 index; } RtPair;
typedef struct RtTable { u32 f0; RtPair *first; RtPair *last; } RtTable;
typedef struct Display { char p0[0x10]; RtTable *rt; } Display;
extern Display *lbl_88D45AD4;
extern const char *ts4_ref_invoke_886F8058(void *a, void *b);
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
void ts4_rend_display_find_rt_by_xdata_name_88701998(Ts4Handle16 handle)
{
    u32 key = 0x81728B86;
    Display *d = lbl_88D45AD4;
    u32 crc = ts4_crc32_cstr_seed_88608590(0, ts4_ref_invoke_886F8058(&handle, &key));
    RtTable *t = d->rt;
    RtPair *p = t->first;
    RtPair *e = t->last;
    while (p != e) {
        if (p->crc == crc)
            return;
        ++p;
    }
}
