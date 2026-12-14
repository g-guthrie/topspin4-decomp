/* Derived from the IJG JPEG library 6b (IJG license); see THIRD_PARTY_NOTICES.md. Altered to match Loader_DLL.xex. */
#include "../xbox360/jp1_jpeg.h"
#ifdef _MSC_VER
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif
void ts4l_jpeg_idct_start_pass_83459BD0(struct ts4_jpeg_decomp *cinfo);

void fn_83459FC0(struct ts4_jpeg_decomp *cinfo)
{
    struct ts4_jpeg_idct_controller *idct;
    int ci;
    struct ts4_jpeg_component_info *compptr;

    idct = (struct ts4_jpeg_idct_controller *)(*cinfo->mem->alloc_small)(cinfo, 1, sizeof(*idct));
    cinfo->idct = idct;
    idct->start_pass = ts4l_jpeg_idct_start_pass_83459BD0;
    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
        compptr->dct_table = (*cinfo->mem->alloc_small)(cinfo, 1, 64 * sizeof(int));
        memset(compptr->dct_table, 0, 64 * sizeof(int));
        idct->cur_method[ci] = -1;
    }
}
