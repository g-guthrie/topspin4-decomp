/* q5s nmo30: 0x887C7DD8. Constructor: runs the base constructor fn_88617D88, installs the vtable at
 * lbl_880EA5E4 and registers the object as the global service's (lbl_88D45B1C) instance at +0x280. */
typedef struct Q5sNmo30Svc280 {
    char pad0[0x280];
    void *inst;                  /* +0x280 */
} Q5sNmo30Svc280;
typedef struct Q5sNmo30Svc280Obj {
    const void *vt;
} Q5sNmo30Svc280Obj;
extern Q5sNmo30Svc280 *lbl_88D45B1C;
extern const char lbl_880EA5E4[];
extern void *fn_88617D88(void *self);

Q5sNmo30Svc280Obj *ts4_svc280_obj_ctor_887C7DD8(Q5sNmo30Svc280Obj *self)
{
    fn_88617D88(self);
    self->vt = lbl_880EA5E4;
    lbl_88D45B1C->inst = self;
    return self;
}
