/*
 * Math: build a 4x4 affine matrix from a 3x3 rotation block and the global translation
 * lbl_88D45BA0 (rows 0..2 = m rows with w 0.0f, row 3 = (t, 1.0f)).
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo23_nm_mtx_from_m3.c
 *          ts4_mtx_from_m3_881A43C8=0x881A43C8 --flags /Oc   -> MATCH size 0x8c (ltcg)
 * Shape: the translation is read through a named const pointer (a direct struct copy hoists its
 * loads above the row-2 copy); chained `w = w = w = zero` gives the reverse-order zero stores;
 * the literal 1.0f (not g_ts4_script_constants[0]) loads the one early.
 */
typedef struct Q5sNmo23MxV3 { float x, y, z; } Q5sNmo23MxV3;
typedef struct Q5sNmo23MxRow { Q5sNmo23MxV3 v; float w; } Q5sNmo23MxRow;
typedef struct Q5sNmo23MxM4 { Q5sNmo23MxRow r[4]; } Q5sNmo23MxM4;
typedef struct Q5sNmo23MxM3 { Q5sNmo23MxV3 r[3]; } Q5sNmo23MxM3;
extern const float g_ts4_event_value;
extern Q5sNmo23MxV3 lbl_88D45BA0;

void ts4_mtx_from_m3_881A43C8(Q5sNmo23MxM4 *out, const Q5sNmo23MxM3 *m)
{
    const Q5sNmo23MxV3 *t = &lbl_88D45BA0;
    out->r[0].v = m->r[0];
    out->r[1].v = m->r[1];
    out->r[2].v = m->r[2];
    out->r[3].v = *t;
    out->r[0].w = out->r[1].w = out->r[2].w = g_ts4_event_value;
    out->r[3].w = 1.0f;
}
