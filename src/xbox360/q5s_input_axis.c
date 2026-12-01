/* Input/IO: analog axis read-out of a pad state (Swing_DLL.xex, 0x8890D5F0). */
typedef unsigned char u8;

typedef struct Q5sAxis { short value; short pad2; } Q5sAxis;
typedef struct Q5sPadAxes {
    char pad[0x84];
    Q5sAxis axes[6];           /* +0x84 */
} Q5sPadAxes;

extern float g_ts4_event_value;   /* 0.0f */

/* Axes 0-5 are returned as they are. Axis 6 and 7 are the X/Y of the active stick: the
 * first stick (axes 0/1) when either of its components is non-zero, else the second (2/3).
 * Any other axis reads 0. */
float ts4_pad_axis_value_8890D5F0(Q5sPadAxes *p, int axis)
{
    float r = g_ts4_event_value;
    int first;   /* tested as a byte at each use */
    if (axis <= 5)
        return (float)p->axes[axis].value;
    first = p->axes[0].value != 0 || p->axes[1].value != 0;
    if (axis == 6)
        return (float)p->axes[(u8)first ? 0 : 2].value;
    if (axis == 7)
        return (float)p->axes[(u8)first ? 1 : 3].value;
    return r;
}
