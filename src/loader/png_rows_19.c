/* Derived from libpng 1.2.x (libpng license); see THIRD_PARTY_NOTICES.md. Altered to match Loader_DLL.xex. */
#include "../xbox360/ex7_png.h"
#ifdef _MSC_VER
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif
void ts4_tailcall_fn_833E3A30_834400A0(ex7_png_struct *png_ptr, ex7_png_info *info_ptr); /* png_info_destroy */
void ts4l_free_tag_pair_8344C6B0(ex7_png_struct *png_ptr, void *ptr);                                    /* png_free */
void ts4_tailcall_fn_8344C6B0_8343FFE8(ex7_png_struct *png_ptr, void *ptr);                           /* png_zfree */
int ts4l_zlib_inflateEnd_83453D70(ex7_z_stream *strm);                                                     /* inflateEnd */

void fn_834470D0(ex7_png_struct *png_ptr, ex7_png_info *info_ptr, ex7_png_info *end_info_ptr)
{
    unsigned char tmp_jmp[0x540];
    void *error_fn;
    void *warning_fn;
    void *error_ptr;

    if (info_ptr != 0)
        ts4_tailcall_fn_833E3A30_834400A0(png_ptr, info_ptr);
    if (end_info_ptr != 0)
        ts4_tailcall_fn_833E3A30_834400A0(png_ptr, end_info_ptr);
    ts4l_free_tag_pair_8344C6B0(png_ptr, png_ptr->zbuf);
    ts4l_free_tag_pair_8344C6B0(png_ptr, png_ptr->row_buf);
    ts4l_free_tag_pair_8344C6B0(png_ptr, png_ptr->prev_row);
    ts4l_free_tag_pair_8344C6B0(png_ptr, png_ptr->palette_lookup);
    ts4l_free_tag_pair_8344C6B0(png_ptr, png_ptr->dither_index);
    ts4l_free_tag_pair_8344C6B0(png_ptr, png_ptr->gamma_table);
    if (png_ptr->free_me & 0x1000)
        ts4_tailcall_fn_8344C6B0_8343FFE8(png_ptr, png_ptr->palette);
    if (png_ptr->free_me & 0x2000)
        ts4l_free_tag_pair_8344C6B0(png_ptr, png_ptr->trans);
    if (png_ptr->gamma_16_table != 0) {
        int i;
        int istop = (1 << (8 - png_ptr->gamma_shift));
        for (i = 0; i < istop; i++)
            ts4l_free_tag_pair_8344C6B0(png_ptr, png_ptr->gamma_16_table[i]);
        ts4l_free_tag_pair_8344C6B0(png_ptr, png_ptr->gamma_16_table);
    }
    ts4l_zlib_inflateEnd_83453D70(&png_ptr->zstream);
    memcpy(tmp_jmp, png_ptr->jmpbuf, sizeof(tmp_jmp));
    error_fn = png_ptr->error_fn;
    warning_fn = png_ptr->warning_fn;
    error_ptr = png_ptr->error_ptr;
    memset(png_ptr, 0, sizeof(ex7_png_struct));
    png_ptr->error_fn = error_fn;
    png_ptr->warning_fn = warning_fn;
    png_ptr->error_ptr = error_ptr;
    memcpy(png_ptr->jmpbuf, tmp_jmp, sizeof(tmp_jmp));
}

void *ts4l_if_call_seq_fn_8340D710_8344C640(ex7_png_struct *png_ptr, unsigned int size); /* png_malloc */

void fn_83450848(ex7_png_struct *png_ptr)
{
    unsigned int buf_size;

    buf_size = ((png_ptr->usr_channels * png_ptr->usr_bit_depth * png_ptr->width + 7) >> 3) + 1;
    png_ptr->row_buf = (unsigned char *)ts4l_if_call_seq_fn_8340D710_8344C640(png_ptr, buf_size);
    png_ptr->row_buf[0] = 0;
    if (png_ptr->do_filter & 0x10) {
        png_ptr->sub_row = (unsigned char *)ts4l_if_call_seq_fn_8340D710_8344C640(png_ptr, png_ptr->rowbytes + 1);
        png_ptr->sub_row[0] = 1;
    }
    if (png_ptr->do_filter & 0xe0) {
        png_ptr->prev_row = (unsigned char *)ts4l_if_call_seq_fn_8340D710_8344C640(png_ptr, buf_size);
        memset(png_ptr->prev_row, 0, buf_size);
        if (png_ptr->do_filter & 0x20) {
            png_ptr->up_row = (unsigned char *)ts4l_if_call_seq_fn_8340D710_8344C640(png_ptr, png_ptr->rowbytes + 1);
            png_ptr->up_row[0] = 2;
        }
        if (png_ptr->do_filter & 0x40) {
            png_ptr->avg_row = (unsigned char *)ts4l_if_call_seq_fn_8340D710_8344C640(png_ptr, png_ptr->rowbytes + 1);
            png_ptr->avg_row[0] = 3;
        }
        if (png_ptr->do_filter & 0x80) {
            png_ptr->paeth_row = (unsigned char *)ts4l_if_call_seq_fn_8340D710_8344C640(png_ptr, png_ptr->rowbytes + 1);
            png_ptr->paeth_row[0] = 4;
        }
    }
    if (png_ptr->interlaced) {
        if (!(png_ptr->transformations & 0x02)) {
            png_ptr->num_rows = (png_ptr->height + 7) >> 3;
            png_ptr->usr_width = (png_ptr->width + 7) >> 3;
        } else {
            png_ptr->num_rows = png_ptr->height;
            png_ptr->usr_width = png_ptr->width;
        }
    } else {
        png_ptr->num_rows = png_ptr->height;
        png_ptr->usr_width = png_ptr->width;
    }
    png_ptr->zstream.avail_out = png_ptr->zbuf_size;
    png_ptr->zstream.next_out = png_ptr->zbuf;
}
