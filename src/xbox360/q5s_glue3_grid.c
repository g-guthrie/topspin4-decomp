/* Swing_DLL.xex glue 0x887CEF00: locate a key in a 1-2 x 1-2 grid of self-relative rows; the grid
 * dimensions depend on two mode hashes. Writes row/col (or -1/-1) into the query. */
typedef unsigned int u32;
struct GlueGrid { int off; u32 count; };
struct GlueGridCfg { char pad[0x220]; struct GlueGrid grid; char pad228[4]; u32 mode_hash; };
struct GlueGridMode { char pad[0x2c]; u32 hash; };
struct GlueGridOwner {
    char pad[0x104];
    struct GlueGridCfg *cfg;   /* +0x104 */
    char pad108[4];
    struct GlueGridMode *mode; /* +0x10C */
};
struct GlueGridQuery { char pad[0x60]; int key; int row; int col; };

static int cell(struct GlueGrid *g, int i, int j)
{
    char *row = (char *)g + (i * 16 + g->off);
    return *(int *)(row + (j * 4 + *(int *)row));
}
int ts4_glue_grid_locate_887CEF00(struct GlueGridOwner *self, struct GlueGridQuery *q)
{
    struct GlueGridCfg *cfg = self->cfg;
    int ncols = 1;
    int nrows;
    int i, j;
    if (cfg->mode_hash == 0xDD4BF7D9)
        ncols = 2;
    nrows = 2;
    if (self->mode->hash == 0x9BFEB677)
        nrows = 1;
    for (i = 0; i < nrows; i++) {
        for (j = 0; j < ncols; j++) {
            if (cell(&cfg->grid, i, j) == q->key) {
                q->row = i;
                q->col = j;
                return 1;
            }
        }
    }
    q->row = -1;
    q->col = -1;
    return 0;
}
