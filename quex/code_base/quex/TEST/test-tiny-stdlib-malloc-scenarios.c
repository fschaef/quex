#include <stdio.h>
#include "support/C/hwut_unit.h"
#include "ut/tiny_stdlib"
#include "ut/tiny_stdlib.i"
#include "malloc_print.h"

static char myMemories[4096];
static void* (p[10]) = { 0 };

void INIT(int block_n) {
    int i;
    printf("setup %i blocks   -> ", block_n);
    for(i=0;i<10;++i) p[i]=NULL;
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
    p[pointer_i] = NULL;
    printf("free  p%i         -> ", pointer_i);
    quex_MallocStatistic_print_pool();
}

int main(int argc, char** argv)
{
    ptrdiff_t try_n = 0;
    ptrdiff_t count_n = 0;
    long      x = 91, i = 0;
    hwut_info("Tiny Standard Library replacement: Malloc & Free (scenarios);\n"
              "CHOICES: 3, 4, 5, 6, wild;");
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
        FREE(0);
    }
    hwut_if_choice("wild") {
        INIT(21);
        for(count_n=0; count_n<65536 ; ++count_n) {
            x = (x * x * (x + count_n)) % 751;
            if( x % 2 ) {
                for(i=0; i<9 && p[i] != NULL; ++i);
                if(p[i]==NULL){
                    x = (x * x * (x + count_n)) % 751;
                    p[i] = quex_malloc((x%4+1)*quex_MemoryGranularity);
                }
            }
            else {
                for(try_n=0; try_n<10; ++try_n) {
                    x = (x * x * (x + count_n)) % 751;
                    i = x % 9;
                    if(p[i]) { quex_free(p[i]); p[i] = NULL; break; }
                }
            }
        }
        for(i=0; try_n<10; ++try_n) {
            if(p[i]) { quex_free(p[i]); p[i] = NULL; }
        }
    }

    aux_malloc_statistics_print();
    printf("\n");
    printf("<terminated: %i>\n", (int)count_n);
    return 0;
}

