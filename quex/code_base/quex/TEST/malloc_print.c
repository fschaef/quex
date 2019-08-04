#include "malloc_print.h"
#include "ut/tiny_stdlib"
#include <stdio.h>

void aux_malloc_statistics_print()
{
    quex_MallocStatistic  s;

    quex_MallocStatistic_get(&s);

    printf("{\n   free: %i; allocated: %i; allocated-max: %i; granularity: %i; admin: %i;\n",
           (int)s.free_byte_n, (int)s.allocated_byte_n, 
           (int)s.allocated_byte_n_watermark, (int)s.granularity_in_byte, 
           (int)(s.free_regions.n + s.allocated_regions.n)*(int)quex_MemoryGranularity);
    aux_print_region("free_regions:  ", &s.free_regions);
    aux_print_region("alloc_regions: ", &s.allocated_regions);
    aux_print_calls(&s.calls);
    printf("}\n");
}

void aux_print_region(const char* Name, quex_MallocStatistic_regions* r)
{
    printf("   %s { n: %i; size-max: %i; size-min: %i; }\n",
           Name, (int)r->n, 
           (int)r->largest_size_in_byte, (int)r->smallest_size_in_byte);
}

void aux_print_calls(quex_MallocStatistic_calls* c)
{
    printf("   calls: {\n");
    printf("      malloc:  { n: %i; failures: %i; step-number-avrg: %i; step-number-max: %i; }\n",
           (int)c->malloc_n, (int)c->malloc_failure_n,
           c->malloc_n ? (int)(c->malloc_search_step_n_total/c->malloc_n) : 0, (int)c->malloc_search_step_n_watermark);
    printf("      free:    { n: %i; }\n", 
           (int)c->free_n);
    printf("      realloc: { n: %i; failures: %i; }\n", 
           (int)c->realloc_n, (int)c->realloc_failure_n);
    printf("   }\n");
}


