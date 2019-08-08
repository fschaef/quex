#include <stdio.h>
#include "support/C/hwut_unit.h"
#include "ut/tiny_stdlib"
#include "ut/tiny_stdlib.i"
#include "malloc_print.h"

static char  myMemories[4096];
static void* (p[10]) = { 0 };
ptrdiff_t    count_n = 0;

uint32_t random_lehmer(uint32_t *s)
{
    return *s = ((uint64_t)(*s) * 279470273u) % 0xfffffffb;
}
ptrdiff_t pick_random_pointer(bool NullF) {
    /* Not max. efficient, not safe to succeed, but platform independent and does the job ...*/
    uint64_t  r;
    ptrdiff_t i;
    ptrdiff_t TryN=100;
    uint64_t  N = (uint64_t)(sizeof(p)/sizeof(void*));
    uint32_t  x = 531;

    for(r=0;r<TryN;++r) {
        x = random_lehmer(&x); i = (ptrdiff_t)x % N;
        if(NullF) { if(p[i] == NULL) return i; }
        else      { if(p[i] != NULL) return i; }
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
    printf("setup %i blocks     -> ", block_n);
    clean_pointer_array();
    quex_stdlib_init(myMemories, quex_MemoryGranularity*block_n);
    quex_MallocStatistic_print_pool(); 
    if(errno) printf(" error: %i;\n", errno); else printf("\n");
    ++count_n;
}
void MALLOC(int pointer_i, int block_n) {
    errno = 0;
    p[pointer_i] = quex_malloc(block_n*quex_MemoryGranularity);
    printf("alloc p%i, size=%i   -> ", pointer_i, block_n);
    quex_MallocStatistic_print_pool(); 
    if(errno) printf(" error: %i;\n", errno); else printf("\n");
    ++count_n;
}
void REALLOC(int pointer_i, int block_n) {
    errno = 0;
    void* result = quex_realloc(p[pointer_i], block_n*quex_MemoryGranularity);
    if(result) p[pointer_i] = result;
    printf("realloc p%i, size=%i -> ", pointer_i, block_n);
    quex_MallocStatistic_print_pool(); 
    if(errno) printf(" error: %i;\n", errno); else printf("\n");
    ++count_n;
}
void FREE(int pointer_i) {
    errno = 0;
    quex_free(p[pointer_i]);
    p[pointer_i] = NULL;
    printf("free  p%i           -> ", pointer_i);
    quex_MallocStatistic_print_pool(); 
    if(errno) printf(" error: %i;\n", errno); else printf("\n");
    ++count_n;
}

int main(int argc, char** argv)
{
    void*     result;
    uint64_t  x = 91;
    ptrdiff_t i = 0;
    int       realloc_n = 0;
    hwut_info("Tiny Standard Library replacement: Malloc & Free (scenarios);\n"
              "CHOICES: 3, 4a, 4b, 6-front, 6-back, 6-mid-0, 6-mid-1, wild;");
    (void)myMemories;


    hwut_if_choice("3") {
        INIT(3);
        MALLOC(0,1);
        REALLOC(0,1); 
        REALLOC(0,2); 
        REALLOC(0,3); 
        FREE(0);
    }
    hwut_if_choice("4a") {
        INIT(4);
        MALLOC(0,1);
        MALLOC(1,1);
        REALLOC(1,1); /* error */
        FREE(0);
        REALLOC(1,2);
        REALLOC(1,3);
        REALLOC(1,4);
        FREE(1);
    }
    hwut_if_choice("4b") {
        INIT(4);
        MALLOC(0,1);
        MALLOC(1,1);
        REALLOC(0,1); /* error */
        FREE(1);
        REALLOC(0,2);
        REALLOC(0,3);
        REALLOC(0,4);
        FREE(0);
    }
    hwut_if_choice("6-front") {
        for(realloc_n=1; realloc_n<=4 ; ++realloc_n) {
            printf("\n-- reallocate %i --\n\n", realloc_n);
            INIT(6);
            MALLOC(0,1);
            MALLOC(1,1);
            MALLOC(2,1);
            FREE(0);
            REALLOC(1,realloc_n);
            FREE(1);
            FREE(2);
        }
    }
    hwut_if_choice("6-back") {
        for(realloc_n=1; realloc_n<=4 ; ++realloc_n) {
            printf("\n-- reallocate %i --\n\n", realloc_n);
            INIT(6);
            MALLOC(0,1);
            MALLOC(1,1);
            MALLOC(2,1);
            FREE(2);
            REALLOC(1,realloc_n);
            FREE(1);
            FREE(0);
        }
    }
    hwut_if_choice("6-mid-0") {
        for(realloc_n=1; realloc_n<=4 ; ++realloc_n) {
            printf("\n-- reallocate %i --\n\n", realloc_n);
            INIT(6);
            MALLOC(0,1);
            MALLOC(1,1);
            MALLOC(2,1);
            FREE(1);
            REALLOC(2,realloc_n);
            FREE(2);
            FREE(0);
        }
    }
    hwut_if_choice("6-mid-1") {
        for(realloc_n=1; realloc_n<=4 ; ++realloc_n) {
            printf("\n-- reallocate %i --\n\n", realloc_n);
            INIT(6);
            MALLOC(0,1);
            MALLOC(1,1);
            MALLOC(2,1);
            FREE(1);
            REALLOC(0,realloc_n);
            FREE(0);
            FREE(2);
        }
    }
    hwut_if_choice("wild") {
        INIT(21);
        for(count_n=0; count_n<1047584 ; ++count_n) {
            x = (x * x * (x + count_n)) % 751 + 17;
            if( x % 2 ) {
                i = pick_random_pointer(/* NullF */false);
                if(i != -1){
                    hwut_verify(p[i]!=NULL); 
                    result = quex_realloc(p[i], (x%21)*quex_MemoryGranularity);
                    if(result) p[i] = result;
                }
            }
            else if( x % 3 ) {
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

