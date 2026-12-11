/* nearmiss: 2 off (no perm run; not an ordering problem); 0x888F1B30 test-quad vertex buffer setup. LTCG /Oc, no context, no pool primer. Only the two BINKCONS constants differ: target loads 0.5f directly (lfs f12,lbl_8814B910) and 0.0f at -0x4d0 from that address (0x8814B440); ours bases the pool on 0.0f and reaches 0.5f at +4. With a context primer that allocates 0.5f before 0.0f the base is right and 1 instruction is off (displacement +8 vs -0x4d0): the scratch pool cannot put a later entry below its base. Extern forms (lbl_8814B910[0] / [-0x134], or g_ts4_event_value) swap the roles of the two lis bases (23 / 3 off). */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct Elem { u16 stream; u16 offset; u32 type; u8 method; u8 usage; u8 usage_index; } Elem;
typedef struct Vert { float x, y, z; u32 color; float u, v; } Vert;
typedef struct GpuRes { u32 common; u32 refs; char pad[0xc]; u32 fence; u32 addr; u32 size; } GpuRes;
typedef struct Quad { void *vt; GpuRes *vb; void *decl; } Quad;
extern float g_ts4_script_constants[];
extern void *memcpy(void *, const void *, unsigned int);
extern void *fn_88291068(void *elems);
extern GpuRes *ts4_create_gpu_buffer_882886B8(u32 size, u32 align, u32 flags);
extern void *fn_88287FA0(GpuRes *r, u32 a, u32 b, u32 base, u32 c, u32 base2, u32 size, u32 d, u32 e);
extern void fn_882882A0(GpuRes *r, u32 base, u32 a);

#ifdef _MSC_VER
#define FI static __forceinline
#else
#define FI static inline
#endif
FI int create_vb(u32 size, GpuRes **out)
{
    return (*out = ts4_create_gpu_buffer_882886B8(size, 8, 1)) != 0 ? 0 : (int)0x8007000E;
}
FI void *lock_vb(GpuRes *r)
{
    u32 base = r->addr & ~3u;
    return fn_88287FA0(r, 10, 0, base, 0, base, r->size & 0x03fffffc, 0, 0x03000000);
}
FI void unlock_vb(GpuRes *r)
{
    fn_882882A0(r, r->addr & ~3u, 0);
}

FI void *create_decl(void)
{
    Elem e[4];
    e[0].stream = 0; e[0].offset = 0; e[0].type = 0x2a23b9; e[0].method = 0; e[0].usage = 0; e[0].usage_index = 0;
    e[1].stream = 0; e[1].offset = 12; e[1].type = 0x182886; e[1].method = 0; e[1].usage = 10; e[1].usage_index = 0;
    e[2].stream = 0; e[2].offset = 16; e[2].type = 0x2c23a5; e[2].method = 0; e[2].usage = 5; e[2].usage_index = 0;
    e[3].stream = 0xff; e[3].offset = 0; e[3].type = 0xffffffff; e[3].method = 0; e[3].usage = 0; e[3].usage_index = 0;
    return fn_88291068(e);
}

void f(Quad *o)
{
    o->decl = create_decl();
    if (create_vb(0x60, &o->vb) >= 0) {
        Vert v[4];
        v[0].x = g_ts4_script_constants[179]; v[0].y = g_ts4_script_constants[179]; v[0].z = 0.0f; v[0].color = 0xffff0000; v[0].u = 0.0f; v[0].v = 0.0f;
        v[1].x = 0.5f; v[1].y = g_ts4_script_constants[179]; v[1].z = 0.0f; v[1].color = 0xff00ff00; v[1].u = g_ts4_script_constants[0]; v[1].v = 0.0f;
        v[2].x = 0.5f; v[2].y = 0.5f; v[2].z = 0.0f; v[2].color = 0xffffff00; v[2].u = g_ts4_script_constants[0]; v[2].v = g_ts4_script_constants[0];
        v[3].x = g_ts4_script_constants[179]; v[3].y = 0.5f; v[3].z = 0.0f; v[3].color = 0xffffff00; v[3].u = 0.0f; v[3].v = g_ts4_script_constants[0];
        memcpy(lock_vb(o->vb), v, 0x60);
        unlock_vb(o->vb);
    }
}
