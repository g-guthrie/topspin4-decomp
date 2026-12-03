/* 0x881D4050: constructor of the object with vtable 0x880E8030 (25 slots; its deleting destructor is
 * ts4_dtor_then_conditional_free_881D40B8): zero +4/+8/+0xC(byte)/+0x10, store the vtable, then an empty string
 * at +0x14 from the default string manager (nil string + 0x10). Kept as fn_881D4050: C callers (d1_leaf_881D0000_d.c,
 * fk2_005.c, d2e_generated_calls_886FC0A8.c) use that name. Lever N: the +0x10 store goes through a pointer
 * local, else the vtable store is scheduled second. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo22SmMgr Q5sNmo22SmMgr;
typedef struct Q5sNmo22SmMgrVt { void *m0[4]; char *(*nil)(Q5sNmo22SmMgr *); } Q5sNmo22SmMgrVt;
struct Q5sNmo22SmMgr { Q5sNmo22SmMgrVt *vt; };
extern Q5sNmo22SmMgr *fn_881519D0(void);
extern char lbl_880E8030[];
typedef struct Q5sNmo22SmObj { void *vt; u32 f4; u32 f8; u8 fc; u32 f10; char *name; } Q5sNmo22SmObj;
Q5sNmo22SmObj *fn_881D4050(Q5sNmo22SmObj *self)
{
    self->f4 = 0;
    self->f8 = 0;
    self->fc = 0;
    { u32 *p = &self->f10; *p = 0; }
    self->vt = lbl_880E8030;
    {
        Q5sNmo22SmMgr *m = fn_881519D0();
        self->name = m->vt->nil(m) + 0x10;
    }
    return self;
}
