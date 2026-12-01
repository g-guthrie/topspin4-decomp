/* nearmiss: 2 off (+0xd0 else-branch add rel,off and +0xe8 idx-store add off,rel are swapped); blocker: (index,base) add operand order after CSE of the self-relative accessor, OP1 open class; pad sweep 0-8 and perm_auto 600 targeted+600 untargeted no gain. Map: ?sync@Obj@@QAAXXZ=0x888C5760 */
#include "include/ts4/ts4.h"
typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
struct SRec { char p0[0x48]; u8 b48, b49; char p4a[2]; int f4c, f50, f54; char p58[0xc8]; u8 active; char p121[0x1f]; };
struct DRec { u8 idx; char p1; u16 f2; int f4, f8; u8 on; char pd[3]; };
struct SBlk { int rel; SRec *at(u32 i) { return &((SRec *)((char *)this + rel))[i]; } };
struct DBlk { int rel; DRec *at(u32 i) { return &((DRec *)((char *)this + rel))[i]; } };
struct Obj { char p0[0x78]; SBlk *src; DBlk *dst; void sync(); };
void Obj::sync()
{
    if (src) {
        for (u8 i = 0; i < 4; i++) {
            SRec *s = src->at(i);
            if (s->active && s->b48 && s->b49) {
                dst->at(i)->on = 1;
                dst->at(i)->f8 = s->f54;
                dst->at(i)->f4 = s->f50;
                { u16 t221 = (u16)s->f4c; dst->at(i)->f2 = t221; }
            } else {
                dst->at(i)->on = 0;
            }
            dst->at(i)->idx = i;
        }
    }
}
