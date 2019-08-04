#include <stdio.h>
#include "support/C/hwut_unit.h"
#include "ut/tiny_stdlib"
#include "ut/tiny_stdlib.i"
#include "malloc_print.h"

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

    aux_malloc_statistics_print();
    printf("<terminated: %i>\n", (int)count_n);
    return 0;
}

