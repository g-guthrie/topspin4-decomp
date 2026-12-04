/* Swing_DLL.xex 0x8874B9B8-0x8874BA64, executable version 0.0.0.3. */
typedef unsigned int u32;
typedef struct Obj Obj;
typedef struct ObjVtbl { void *s[23]; void *(*find)(Obj *, int); } ObjVtbl;
struct Obj { ObjVtbl *vt; u32 pad[16]; int id2; int id0; int id1; };
typedef struct Entry { char pad[0x20]; char body[0x90]; } Entry;
typedef struct Pool { char pad[0x20]; Entry *entries; } Pool;
typedef struct Mgr { char pad[0x24]; char *res; char pad2[0x78]; Pool *pool; } Mgr;
extern Mgr *lbl_88D45AD4;
extern void ts4_material_release_88719D50(void *r);
extern void ts4_ptrvec_add_fin_88222B50(void *r, int id);
extern void ts4_rec_owner_reset_8825FC78(void *e);
extern void ts4_pool_rel_b0_88223890(void *p, int id);
extern void *ts4_teardown_886F1900(Obj *o);

void *ts4_release_ids_8874B9B8(Obj *o)
{
    if (o->id0 != -1) {
        void *r = o->vt->find(o, o->id0);
        if (r) {
            ts4_material_release_88719D50(r);
            ts4_ptrvec_add_fin_88222B50(lbl_88D45AD4->res + 0x34, o->id0);
        }
        o->id0 = -1;
    }
    if (o->id1 != -1) {
        void *e = lbl_88D45AD4->pool->entries[o->id1].body;
        if (e) {
            ts4_rec_owner_reset_8825FC78(e);
            ts4_pool_rel_b0_88223890(lbl_88D45AD4->pool, o->id1);
        }
        o->id1 = -1;
    }
    o->id2 = -1;
    return ts4_teardown_886F1900(o);
}
