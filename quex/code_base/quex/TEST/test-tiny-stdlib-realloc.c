#include <stdio.h>
#include "support/C/hwut_unit.h"
#include "malloc_print.h"
#include "common.h"


int main(int argc, char** argv)
{
    void*     result;
    uint64_t  x = 91;
    ptrdiff_t i = 0;
    int       realloc_n = 0;
    hwut_info("Tiny Standard Library replacement: Malloc & Free (scenarios);\n"
              "CHOICES: 3, 4a, 4b, 6-front, 6-back, 6-mid-0, 6-mid-1, wild;");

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
        for(aux_count_n=0; aux_count_n<1047584 ; ++aux_count_n) {
            x = (x * x * (x + aux_count_n)) % 751 + 17;
            if( x % 2 ) {
                i = pick_random_pointer(/* NullF */false);
                if(i != -1){
                    hwut_verify(aux_p[i]!=NULL); 
                    result = quex_realloc(aux_p[i], (x%21)*quex_MemoryGranularity);
                    if(result) aux_p[i] = result;
                }
            }
            else if( x % 3 ) {
                i = pick_random_pointer(/* NullF */true);
                if(i != -1){
                    hwut_verify(aux_p[i]==NULL); 
                    aux_p[i] = quex_malloc((x%21)*quex_MemoryGranularity);
                }
            }
            else {
                i = pick_random_pointer(/* NullF */false);
                if(i != -1) { 
                    hwut_verify(aux_p[i]!=NULL); 
                    quex_free(aux_p[i]); aux_p[i] = NULL; 
                }
            }
        }
        clean_pointer_array();
    }

    aux_malloc_statistics_print();
    printf("\n");
    printf("<terminated: %i>\n", (int)aux_count_n);
    return 0;
}

