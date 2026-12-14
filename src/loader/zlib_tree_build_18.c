/* Loader bindings for the shared zlib trees implementation. */
#define png2_zlib_pqdownheap_88302430 ts4l_zlib_pqdownheap_834639D8
#define png2_zlib_gen_bitlen_88302520 ts4l_zlib_gen_bitlen_83463AC8
#define png2_zlib_scan_tree_88302760 ts4l_zlib_scan_tree_83463D08
#define png2_zlib_send_tree_88302888 ts4l_zlib_send_tree_83463E30
#define png2_zlib_send_all_trees_88302DD8 ts4l_zlib_send_all_trees_83464380
#define lbl_88026C44 lbl_8307B49C
#define png2_zlib_compress_block_88303088 ts4l_zlib_compress_block_834646E8
#define lbl_88027218 lbl_8307BA70
#define lbl_88026BD0 lbl_8307B428
#define lbl_88027418 lbl_8307BC70
#define png2_zlib_tr_init_883034B8 ts4l_zlib_tr_init_83464DB8
#define lbl_88027630 lbl_8307BE88
#define png2_zlib_build_tree_88303558 fn_83464EF0
#define png2_zlib_tr_stored_block_88303828 ts4l_zlib_tr_stored_block_83465250
#define png2_zlib_tr_align_883039B0 ts4l_zlib_tr_align_834653D8
#define png2_zlib_tr_flush_block_88303CE0 fn_83465708
#define PNG2_TREE_LINKAGE
#include "../xbox360/png2_zlib_trees.c"

/* Loader retains a standalone entry in addition to the inlined call. */
int ts4l_zlib_build_bl_tree_834651C0(png2_deflate_state *s)
{
    return png2_zlib_build_bl_tree(s);
}
