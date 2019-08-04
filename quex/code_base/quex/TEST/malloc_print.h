#pragma once
#include "ut/tiny_stdlib"

extern void aux_print_calls(quex_MallocStatistic_calls* c);
extern void aux_print_region(const char* Name, quex_MallocStatistic_regions* r);
extern void aux_malloc_statistics_print();
extern void aux_print_pool();
