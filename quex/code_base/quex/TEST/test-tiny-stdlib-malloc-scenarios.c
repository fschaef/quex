#include <stdio.h>
#include "support/C/hwut_unit.h"
#include "ut/tiny_stdlib"
#include "ut/tiny_stdlib.i"
#include "malloc_print.h"

static char myMemories[4096];
static void* (p[10]) = { 0 };

uint32_t random_lehmer(uint32_t *s)
{
    return *s = ((uint64_t)(*s) * 279470273u) % 0xfffffffb;
}

ptrdiff_t pick_random_pointer(bool NullF) {
    /* Not max. efficient, not safe to succeed, but platform independent and does the job ...*/
    uint64_t  r;
    uint32_t  i = 531;
    ptrdiff_t TryN=100;
    uint64_t  N = (uint64_t)(sizeof(p)/sizeof(void*));

    for(r=0;r<TryN;++r) {
        i = random_lehmer(&i) % N;
        if(NullF) { if(p[(ptrdiff_t)i] == NULL) return (ptrdiff_t)i; }
        else      { if(p[(ptrdiff_t)i] != NULL) return (ptrdiff_t)i; }
    }
    return -1;
}

void clean_pointer_array()
{
    int i;
    for(i=0; i<sizeof(p)/sizeof(void*); ++i) {
        if(p[i]) { quex_free(p[i]); p[i] = NULL; }
    }
}

void INIT(int block_n) {
    errno = 0;
    printf("setup %i blocks   -> ", block_n);
    clean_pointer_array();
    quex_stdlib_init(myMemories, quex_MemoryGranularity*block_n);
    quex_MallocStatistic_print_pool();
    if(errno) printf(" error: %i;\n", errno); else printf("\n");
}
void MALLOC(int pointer_i, int block_n) {
    errno = 0;
    p[pointer_i] = quex_malloc(block_n*quex_MemoryGranularity);
    printf("alloc p%i, size=%i -> ", pointer_i, block_n);
    quex_MallocStatistic_print_pool();
    if(errno) printf(" error: %i;\n", errno); else printf("\n");
}
void FREE(int pointer_i) {
    errno = 0;
    quex_free(p[pointer_i]);
    p[pointer_i] = NULL;
    printf("free  p%i         -> ", pointer_i);
    quex_MallocStatistic_print_pool();
    if(errno) printf(" error: %i;\n", errno); else printf("\n");
}

int main(int argc, char** argv)
{
    ptrdiff_t count_n = 0;
    uint32_t  x = 91;
    ptrdiff_t i = 0;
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
        for(count_n=0; count_n<1048576 ; ++count_n) {
            x = random_lehmer(&x);
            if( x % 3 ) {
                i = pick_random_pointer(/* NullF */true);
                if(i != -1){
                    hwut_verify(p[i]==NULL); 
                    p[i] = quex_malloc((x%21)*quex_MemoryGranularity);
                }
            }
            else {
                i = pick_random_pointer(/* NullF */false);
                if(i != -1) { 
                    hwut_verify(p[i]!=NULL); 
                    quex_free(p[i]); p[i] = NULL; 
                }
            }
        }
        clean_pointer_array();
    }

    aux_malloc_statistics_print();
    printf("\n");
    printf("<terminated: %i>\n", (int)count_n);
    return 0;
}

