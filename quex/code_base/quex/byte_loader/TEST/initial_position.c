/* PURPOSE: This tests checks that the byte loader NEVER seeks before 
 *          the initial position.
 *
 * (C) Frank-Rene Schaefer                                                   */
#include <basic_functionality.h>
#include <hwut_unit.h>
#include <assert.h>

#ifdef __cplusplus
#define quex_ByteLoader quex::ByteLoader
#endif

void
initial_position(quex_ByteLoader* me)
{
    QUEX_TYPE_STREAM_POSITION ip;
    QUEX_TYPE_STREAM_POSITION target = 0;
    int                       count;
#   ifndef TEST_FILE_GRANULARITY
    QUEX_TYPE_STREAM_POSITION delta = 1;
#   else
    QUEX_TYPE_STREAM_POSITION delta = TEST_FILE_GRANULARITY;
#   endif

    count = 0;
    for(ip=0; ip < (QUEX_TYPE_STREAM_POSITION)TEST_FILE_SIZE ; ip += delta) {
        me->initial_position = ip;
        for(target=0; target < TEST_FILE_SIZE + 4; 
            target = target + (QUEX_TYPE_STREAM_POSITION)1) {
            me->seek(me, target);
            // printf("ip: %i; target %i; tell: %i; \n", (int)ip, (int)target, (int)me->tell(me));
            if( target < ip )                  hwut_verify(target != me->tell(me));
            else if( target < TEST_FILE_SIZE ) hwut_verify(target == me->tell(me));
            ++count;
        }
    }
    printf("<terminated: %i>\n", count);
}

