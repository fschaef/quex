/* vim: set ft=c:
 * (C) Frank-Rene Schaefer */
#ifndef  QUEX_INCLUDE_GUARD_LIB_QUEX__BYTE_LOADER__BYTE_LOADER_I
#define  QUEX_INCLUDE_GUARD_LIB_QUEX__BYTE_LOADER__BYTE_LOADER_I

#include "lexical_analysis/lib/quex/byte_loader/ByteLoader"
#include "lexical_analysis/lib/quex/operations"
#include "lexical_analysis/lib/quex/asserts"



extern QUEX_TYPE_STREAM_POSITION
quex_ByteLoader_tell(quex_ByteLoader* me);

extern void                      
quex_ByteLoader_seek(quex_ByteLoader* me, QUEX_TYPE_STREAM_POSITION ReadByteIdx);

extern size_t                    
quex_ByteLoader_load(quex_ByteLoader* me, void* begin_p, const size_t N, bool* end_of_stream_f);

extern void                    
quex_ByteLoader_print_this(quex_ByteLoader* me);

void
quex_ByteLoader_construct(quex_ByteLoader* me, 
                     bool                       BinaryModeF,
                     size_t                     ChunkSizeInBytes,
                     QUEX_TYPE_STREAM_POSITION  ChunkPositionOfReadByteIdxZero,
                     void                       (*chunk_seek)(quex_ByteLoader* me, QUEX_TYPE_STREAM_POSITION Pos),
                     size_t                     (*chunk_load)(quex_ByteLoader*, void*, const size_t, bool*),
                     void                       (*destruct)(quex_ByteLoader*),
                     void                       (*print_this)(quex_ByteLoader*),
                     bool                       (*compare_handle)(const quex_ByteLoader*, 
                                                                  const quex_ByteLoader*))
{
    me->tell               = quex_ByteLoader_tell;
    me->seek               = quex_ByteLoader_seek;
    me->load               = quex_ByteLoader_load;
    me->print_this         = quex_ByteLoader_print_this;
    me->derived.chunk_seek = chunk_seek;
    me->derived.chunk_load = chunk_load;
    me->derived.print_this = print_this;
    me->destruct           = destruct;
    me->compare_handle     = compare_handle;
    me->on_nothing         = (bool  (*)(struct quex_ByteLoader_tag*, size_t, size_t))0;

    /* Set element size before 'tell()'!                                       */
    me->chunk_size_in_bytes                = ChunkSizeInBytes;  
    me->chunk_position_of_read_byte_i_zero = ChunkPositionOfReadByteIdxZero;
    me->read_byte_i        = 0;
    me->binary_mode_f      = BinaryModeF;          /* Default: 'false' is SAFE */

    me->ownership          = E_Ownership_EXTERNAL; /* Default                  */
}

QUEX_TYPE_STREAM_POSITION
quex_ByteLoader_tell(quex_ByteLoader* me)
{
    return me->read_byte_i; 
}

void
quex_ByteLoader_seek_disable(quex_ByteLoader* me)
{
    me->derived.chunk_seek = (void (*)(quex_ByteLoader*, QUEX_TYPE_STREAM_POSITION))0;
}

bool
quex_ByteLoader_seek_is_enabled(quex_ByteLoader* me)
{
    return me->derived.chunk_seek ? true : false;
}

void                      
quex_ByteLoader_seek(quex_ByteLoader* me, QUEX_TYPE_STREAM_POSITION ReadByteIdx)
{
    uint8_t*      tmp_buffer;
    size_t        loaded_n;                                    /* [byte] */
    size_t        block_size = 1024 * me->chunk_size_in_bytes; /* [byte] */
    bool          end_of_stream_f = false;
    QUEX_TYPE_STREAM_POSITION TargetChunkIdx = ReadByteIdx / (QUEX_TYPE_STREAM_POSITION)me->chunk_size_in_bytes; 

    /* Current implementation: only load a multiple of 'chunk_size_in_bytes'.
     * => only seek to positions which are multiples of 'chunk_size_in_bytes'.*/
    __quex_assert(ReadByteIdx % (QUEX_TYPE_STREAM_POSITION)me->chunk_size_in_bytes == 0);

    /* "x < 0": 
     * expressed in a safe manner for any integer type, signed or unsigned:  */
    if( ReadByteIdx < (QUEX_TYPE_STREAM_POSITION)1 && ReadByteIdx != (QUEX_TYPE_STREAM_POSITION)0 ) {
        me->read_byte_i = 0;
        return;
    }
    else if( ! me->derived.chunk_seek ) {
        return;
    }
    else if( me->binary_mode_f ) {
        me->derived.chunk_seek(me, TargetChunkIdx);
        me->read_byte_i = TargetChunkIdx * (QUEX_TYPE_STREAM_POSITION)me->chunk_size_in_bytes;
        return;
    }
    else {
        /* No reliable seek: 
         * Reset the stream, then read until the requested position.          */
        me->derived.chunk_seek(me, me->chunk_position_of_read_byte_i_zero);
        tmp_buffer = (uint8_t*)quex_MemoryManager_allocate((size_t)block_size, 
                                                                     E_MemoryObjectType_TEXT);

        me->read_byte_i = 0;
        while( me->read_byte_i != ReadByteIdx ) {
            block_size = QUEX_RANGE(block_size, me->chunk_size_in_bytes, (size_t)(ReadByteIdx - me->read_byte_i));
            loaded_n   = me->load(me, tmp_buffer, block_size, &end_of_stream_f);
            /* 'load()' increments '.read_byte_i'                             */
            if( loaded_n != block_size || end_of_stream_f ) {
                break;
            }
        }
        quex_MemoryManager_free((void*)tmp_buffer, E_MemoryObjectType_TEXT);
        return;
    }
}

