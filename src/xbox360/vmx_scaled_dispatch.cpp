/* Scale a four-lane input and pass the temporary by reference to the
 * virtual method. The point variant also forwards the original point. */
#include "vx1_vector.h"
typedef __vector4 V;
struct Body {
    // Only slots 19 and 20 have known signatures here.
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15() = 0;
    virtual void slot16() = 0;
    virtual void slot17() = 0;
    virtual void slot18() = 0;
    virtual void at_point(const V&, const V*) = 0;
    virtual void angular(const V&) = 0;
};

#define AT_POINT(name)                                                        \
    extern "C" void name(Body *body, float dt, const V *force, const V *point) \
    {                                                                         \
        body->at_point(__vmulfp(*force, __vspltw(__lvlx(&dt, 0), 0)), point);  \
    }

#define ANGULAR(name)                                                   \
    extern "C" void name(Body *body, float dt, const V *torque)          \
    {                                                                   \
        body->angular(__vmulfp(*torque, __vspltw(__lvlx(&dt, 0), 0)));  \
    }

AT_POINT(ts4_scaled_at_point_88479368)
AT_POINT(ts4_scaled_at_point_8847ACA0)
AT_POINT(ts4_scaled_at_point_88485C98)
ANGULAR(ts4_scaled_angular_884793C0)
ANGULAR(ts4_scaled_angular_8847ACF8)
ANGULAR(ts4_scaled_angular_88485CF0)
