/* nearmiss: 29 off (size matches); blocker: clrrwi copy of self->track placed after the time load and shared by both branches in target, final block reloads self->track with lwz; tried accessor/local caching variants per CL1 rules. */
extern float __fself(float, float, float);
#ifdef _MSC_VER
#pragma intrinsic(__fself)
#endif
extern const float g_ts4_script_constants[];
static const float kZero = 0.0f;
typedef struct Key { char pad[0x28]; float time; } Key;
typedef struct Track { char pad_00[0x14]; float rate; float time; char pad_1c[0x40]; Key **begin; Key **end; } Track;
typedef struct Self { char pad_00[0x20]; Track *track; } Self;
static __inline float sel(float c, float x, float y) { return __fself(c - kZero, x, y); }
static __inline Track *trk(Self *s) { return s->track; }
void fn_886C6EE8(Self *self)
{
    Track *t = self->track;
    float v;
    if (t->begin == t->end)
        return;
    v = t->time;
    if (v < kZero) {
        t->time = kZero;
        t->rate = 1.0f;
        return;
    }
    if (trk(self)->end[-1]->time < trk(self)->time) {
        Track *t3 = self->track;
        float d = v - 30.0f;
        t3->time = sel(-d, kZero, d);
        t3->rate = 1.0f;
    }
}
