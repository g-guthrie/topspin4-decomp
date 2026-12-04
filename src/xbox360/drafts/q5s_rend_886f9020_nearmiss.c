/* nearmiss: 10 off (LTCG /Oc, pool primer); the tail matches, the head allocates the constant-pool address
 * first (ours lis r11 pool / lis r10 zero / addi r9 / li r11,-1; target lis r10 zero / li r11,-1 / lis r9 pool /
 * ... addi r8) and interleaves stw 8 after the first stfs. No concrete later-improving reason; it is a register
 * allocation order question. Lever found: passing `&g_ts4_script_constants[14]` to the inline setter by pointer
 * gives the target's registers (r11=-1, r10, r9, r8) but then the -1.0f load sinks below the 0x3C store
 * (11 off); reading it into a local inside the setter folds back to this form. Also tried: literal -1.0f,
 * static const, -constants[0], extern order, int trio through an inline / chained / unsigned stores, zero in a
 * local. */
/* 0x886F9020 (no caller in the image): resets a 0x48-byte record: three ids to -1, eleven floats to 0 and a
 * trailing vec4 to (0, 0, -1, 0). */
extern float g_ts4_event_value;
extern float g_ts4_script_constants[];
typedef struct { float x, y, z, w; } V4;
typedef struct { int a, b, c; } I3;
typedef struct { I3 i; float f[11]; V4 v; } R;
static __inline void v4set(V4 *v, float x, float y, float z, float w) { v->x = x; v->y = y; v->z = z; v->w = w; }
static __inline void i3init(I3 *i) { i->a = -1; i->b = -1; i->c = -1; }
void ts4_rend_record_reset_886F9020(R *r)
{
    i3init(&r->i);
    r->f[0] = g_ts4_event_value;
    r->f[3] = g_ts4_event_value;
    r->f[1] = g_ts4_event_value;
    r->f[2] = g_ts4_event_value;
    r->f[4] = g_ts4_event_value;
    r->f[5] = g_ts4_event_value;
    r->f[6] = g_ts4_event_value;
    r->f[7] = g_ts4_event_value;
    r->f[8] = g_ts4_event_value;
    r->f[9] = g_ts4_event_value;
    r->f[10] = g_ts4_event_value;
    v4set(&r->v, g_ts4_event_value, g_ts4_event_value, g_ts4_script_constants[14], g_ts4_event_value);
}
