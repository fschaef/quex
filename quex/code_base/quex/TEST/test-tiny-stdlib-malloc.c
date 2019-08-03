#include <stdio.h>
#include "support/C/hwut_unit.h"
#include "ut/tiny_stdlib"
#include "ut/tiny_stdlib.i"

static void self_malloc_statistics_print();
static void self_print_region(const char* Name, quex_MallocStatistic_regions* r);
static void self_print_calls(quex_MallocStatistic_calls* c);

static char myMemories[4096];


int main(int argc, char** argv)
{
    void*  p0, *p1, *p2, *p3;
    size_t i;
    ptrdiff_t count_n = 0;
    hwut_info("Tiny Standard Library replacement: Malloc & Free;\n"
              "CHOICES: 1block, 2blocks, 2blocks:1chunk, wild;");

    hwut_if_choice("1block") {
        quex_stdlib_init(&myMemories[0], quex_MemoryGranularity*2);
        hwut_verify(quex_malloc(0) == NULL); 
        for(i=quex_MemoryGranularity;i>0; --i) {
            p0 = quex_malloc(i);
            hwut_verify(p0             != NULL); 
            hwut_verify(quex_malloc(i) == NULL); 
            quex_free(p0);
            ++count_n;
        }
    }
    hwut_if_choice("2blocks") {
        quex_stdlib_init(&myMemories[0], quex_MemoryGranularity*4);
        hwut_verify(quex_malloc(0) == NULL); 
        for(i=quex_MemoryGranularity;i>0; --i) {
            p0 = quex_malloc(i);
            hwut_verify(p0             != NULL); 
            p1 = quex_malloc(i);
            hwut_verify(p1             != NULL); 
            hwut_verify(quex_malloc(i) == NULL); 
            quex_free(p0);
            quex_free(p1);
            ++count_n;
        }
    }
    hwut_if_choice("2blocks:1chunk") {
        quex_stdlib_init(&myMemories[0], quex_MemoryGranularity*4);
        hwut_verify(quex_malloc(0) == NULL); 
        for(i=quex_MemoryGranularity*2;i>quex_MemoryGranularity; --i) {
            p0 = quex_malloc(i);
            hwut_verify(p0             != NULL); 
            hwut_verify(quex_malloc(i) == NULL); 
            quex_free(p0);
            ++count_n;
        }
    }
    hwut_if_choice("wild") {
        quex_stdlib_init(&myMemories[0], quex_MemoryGranularity*10);
        hwut_verify(quex_malloc(0) == NULL); 
        for(i=1;i<=10*quex_MemoryGranularity; ++i) {
            p0 = quex_malloc(i*8);
            p1 = quex_malloc(i*4);
            p2 = quex_malloc(i*2);
            p3 = quex_malloc(i);
            if(p0) quex_free(p0);
            if(p1) quex_free(p1);
            if(p2) quex_free(p2);
            if(p3) quex_free(p3);
            ++count_n;
        }
    }

    self_malloc_statistics_print();
    printf("<terminated: %i>\n", (int)count_n);
    return 0;
}

static void self_malloc_statistics_print()
{
    quex_MallocStatistic  s;

    quex_MallocStatistic_get(&s);

    printf("{\n   free: %i; allocated: %i; allocated-max: %i; granularity: %i; admin: %i;\n",
           (int)s.free_byte_n, (int)s.allocated_byte_n, 
           (int)s.allocated_byte_n_watermark, (int)s.granularity_in_byte, 
           (int)(s.free_regions.n + s.allocated_regions.n)*(int)quex_MemoryGranularity);
    self_print_region("free_regions:  ", &s.free_regions);
    self_print_region("alloc_regions: ", &s.allocated_regions);
    self_print_calls(&s.calls);
    printf("}\n");
}

static void self_print_region(const char* Name, quex_MallocStatistic_regions* r)
{
    printf("   %s { n: %i; size-max: %i; size-min: %i; }\n",
           Name, (int)r->n, 
           (int)r->largest_size_in_byte, (int)r->smallest_size_in_byte);
}

static void self_print_calls(quex_MallocStatistic_calls* c)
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

