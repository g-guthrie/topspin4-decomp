/* nearmiss: 7 off (LTCG, ctx me_keyed_entry_dispatch_88657C70.c + pp1_pool_primer.c); register numbering only: target r10 for the vtable fn / r8,r7 for the hash, keeps li 12 in r10 unshared. perm_auto -j1 143 candidates no gain. Blocker: get_id is an unmatched virtual (vtable slot 0x4c of an untyped class); the real class type/member form is missing. */
typedef struct Event { int type; unsigned int name; int value; } Event;
struct Obj;
typedef struct ObjVt { char p[0x4c]; int (*get_id)(struct Obj *o); } ObjVt;
typedef struct Obj { ObjVt *vt; char p[0x1c]; unsigned char enabled; } Obj;
int ts4_keyed_entry_dispatch_88657C70(Obj *o, Event *ev, void *skip);
void fn_88658120(Obj *o, unsigned char on)
{
    Event ev;
    if (on == o->enabled)
        return;
    ev.type = 12;
    if (on) {
        ev.value = o->vt->get_id(o);
        ev.name = 0xE8E9FB2A;
    } else {
        ev.value = o->vt->get_id(o);
        ev.name = 0xB528F04C;
    }
    ts4_keyed_entry_dispatch_88657C70(o, &ev, 0);
    o->enabled = on;
}
