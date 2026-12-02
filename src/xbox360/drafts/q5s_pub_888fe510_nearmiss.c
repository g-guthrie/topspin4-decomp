/* nmo8 2026-12-02: still 7 off (fmadds operand order). Pointer copies, locals and struct return of K/x/base all stay 7. */
/* nearmiss: 7 off; the two linear branches give fmadds (K[0x2ac], x) where the target has (x, K[0x2ac]) (param first; rules A-D of fp-operand-order.md tried: K/x locals, helpers, double casts, K*x, LTCG); the 0xEAC0D73B branch is off only in f-register numbering around the fcfid of n. Plain /Oc. */
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Q5sPubAward { u8 pad00[0x28]; u32 kind; } Q5sPubAward;

extern float g_ts4_script_constants[];
double fn_88563A38(double x, double y); /* pow */
int ts4_school_play_add_points_888FBD40(Q5sPubAward *o, int n, u8 credit);

#define Q5S_AWARD_K(off) g_ts4_script_constants[(off) / 4]

static float q5s_pub_award_lin(float x) { return x * Q5S_AWARD_K(0x2ac) + Q5S_AWARD_K(0); }
static float q5s_pub_award_pow(float x) { return (float)fn_88563A38(x, *(double *)&Q5S_AWARD_K(0x170)) * Q5S_AWARD_K(0x1bc) + Q5S_AWARD_K(0); }

void ts4_pub_school_award_888FE510(Q5sPubAward *self, int n, float x, u8 credit)
{
    u32 kind = self->kind;
    if (kind == 0x0A72BD85) {
        ts4_school_play_add_points_888FBD40(self, (int)(q5s_pub_award_lin(x) * (float)n), credit);
    } else if (kind == 0xB711BA8A) {
        ts4_school_play_add_points_888FBD40(self, (int)q5s_pub_award_lin(x) * n, credit);
    } else if (kind == 0xEAC0D73B) {
        ts4_school_play_add_points_888FBD40(self, (int)(q5s_pub_award_pow(x) * (float)n), credit);
    } else if (kind == 0xD24CB807) {
        ts4_school_play_add_points_888FBD40(self, (int)q5s_pub_award_pow(x) * n, credit);
    }
}
