/* 0x881B4F60: Insert copies of an inner vector of 8-byte elements. */
typedef struct { unsigned int words[2]; } Element8;
#define ITEM_COPY fn_881B6A80
#define ITEM_ASSIGN fn_881B8180
#define REALLOC_INSERT ts4_vector_realloc_insert_881B6EB0
#define ELEMENT Element8
#define VECTOR_FILL_INSERT ts4_vector_elem8vec_insert_n_881B4F60
#include "vector_fill_insert.h"
