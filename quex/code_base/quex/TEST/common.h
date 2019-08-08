#pragma once


#include "ut/lib/quex/types.h"
#include "ut/tiny_stdlib"

extern void*      (aux_p[10]);
extern ptrdiff_t  aux_count_n;

uint32_t  random_lehmer(uint32_t *s);
ptrdiff_t pick_random_pointer(bool NullF);
void      clean_pointer_array();
void      INIT(int block_n);
void      MALLOC(int pointer_i, int block_n);
void      REALLOC(int pointer_i, int block_n);
void      FREE(int pointer_i);
