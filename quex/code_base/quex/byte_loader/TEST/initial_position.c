/* PURPOSE: Check that as long as the target of 'seek' is in range,
 *          the required position is reached.
 *
 * NOTE: Nothing can be set for seeking beyond the borders, because some
 *       APIs allow that and assume that one might want to wait until data
 *       comes in.
 *
 * (C) Frank-Rene Schaefer                                                   */
#include <basic_functionality.h>
#include <hwut_unit.h>
#include <assert.h>

#ifdef __cplusplus
#define quex_ByteLoader quex::ByteLoader
#endif

void
initial_position(quex_ByteLoader* me, QUEX_TYPE_STREAM_POSITION test_file_size)
{
    QUEX_TYPE_STREAM_POSITION positions[] = { 0, 1, 2, 3, -1, -1, -1, -1, -1 };
    QUEX_TYPE_STREAM_POSITION target = 0;
    QUEX_TYPE_STREAM_POSITION position_told = 0;
    int                       i, k, count;
    bool                      end_of_file_f;
    uint8_t                   tmp[64];

    positions[0] = 0;
    positions[1] = me->chunk_size_in_bytes;
    positions[2] = me->chunk_size_in_bytes * 2;
    positions[3] = me->chunk_size_in_bytes * 3;
    positions[4] = test_file_size - (QUEX_TYPE_STREAM_POSITION)me->chunk_size_in_bytes * 3;
    positions[5] = test_file_size - (QUEX_TYPE_STREAM_POSITION)me->chunk_size_in_bytes * 2;
    positions[6] = test_file_size - (QUEX_TYPE_STREAM_POSITION)me->chunk_size_in_bytes;
    positions[7] = test_file_size;
    positions[8] = test_file_size + (QUEX_TYPE_STREAM_POSITION)me->chunk_size_in_bytes;

    count = 0;
    for(i=0; i<=8; ++i) {
        me->seek(me, positions[i]);
        for(k=0; k<=8 ; ++k) {
            target = positions[k];
            me->seek(me, target);
            // printf("ip: %i; target %i; tell: %i; \n", (int)ip, (int)target, (int)me->tell(me));
            position_told = me->tell(me);
            if( target < test_file_size ) {
                hwut_verify(target == position_told);
            }
            else {
                /* No assumptions can be made about the position upon seeking
                 * beyond the limits.                                         */
                hwut_verify(0 == me->load(me, &tmp[0], me->chunk_size_in_bytes, &end_of_file_f));
            }
            ++count;
        }
    }
    printf("<terminated: %i>\n", count);
}

