/* Renderer (court marks): tests whether a court-plane point lies on one of the court lines, within a
 * tolerance. The court is symmetric, so the test works on |x| and |z|. Lines along z (x constant): the
 * singles and doubles side lines; lines along x (z constant): the net line, the service line and the
 * base line. Constants are script-pool floats. LTCG route, /Oc. */
#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif

typedef unsigned char u8;

extern float g_ts4_script_constants[];

#define TS4_COURT_BASE_Z        g_ts4_script_constants[0x2BC / 4]
#define TS4_COURT_DOUBLES_X     g_ts4_script_constants[0x2C0 / 4]
#define TS4_COURT_SERVICE_Z     g_ts4_script_constants[0x2C4 / 4]
#define TS4_COURT_SINGLES_X     g_ts4_script_constants[0x140 / 4]

typedef struct Ts4RendCourtPoint {
    float x;    /* +0x00 V 886F38F0 */
    float y;    /* +0x04 */
    float z;    /* +0x08 V 886F38F0 */
} Ts4RendCourtPoint;

extern double fabs(double);
#ifdef _MSC_VER
#pragma intrinsic(fabs)
#endif

TS4_REND_FI u8 ts4_rend_near(float a, float b, float tol)
{
    return (float)fabs(a - b) <= tol;
}

/* 0x886F38F0 */
u8 ts4_rend_point_on_court_line_886F38F0(Ts4RendCourtPoint *p, float tol)
{
    float ax, az;
    u8 on = 0;
    ax = p->x;
    ax = (float)fabs(ax);
    az = p->z;
    az = (float)fabs(az);
    if (ax <= TS4_COURT_DOUBLES_X) {
        if (ax <= TS4_COURT_SINGLES_X)
            on = ts4_rend_near(0.0f, az, tol);
        on = on | ts4_rend_near(TS4_COURT_SERVICE_Z, az, tol);
        on = on | ts4_rend_near(TS4_COURT_BASE_Z, az, tol);
    }
    if (az <= TS4_COURT_BASE_Z) {
        if (az <= TS4_COURT_SERVICE_Z)
            on = on | ts4_rend_near(TS4_COURT_SINGLES_X, ax, tol);
        on = on | ts4_rend_near(TS4_COURT_DOUBLES_X, ax, tol);
    }
    return on;
}
