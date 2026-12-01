/* nearmiss: 5 off (plain /Oc and LTCG); concrete blocker: the target builds 0xE9B0BEB0 as lis r8 / ori r7,r8 (two
 * registers) and loads the vtable for the second vcall into r6/r11; every form tried (Id struct, inline helper,
 * int constant, vt local, alias local, C++ virtual member and free forms) and perm_auto (-j 1, 187 candidates)
 * give lis/ori in one register. Likely the caller-side inline of a message ctor/helper that is not yet matched
 * (the message type 0x30 setter); retry once that helper exists as a callee in LTCG context. */
typedef struct Msg { unsigned int type; unsigned int hash; unsigned int value; } Msg;
struct Obj;
typedef struct ObjVt { void *s[18]; void (*send)(struct Obj *, Msg *, int); unsigned int (*get)(struct Obj *); } ObjVt;
typedef struct Obj { ObjVt *vt; } Obj;
void hh(Obj *o, Msg *m)
{
    m->type = 0x30;
    m->value = o->vt->get(o);
    m->hash = 0xE9B0BEB0;
    o->vt->send(o, m, 0);
}
