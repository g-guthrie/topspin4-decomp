/* Swing_DLL.xex 0x887E8F28: store the resource at +0xa4; if it has both handles (+0x10/+0x14) run fn_887E8678;
 * return 1 when no resource or it is ready. fn_ name kept: fk_022.c / fk_022_1.c call it by that name. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct NmoSv_Res { char pad[0x10]; void *a; void *b; } NmoSv_Res;
typedef struct NmoSv_Obj { char pad[0xa4]; NmoSv_Res *res; } NmoSv_Obj;
extern void fn_887E8678(NmoSv_Obj *self, NmoSv_Res *r);
static __inline u8 nmosv_ready(NmoSv_Res *r)
{
    return r->a && r->b;
}
u8 fn_887E8F28(NmoSv_Obj *self, NmoSv_Res *r)
{
    self->res = r;
    if (r && r->a && r->b)
        fn_887E8678(self, r);
    return r == 0 || nmosv_ready(r);
}