size_t                    
quex_ByteLoader_load(quex_ByteLoader* me, void* begin_p, const size_t N, bool* end_of_stream_f)
/* RETURNS: != 0, if something could be loaded
 *          == 0, if nothing could be loaded further. End of stream (EOS).   
 *
 * Additionally, 'end_of_stream_f' may hint the end of the stream while still
 * some bytes have been loaded. 
 *
 *    *end_of_stream_f == true  => End of stream has been reached.
 *    *end_of_stream_f == false => No assumption if end of stream ore not.
 *
 * The first case is solely a hint to help the caller to act upon end of stream
 * before actually reading zero bytes. It may spare a unnecessary load-cycle
 * which ends up with no load at all.                                        */
{
    size_t    loaded_chunk_n;
    ptrdiff_t try_n = 0;
   
    /* Current implementation: only load a multiple of 'chunk_size_in_bytes'.
     * => only seek to positions which are multiples of 'chunk_size_in_bytes'.*/
    __quex_assert(N % me->chunk_size_in_bytes == 0);

    *end_of_stream_f = false;

    if( ! N ) {
        return 0;
    }

#   if 0
    /* Provide content on byte-granulatity, even if the chunk size > 1. ______*/
    if( me->chunk_cache.has_content_f ) {
        sub_byte_i = me->read_byte_i % me->chunk_size_in_bytes;
        remaining_byte_n = me->chunk_size_in_bytes - sub_byte_i;
        if( remaining_byte_n =< N ) {
            memcpy(begin_p, &me->chunk_cache.data[sub_byte_i], N);
            me->read_byte_i += N;
            return N;
        }
        else {
            memcpy(begin_p, &me->chunk_cache.data[sub_byte_i], remaining_byte_n);
            me->read_byte_i += remaining_byte_n;
            N               -= remaining_byte_n;
        }
    }
    /*________________________________________________________________________*/
#   endif

    do {
        ++try_n;

        /* Try to load 'N' bytes.                                             */
        loaded_chunk_n = me->derived.chunk_load(me, begin_p, N / me->chunk_size_in_bytes, end_of_stream_f);
        if( loaded_chunk_n ) {
            /* If at least some bytes could be loaded, return 'success'.      */
            me->read_byte_i += (QUEX_TYPE_STREAM_POSITION)(loaded_chunk_n * me->chunk_size_in_bytes);
            return loaded_chunk_n * me->chunk_size_in_bytes;
        }

    } while( me->on_nothing && me->on_nothing(me, (size_t)try_n, N) );

    /* If user's on nothing returns 'false' no further attemps to read.       */
    *end_of_stream_f = true;

    return 0;
}

bool
quex_ByteLoader_is_equivalent(const quex_ByteLoader* A, 
                                        const quex_ByteLoader* B)
/* RETURNS: true -- if A and B are equivalent.
 *          false -- else.                                                    */
{
    /* If two QUEX_GNAME_LIB(ByteLoader )classes use the same 'load()' function, then they 
     * should not be different. For example, it does not make sense to have
     * two loaders implementing stdandard libraries 'fread()' interface.     
     *
     * Further, it is always safe to return 'false'.                          */
    if( A == NULL ) {
        if( B != NULL ) return false; 
        else            return true;
    }
    else if( B == NULL ) {
        return false;
    }
    else if( A->load != B->load ) {
        return false;
    }

    /* The 'compare_handle()' function can now safely cast the two pointers
     * to its pointer type.                                                   */
    return A->compare_handle(A, B);
}

void  
quex_ByteLoader_delete(quex_ByteLoader** me)
{
    if( ! *me ) {
        return;
    }
    else if( (*me)->destruct ) {
        (*me)->destruct(*me);
    }
    /* NO 'else if'! */
    if( (*me)->ownership == E_Ownership_LEXER ) {
        quex_MemoryManager_free((void*)*me, E_MemoryObjectType_BYTE_LOADER);
    }
    (*me) = (quex_ByteLoader*)0;
}

void                    
quex_ByteLoader_print_this(quex_ByteLoader* me)
{
    QUEX_DEBUG_PRINT("      byte_loader: {\n");
    QUEX_DEBUG_PRINT1("        binary_mode_f:    %s;\n", E_Boolean_NAME(me->binary_mode_f));
    QUEX_DEBUG_PRINT1("        chunk_size_in_bytes:     %i;\n", (int)me->chunk_size_in_bytes); 
    QUEX_DEBUG_PRINT1("        initial_position: %i;\n", (int)me->chunk_position_of_read_byte_i_zero); 
    QUEX_DEBUG_PRINT1("        current_position: %i;\n", (int)me->tell(me)); 
    if( me->derived.print_this ) {
        me->derived.print_this(me);
    }
    QUEX_DEBUG_PRINT("      }\n");
}



#endif /*  QUEX_INCLUDE_GUARD_LIB_QUEX__BYTE_LOADER__BYTE_LOADER_I */
