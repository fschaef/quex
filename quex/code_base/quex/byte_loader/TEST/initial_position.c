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
    QUEX_TYPE_STREAM_POSITION position_told = 0;
    QUEX_TYPE_STREAM_POSITION test_file_size = TEST_FILE_SIZE;
    int                       count;
#   ifndef TEST_FILE_GRANULARITY
    QUEX_TYPE_STREAM_POSITION delta = 1;
#   else
    QUEX_TYPE_STREAM_POSITION delta = TEST_FILE_GRANULARITY;
#   endif
    QUEX_TYPE_STREAM_POSITION middle;
    QUEX_TYPE_STREAM_POSITION truncated;

    count = 0;
    for(ip=0; ip < test_file_size ; ip += delta) {
        me->chunk_position_of_read_byte_i_zero = ip;
        middle = (test_file_size - me->chunk_position_of_read_byte_i_zero * (QUEX_TYPE_STREAM_POSITION)me->chunk_size_in_bytes ) / (QUEX_TYPE_STREAM_POSITION)2;
        me->seek(me, middle);
        for(target=0; target < test_file_size + (QUEX_TYPE_STREAM_POSITION)4; target = target + (QUEX_TYPE_STREAM_POSITION)1) {
            me->seek(me, target);
            // printf("ip: %i; target %i; tell: %i; \n", (int)ip, (int)target, (int)me->tell(me));
            position_told = me->tell(me);
            truncated = target - target % (QUEX_TYPE_STREAM_POSITION)me->chunk_size_in_bytes;
            if( target <= test_file_size - ip ) {
                hwut_verify(truncated == position_told);
            }
            else {
                /* No assumptions can be made about 'seeking beyond' */
            }
            ++count;
        }
    }
    printf("<terminated: %i>\n", count);
}

