/* nearmiss: 12 off (0x8887E030, plain; 3 per service block). Open: target adjusts this first (addi r3,r3,0x1c; li r4,0;
 * lwz r11,0(r3)); every form tried folds the vptr load (lwz r11,0x1c(r3); addi) or gives lwzu / a second null test.
 * Tried: member sub-object, second base (with and without __assume), reference helper, pointer reassign, /O1 /Ox, LTCG. */
/*
 * ball: reset the state objects of four services (Swing_DLL.xex 0x8887E030). Plain route.
 */
typedef unsigned int u32;

#ifndef _MSC_VER
#define __assume(x) ((void)0)
#endif

/* Interface every service implements (second base, +0x1C); slot 19 (+0x4C) returns a state object by index. */
struct Q5sBallSvcIface {
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18();
    virtual void *get_state(int index);           /* +0x4C 8887E030 */
};
struct Q5sBallSvcBase {
    virtual void b00();
    char pad04[0x18];
};
/* A service: the interface is its second base, at +0x1C (8887E030). */
struct Q5sBallSvc : Q5sBallSvcBase, Q5sBallSvcIface {
};

extern "C" Q5sBallSvc *ts4_find_service(u32 hash);
extern "C" void fn_88800D40(void *state);

static inline void q5s_ball_svc_reset(u32 hash)
{
    Q5sBallSvc *svc = ts4_find_service(hash);
    if (svc) {
        Q5sBallSvcIface *iface = svc;
        __assume(iface != 0);
        fn_88800D40(iface->get_state(0));
    }
}

/* 0x8887E030: for each of the four services that exists, run fn_88800D40 on its state object 0. */
extern "C" void ts4_services_reset_state_8887E030(void)
{
    q5s_ball_svc_reset(0x855A50B8u);
    q5s_ball_svc_reset(0x1C530102u);
    q5s_ball_svc_reset(0x6B543194u);
    q5s_ball_svc_reset(0xF530A437u);
}
