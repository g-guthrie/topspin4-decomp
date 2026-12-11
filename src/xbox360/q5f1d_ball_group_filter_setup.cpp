/* Physics wrapper: build the collision group filter for a world and install it (Swing_DLL.xex 0x8887B148,
 * 0x1e0 bytes). Allocates a 0x100-byte reference-counted filter from the thread's allocator (TLS slot
 * lbl_88CACF08, kind 0x27), constructs it (0x88439218), applies the 0xfffffffe / 0xfffffffe masks
 * (0x884391C8) and then registers group pairs (0x88439158). The world tag selects the set: 0x2b05e119
 * skips the first seven pairs and 0x01505c7e skips pair (2, 2). The filter is handed to the world at +0x10
 * (0x88472360, with a one-byte bool class passed by value) and the local reference is dropped.
 * C++: the by-value bool class with a converting constructor gives the stack temporary (stb / lbz) and the
 * 0x80 frame; a plain C struct folds to `li r5,1`. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct Q5f1dFilter Q5f1dFilter;
typedef struct Q5f1dFilterVt { void (*destroy)(Q5f1dFilter *self, int free_it); } Q5f1dFilterVt;
struct Q5f1dFilter { Q5f1dFilterVt *vt; u16 mem_size; u16 refs; };
struct Q5f1dBool { u8 v; Q5f1dBool(bool b) { v = b; } };
typedef struct Q5f1dPhysOwner { char pad0[0x10]; void *world; } Q5f1dPhysOwner;
extern "C" {
extern u32 lbl_88CACF08;
extern void *KeTlsGetValue(u32 index);
extern Q5f1dFilter *fn_8841A510(void *allocator, int size, int kind);
extern Q5f1dFilter *fn_88439218(Q5f1dFilter *self);
extern void ts4_loop_get_u32_off0_884391C8(Q5f1dFilter *self, u32 a, u32 b);
extern void ts4_get_88439158(Q5f1dFilter *self, int a, int b);
extern void fn_88472360(void *world, Q5f1dFilter *filter, Q5f1dBool check, int mode, int flag);


void ts4_ball_setup_group_filter_8887B148(Q5f1dPhysOwner *self, u32 tag)
{
    Q5f1dFilter *f;

    void *allocator = KeTlsGetValue(lbl_88CACF08);
    Q5f1dFilter *mem = fn_8841A510(allocator, 0x100, 0x27);
    mem->mem_size = 0x100;
    f = fn_88439218(mem);
    ts4_loop_get_u32_off0_884391C8(f, 0xfffffffe, 0xfffffffe);
    if (tag != 0x2b05e119) {
        ts4_get_88439158(f, 1, 2);
        ts4_get_88439158(f, 7, 2);
        ts4_get_88439158(f, 5, 2);
        ts4_get_88439158(f, 1, 3);
        ts4_get_88439158(f, 7, 3);
        ts4_get_88439158(f, 1, 4);
        ts4_get_88439158(f, 7, 4);
    }
    ts4_get_88439158(f, 7, 7);
    ts4_get_88439158(f, 7, 1);
    if (tag != 0x01505c7e) {
        ts4_get_88439158(f, 2, 2);
    }
    ts4_get_88439158(f, 2, 6);
    ts4_get_88439158(f, 6, 2);
    ts4_get_88439158(f, 6, 4);
    ts4_get_88439158(f, 11, 12);
    ts4_get_88439158(f, 13, 14);
    ts4_get_88439158(f, 15, 16);
    ts4_get_88439158(f, 17, 18);
    fn_88472360(self->world, f, true, 0, 1);
    if (f->mem_size != 0) {
        short n = (short)(f->refs - 1);
        f->refs = n;
        if (n == 0) {
            f->vt->destroy(f, 1);
        }
    }
}
}
