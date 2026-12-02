/* Swing_DLL.xex 0x885E3968 / 0x885E39F8: the 4-wide byte cell grid at +0x80 of a gameplay object (sibling class of
 * Ts4CellGridA in q5s_nm_885e39b0.cpp, same layout). SetCell stores the low byte of v into cell[i][j] and rejects
 * the values 4 and 5 through the assert reporter fn_885DC838 (line 1686); GetCell returns cell[i][j].
 * Matched on /O1 as C++ members: the add takes (row, j) and the byte access (row+j, this) only with the grid reached
 * off `this` (docs/agents/regalloc.md C1 member rule); /Oc allocates the row+j sum to a fresh register. */
extern "C" void fn_885DC838(void *obj, const void *fmt, const void *expr, const void *msg, unsigned int line);
extern "C" const char lbl_880B4540[], lbl_880D1B30[], lbl_880B9F30[];

struct Ts4Nmo2CellGrid {
    char pad00[0x80];
    unsigned char cell[1][4];   /* +0x80, rows of 4 bytes */

    void SetCell(int i, int j, int v);
    unsigned char GetCell(int i, int j);
};

void Ts4Nmo2CellGrid::SetCell(int i, int j, int v)
{
    if (v >= 4 && v <= 5) {
        fn_885DC838(0, lbl_880B4540, lbl_880D1B30, lbl_880B9F30, 1686);
        return;
    }
    cell[i][j] = (unsigned char)v;
}

unsigned char Ts4Nmo2CellGrid::GetCell(int i, int j)
{
    return cell[i][j];
}
