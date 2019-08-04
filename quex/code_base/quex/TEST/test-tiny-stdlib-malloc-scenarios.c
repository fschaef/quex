#include <stdio.h>
#include "support/C/hwut_unit.h"
#include "ut/tiny_stdlib"
#include "ut/tiny_stdlib.i"

static char myMemories[4096];
static void* (p[100]) = { 0 };

void INIT(int block_n) {
    printf("setup %i blocks   -> ", block_n);
    quex_stdlib_init(myMemories, quex_MemoryGranularity*block_n);
    quex_MallocStatistic_print_pool();
}
void MALLOC(int pointer_i, int block_n) {
    p[pointer_i] = quex_malloc(block_n*quex_MemoryGranularity);
    printf("alloc p%i, size=%i -> ", pointer_i, block_n);
    quex_MallocStatistic_print_pool();
}
void FREE(int pointer_i) {
    quex_free(p[pointer_i]);
    printf("free  p%i         -> ", pointer_i);
    quex_MallocStatistic_print_pool();
}

int main(int argc, char** argv)
{
    ptrdiff_t count_n = 0;
    hwut_info("Tiny Standard Library replacement: Malloc & Free (scenarios);\n");
    (void)myMemories;


    hwut_if_choice("3") {
        INIT(3);
        MALLOC(0,1);
        MALLOC(1,1); hwut_verify(p[1]==NULL);
        FREE(0);
        MALLOC(0,2);
        FREE(0);
    }
    hwut_if_choice("4") {
        INIT(4);
        MALLOC(0,1);
        MALLOC(1,1);
        FREE(1);
        MALLOC(1,1);
        FREE(0);
        MALLOC(0,1);
        FREE(0);
        FREE(1);
        MALLOC(0,2);
        MALLOC(1,1); hwut_verify(p[1]==NULL);
        FREE(0);
        MALLOC(0,3);
        FREE(0);
    }

    hwut_if_choice("5") {
        INIT(5);
        MALLOC(0, 1);
        MALLOC(1, 2);
        FREE(1);
        FREE(0);
        MALLOC(1, 2);
        MALLOC(0, 1);
        FREE(1);
        MALLOC(1, 2);
        FREE(0);
        FREE(1);
        MALLOC(1, 1);
        MALLOC(0, 1);
        FREE(0);
        FREE(1);
    }

    hwut_if_choice("6") {
        INIT(6);
        MALLOC(0, 2);
        MALLOC(1, 1);
        FREE(0);
        MALLOC(0, 1);
        FREE(1);
    }

    printf("\n");
    printf("<terminated: %i>\n", (int)count_n);
    return 0;
}

