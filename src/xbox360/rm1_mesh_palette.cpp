/* Character mesh loader: bone palette of a mesh record (docs/character-mesh-pipeline.md). */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef struct Rm1Buf64 { char d[0x40]; } Rm1Buf64;
typedef struct Rm1Str64 {
    char *begin;
    char *end;
    Rm1Buf64 buf;
    char *limit;
} Rm1Str64;

typedef struct Rm1IntVec { u32 w0; s32 *last; u32 w8; s32 *cap; } Rm1IntVec;

/* draw mesh object being built by fn_88758A00 */
typedef struct Rm1MeshObj {
    u8 names[0x10];          /* vector of palette bone names (0x4C-byte strings) */
    Rm1IntVec bone_index;    /* palette slot -> BoneList index */
} Rm1MeshObj;

extern "C" char lbl_880C1320[];
extern "C" void fn_8822DE20(Rm1MeshObj *self, u32 n);
extern "C" void fn_8822C1C8(Rm1IntVec *v, u32 n);
extern "C" void *ts4_sbuf_shrink_88169260(void *self);
extern "C" void ts4_byte_string_assign_cstr_88166D08(Rm1Str64 *s, const char *src);
extern "C" void ts4_vector_push_back_construct_88220128(Rm1MeshObj *v, Rm1Str64 *s);
extern "C" void ts4_vector_grow_append_scalar4_8816DD48(Rm1IntVec *v, s32 *pos, s32 *val);

/* self-relative array descriptor {rel, count, capacity}: elements at &rel + rel, none when rel == -1 */
struct Rm1RelArr {
    s32 rel; u32 count; u32 cap;
    s32 *begin() { s32 *r = 0; if (rel != -1) r = (s32 *)((u8 *)this + rel); return r; }
    s32 *end() { s32 *r = 0; if (rel != -1) r = (s32 *)((u8 *)this + (count * 4 + rel)); return r; }
};
/* self-relative pointer word: target = &off + off */
struct Rm1RelPtr {
    s32 off;
    Rm1RelArr *get() { return (Rm1RelArr *)((u8 *)this + off); }
};

/* mesh record (XBin, file offset 0x14): +0x20 -> bone-name array */
struct Rm1MeshRecord { u8 pad[0x20]; Rm1RelPtr bones; };

/* Swing_DLL.xex 0x88714790: copy the palette bone names at record+0x20 into the mesh object
   (strings at +0x00, slot indices 0..n-1 at +0x10). Returns 0 when the mesh is not skinned.
   Called by fn_88758A00 when the vertex declaration has blend indices. */
extern "C" int rm1_mesh_read_bone_palette_88714790(Rm1MeshObj *self, Rm1MeshRecord *rec)
{
    if (rec->bones.off == -1)
        return 0;
    fn_8822DE20(self, rec->bones.get()->count);
    Rm1IntVec *bv = &self->bone_index;
    fn_8822C1C8(bv, rec->bones.get()->count);
    s32 i = 0;
    for (s32 *it = rec->bones.get()->begin(); it != rec->bones.get()->end(); i++, it++) {
        const char *name = *it != -1 ? (const char *)it + *it : lbl_880C1320;
        Rm1Str64 s;
        Rm1Buf64 tmp;
        s.buf = tmp;
        s.buf.d[0] = 0;
        s.begin = s.buf.d;
        s.end = s.buf.d;
        s.limit = s.buf.d + 8;
        ts4_sbuf_shrink_88169260(&s);
        ts4_byte_string_assign_cstr_88166D08(&s, name);
        ts4_vector_push_back_construct_88220128(self, &s);
        s32 v = i;
        if (bv->last != bv->cap) {
            if (bv->last)
                *bv->last = v;
            bv->last++;
        } else
            ts4_vector_grow_append_scalar4_8816DD48(bv, bv->last, &v);
    }
    return 1;
}
