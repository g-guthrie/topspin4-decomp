/* Swing_DLL.xex 0x888C2560 (world): release the 19 hashed keys this object registered with the
 * 0x78DA910B service (service vtable slot 13, key passed by const reference), then clear the
 * loaded flag at state(+0x1c)->+0x430. Nothing happens when the service is missing.
 * Route: plain /Oc, C++. Codegen note: each key is a C++ temporary of a one-word class with a
 * converting constructor bound to a const reference, which gives every call its own stack slot
 * (0x50..0x98) and stores the key before the vtable load; a C local or helper reuses one slot
 * and loads the vtable first (95 off). */
typedef unsigned int u32;
struct Q5f2mWrKey { u32 hash; Q5f2mWrKey(u32 v) : hash(v) {} };
struct Q5f2mWrSvc {
    virtual void s00(); virtual void s04(); virtual void s08(); virtual void s0c(); virtual void s10();
    virtual void s14(); virtual void s18(); virtual void s1c(); virtual void s20(); virtual void s24();
    virtual void s28(); virtual void s2c(); virtual void s30();
    virtual void release(const Q5f2mWrKey &key);
};
struct Q5f2mWrState { char pad[0x430]; u32 loaded; };
struct Q5f2mWrOwner { char pad[0x1c]; Q5f2mWrState *state; };
extern "C" Q5f2mWrSvc *ts4_find_service(u32 hash);
extern "C" void fn_888C2560(Q5f2mWrOwner *self)
{
    Q5f2mWrSvc *svc = ts4_find_service(0x78DA910B);
    if (svc) {
        svc->release(Q5f2mWrKey(0xD400E765));
        svc->release(Q5f2mWrKey(0x741A3EDC));
        svc->release(Q5f2mWrKey(0x031D0E4A));
        svc->release(Q5f2mWrKey(0x9A145FF0));
        svc->release(Q5f2mWrKey(0xED136F66));
        svc->release(Q5f2mWrKey(0x4ECD7183));
        svc->release(Q5f2mWrKey(0x39CA4115));
        svc->release(Q5f2mWrKey(0xA0C310AF));
        svc->release(Q5f2mWrKey(0xD7C42039));
        svc->release(Q5f2mWrKey(0x1A86111F));
        svc->release(Q5f2mWrKey(0x6D812189));
        svc->release(Q5f2mWrKey(0xF4887033));
        svc->release(Q5f2mWrKey(0x838F40A5));
        svc->release(Q5f2mWrKey(0x84A3ED71));
        svc->release(Q5f2mWrKey(0xBB2A1286));
        svc->release(Q5f2mWrKey(0x80CB558B));
        svc->release(Q5f2mWrKey(0xA7A188D1));
        svc->release(Q5f2mWrKey(0x3AC4734C));
        svc->release(Q5f2mWrKey(0x4DC343DA));
        self->state->loaded = 0;
    }
}
