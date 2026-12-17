/* Link context only for 886C7C28. The window predicate preserves f7 across
 * the index lookup. The helper itself is not claimed as an exact match. */
extern float g_ts4_event_value;

struct Layer { unsigned char pad[0x20]; float weight, start, end; };
struct Vec { unsigned hdr; struct Layer **first, **last; };

#ifdef _MSC_VER
extern float __fself(float, float, float);
#pragma intrinsic(__fself)
#else
static float __fself(float a, float b, float c) { return a >= 0 ? b : c; }
#endif

static __inline unsigned char inside(struct Layer *l, float t)
{
    float a = t - l->start;
    float b = l->end - t;
    return __fself(a - g_ts4_event_value, b, a) >= g_ts4_event_value;
}

int fn_886C48C8(struct Vec *v, float t)
{
    int i;
    for (i = (int)(v->last - v->first) - 1; i >= 0; --i) {
        struct Layer *l = v->first[i];
        if (l->weight != g_ts4_event_value && inside(l, t))
            return i;
    }
    return -1;
}
