/* Swing_DLL.xex 0x88909298: publisher slot arm-or-release. When the slot is armed (+0x22 set and +0x20 == 1)
 * start its wait state (0x889085E8); otherwise look up the ref slot of handle +0x5C and, when it holds an
 * object, take and drop one reference, else clear state +0x18.
 * Codegen note: the armed test is a bool inline (li 1 / li 0 + clrlwi). */
typedef unsigned int u32;
typedef unsigned char u8;
extern "C" {
extern long _InterlockedIncrement(volatile long *value);
}
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedIncrement)
#endif
struct Rc { u32 f0; volatile long rc; };
struct Slot { u32 f0, f4; Rc *obj; };
struct Entry { char p0[0x18]; u32 state; char p1c[4]; u8 b20; u8 b21; u8 b22; char p23[0x39]; u32 h5c; };
extern "C" {
void ts4_pub_slot_begin_wait_889085E8(void *self, Entry *e);
Slot *ts4_refslot_get_or_create_881CECD0(u32 h);
void ts4_if_atomic_interlocked_dec_881876D0(Rc *h);
void ts4_pub_slot_arm_or_release_88909298(void *self, Entry *e);
}
static inline bool armed(Entry *e) { return e->b22 && e->b20 == 1; }
extern "C" void ts4_pub_slot_arm_or_release_88909298(void *self, Entry *e)
{
    if (armed(e)) {
        ts4_pub_slot_begin_wait_889085E8(self, e);
    } else {
        Rc *o = ts4_refslot_get_or_create_881CECD0(e->h5c)->obj;
        if (o) {
            _InterlockedIncrement(&o->rc);
            ts4_if_atomic_interlocked_dec_881876D0(o);
        } else {
            e->state = 0;
        }
    }
}
