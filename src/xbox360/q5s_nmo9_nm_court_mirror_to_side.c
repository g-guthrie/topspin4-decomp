/* Swing_DLL.xex 0x887CEB00 (0x60): return a copy of a court position, mirrored (x and z negated) to the other
 * half. The mirror is applied when the point is on the far half (x >= 0.0f) and lbl_88C6C21C differs from
 * lbl_88C6C220. 887CDA68 maps the same test (x < 0 -> lbl_88C6C220, else lbl_88C6C21C) to a side value.
 * Match (nmo9 2026-12-02, LTCG /Oc): the result is returned by value, so r3 is the hidden return slot. With an
 * out pointer the copy and the reloads match, but the FPRs of the negation swap (f12/f13, 4 off). */
typedef unsigned int u32;
typedef struct Q5sNmo9FlVec3 { float x, y, z; } Q5sNmo9FlVec3;
extern u32 lbl_88C6C21C;
extern u32 lbl_88C6C220;
extern const float g_ts4_event_value; /* 0.0f */

Q5sNmo9FlVec3 ts4_court_mirror_to_side_887CEB00(const Q5sNmo9FlVec3 *in)
{
    Q5sNmo9FlVec3 r = *in;
    if (in->x >= g_ts4_event_value && lbl_88C6C21C != lbl_88C6C220) {
        r.x = -r.x;
        r.z = -r.z;
    }
    return r;
}
