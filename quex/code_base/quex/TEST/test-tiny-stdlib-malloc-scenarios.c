#include <stdio.h>
#include "support/C/hwut_unit.h"
#include "ut/tiny_stdlib"
#include "malloc_print.h"
#include "common.h"

int main(int argc, char** argv)
{
    ptrdiff_t aux_count_n = 0;
    uint32_t  x = 91;
    ptrdiff_t i = 0;
    hwut_info("Tiny Standard Library replacement: Malloc & Free (scenarios);\n"
              "CHOICES: 3, 4, 5, 6, wild;");

    hwut_if_choice("3") {
        INIT(3);
        MALLOC(0,1);
        MALLOC(1,1); hwut_verify(aux_p[1]==NULL);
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
        MALLOC(1,1); hwut_verify(aux_p[1]==NULL);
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
        for(aux_count_n=0; aux_count_n<1048576 ; ++aux_count_n) {
            x = random_lehmer(&x);
            if( x % 3 ) {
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

