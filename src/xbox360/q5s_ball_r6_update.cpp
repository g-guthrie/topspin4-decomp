/*
 * q5s ball r6: ball-side update pass (plain route, byte match).
 *
 * 0x8887B5A8: under the embedded lock at +0x5C (vtable slots 1/2), run the optional
 * component at +0x20, then (unless +0x7C) give every non-null node of the pointer
 * vector [+0x40, +0x44) the value 0.0f (when +0x7D) or K[0x430] at node+0xC and call
 * its slot 2; then, when +0x50, pass 0.0f to slot 3 of the sink at +0x54; then run the
 * optional component at +0x1C.
 *
 * Codegen notes: the vector walk is an if + do/while with the constant read into a local
 * inside the if (the target hoists it after the begin != end test); the optional components
 * are copied into locals before the null test (direct member tests give a clrrwi).
 */
typedef unsigned char u8;

extern "C" const float g_ts4_script_constants[];

struct BallLock { virtual void v0(); virtual void lock(); virtual void unlock(); };
struct BallNode { virtual void v0(); virtual void v1(); virtual void apply(); char pad4[8]; float value; };
struct BallPart { virtual void v0(); virtual void run(); };
struct BallSink { virtual void v0(); virtual void v1(); virtual void v2(); virtual void set(float); };

struct BallUpdater {
    u8 pad0[0x1c];
    BallPart *part_1c;        /* +0x1C */
    BallPart *part_20;        /* +0x20 */
    u8 pad24[0x1c];
    BallNode **nodes_begin;   /* +0x40 */
    BallNode **nodes_end;     /* +0x44 */
    u8 pad48[8];
    u8 sink_on;               /* +0x50 */
    u8 pad51[3];
    BallSink *sink;           /* +0x54 */
    u8 pad58[4];
    BallLock lk;              /* +0x5C */
    u8 pad60[0x1c];
    u8 skip_nodes;            /* +0x7C */
    u8 nodes_zero;            /* +0x7D */
    void update();
};

/* 0x8887B5A8 */
void BallUpdater::update()
{
    lk.lock();
    BallPart *a = part_20;
    if (a) a->run();
    float zero = 0.0f;
    if (!skip_nodes) {
        BallNode **it = nodes_begin;
        if (it != nodes_end) {
            float k = g_ts4_script_constants[0x430 / 4];
            do {
                if (*it) {
                    if (nodes_zero) (*it)->value = zero;
                    else (*it)->value = k;
                    (*it)->apply();
                }
                ++it;
            } while (it != nodes_end);
        }
    }
    if (sink_on) sink->set(zero);
    BallPart *c = part_1c;
    if (c) c->run();
    lk.unlock();
}
