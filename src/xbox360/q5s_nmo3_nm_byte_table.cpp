/* Swing_DLL.xex 0x88606DC0, 0x88606DD0: byte-table getters on one object, returning the byte at index i of the
 * table at +0x6c and of the table at +0x60.
 * Both are C++ members: the `this`-relative form emits `add r11,r4,r3` (index first), which the plain C
 * function (obj, index) cannot produce (it gives `add r11,r3,r4`). Route: LTCG (/Oc). */
typedef unsigned char u8;

struct Q5sNmo3ByteTab {
    u8 pad[0x60];
    u8 f60[0xc]; /* +0x60 */
    u8 f6c[4];   /* +0x6c */
    u8 Get6c(int i);
    u8 Get60(int i);
};

/* Swing_DLL.xex 0x88606DC0 */
u8 Q5sNmo3ByteTab::Get6c(int i)
{
    return f6c[i];
}

/* Swing_DLL.xex 0x88606DD0 */
u8 Q5sNmo3ByteTab::Get60(int i)
{
    return f60[i];
}
