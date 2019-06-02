/* vim: set ft=c:
 * (C) Frank-Rene Schaefer */
#ifndef  QUEX_INCLUDE_GUARD__QUEX__BYTE_LOADER__BYTE_LOADER_I
#define  QUEX_INCLUDE_GUARD__QUEX__BYTE_LOADER__BYTE_LOADER_I

$$INC: quex/byte_loader/ByteLoader$$

QUEX_NAMESPACE_QUEX_OPEN

extern QUEX_TYPE_STREAM_POSITION
QUEX_NAME_LIB(ByteLoader_tell)(QUEX_GNAME_LIB(ByteLoader)* me);

extern QUEX_TYPE_STREAM_POSITION
QUEX_NAME_LIB(ByteLoader_seek)(QUEX_GNAME_LIB(ByteLoader)* me, QUEX_TYPE_STREAM_POSITION Position);

extern size_t                    
QUEX_NAME_LIB(ByteLoader_load)(QUEX_GNAME_LIB(ByteLoader)* me, void* begin_p, const size_t N, bool* end_of_stream_f);

extern void                    
QUEX_NAME_LIB(ByteLoader_print_this)(QUEX_GNAME_LIB(ByteLoader)* me);

void
QUEX_NAME_LIB(ByteLoader_construct)(QUEX_GNAME_LIB(ByteLoader)* me, 
                     bool                       BinaryModeF,
                     QUEX_TYPE_STREAM_POSITION  (*tell)(QUEX_GNAME_LIB(ByteLoader)* me),
                     QUEX_TYPE_STREAM_POSITION  (*seek)(QUEX_GNAME_LIB(ByteLoader)* me, QUEX_TYPE_STREAM_POSITION Pos),
                     size_t                     (*load)(QUEX_GNAME_LIB(ByteLoader)*, void*, const size_t, bool*),
                     void                       (*destruct)(QUEX_GNAME_LIB(ByteLoader)*),
                     void                       (*print_this)(QUEX_GNAME_LIB(ByteLoader)*),
                     bool                       (*compare_handle)(const QUEX_GNAME_LIB(ByteLoader)*, 
                                                                  const QUEX_GNAME_LIB(ByteLoader)*))
{
    me->tell               = QUEX_GNAME_LIB(ByteLoader_tell);
    me->seek               = QUEX_GNAME_LIB(ByteLoader_seek);
    me->load               = QUEX_GNAME_LIB(ByteLoader_load);
    me->print_this         = QUEX_GNAME_LIB(ByteLoader_print_this);
    me->derived.tell       = tell;
    me->derived.seek       = seek;
    me->derived.load       = load;
    me->derived.print_this = print_this;
    me->destruct           = destruct;
    me->compare_handle     = compare_handle;
    me->on_nothing         = (bool  (*)(struct QUEX_GNAME_LIB(ByteLoader_tag)*, size_t, size_t))0;

    me->initial_position   = tell(me);
    me->read_byte_i        = 0;
    me->binary_mode_f      = BinaryModeF;          /* Default: 'false' is SAFE */

    me->element_size       = 1;                    /* Default: 1 [byte]        */

    me->ownership          = E_Ownership_EXTERNAL; /* Default                  */
}

QUEX_TYPE_STREAM_POSITION
QUEX_NAME_LIB(ByteLoader_tell)(QUEX_GNAME_LIB(ByteLoader)* me)
{
    return me->derived.tell(me);
}

void
QUEX_NAME_LIB(ByteLoader_seek_disable)(QUEX_GNAME_LIB(ByteLoader)* me)
{
    me->derived.seek = (QUEX_TYPE_STREAM_POSITION (*)(QUEX_GNAME_LIB(ByteLoader)*, QUEX_TYPE_STREAM_POSITION))0;
}

bool
QUEX_NAME_LIB(ByteLoader_seek_is_enabled)(QUEX_GNAME_LIB(ByteLoader)* me)
{
    return me->derived.seek ? true : false;
}

QUEX_TYPE_STREAM_POSITION
QUEX_NAME_LIB(ByteLoader_seek)(QUEX_GNAME_LIB(ByteLoader)* me, QUEX_TYPE_STREAM_POSITION Position)
{
    ptrdiff_t   chunk_size = 1024;
    uint8_t*    tmp_buffer;
    ptrdiff_t   loaded_n;
    ptrdiff_t   remaining;
    bool        end_of_stream_f = false;

    if( Position < me->initial_position ) {
        me->read_byte_i = (QUEX_TYPE_STREAM_POSITION)-1;
    }
    else if( ! me->derived.seek ) {
        me->read_byte_i = (QUEX_TYPE_STREAM_POSITION)-1;
    }
    else if( me->binary_mode_f ) {
        me->read_byte_i = me->derived.seek(me, Position);
    }
    else {
        me->derived.seek(me, me->initial_position);
        /* There is no other way, then to read until the position.           */
        tmp_buffer = (uint8_t*)QUEX_NAME_LIB(MemoryManager_allocate)(chunk_size, E_MemoryObjectType_TEXT);

        for(remaining = (ptrdiff_t)Position; remaining ; remaining -= chunk_size) {
            loaded_n = me->derived.load(me, tmp_buffer, chunk_size, &end_of_stream_f);
            me->read_byte_i += loaded_n;
            if( loaded_n != chunk_size || end_of_stream_f ) {
                break;
            }
            else if( remaining < chunk_size ) {
                chunk_size = remaining;
            }
        }
        QUEX_NAME_LIB(MemoryManager_free)((void*)tmp_buffer, E_MemoryObjectType_TEXT);
    }
    return me->read_byte_i;
}

size_t                    
QUEX_NAME_LIB(ByteLoader_load)(QUEX_GNAME_LIB(ByteLoader)* me, void* begin_p, const size_t N, bool* end_of_stream_f)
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
    size_t    loaded_n;
    ptrdiff_t try_n = 0;
   
    *end_of_stream_f = false;

    if( ! N ) {
        return 0;
    }

    do {
        ++try_n;

        /* Try to load 'N' bytes.                                            */
        loaded_n = me->derived.load(me, begin_p, N, end_of_stream_f);
        if( loaded_n ) {
            /* If at least some bytes could be loaded, return 'success'.     */
            me->read_byte_i += loaded_n;
            return loaded_n;
        }

    } while( me->on_nothing && me->on_nothing(me, (size_t)try_n, N) );

    /* If user's on nothing returns 'false' no further attemps to read.      */
    *end_of_stream_f = true;

    return 0;
}

bool
QUEX_NAME_LIB(ByteLoader_is_equivalent)(const QUEX_GNAME_LIB(ByteLoader)* A, 
                                        const QUEX_GNAME_LIB(ByteLoader)* B)
/* RETURNS: true -- if A and B are equivalent.
 *          false -- else.                                                   */
{
    /* If two QUEX_GNAME_LIB(ByteLoader )classes use the same 'load()' function, then they 
     * should not be different. For example, it does not make sense to have
     * two loaders implementing stdandard libraries 'fread()' interface.     
     *
     * Further, it is always safe to return 'false'.                         */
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
     * to its pointer type.                                                  */
    return A->compare_handle(A, B);
}

void  
QUEX_NAME_LIB(ByteLoader_delete)(QUEX_GNAME_LIB(ByteLoader)** me)
{
    if( ! *me ) {
        return;
    }
    else if( (*me)->destruct ) {
        (*me)->destruct(*me);
    }
    /* NO 'else if'! */
    if( (*me)->ownership == E_Ownership_LEXICAL_ANALYZER ) {
        QUEX_NAME_LIB(MemoryManager_free)((void*)*me, E_MemoryObjectType_BYTE_LOADER);
    }
    (*me) = (QUEX_GNAME_LIB(ByteLoader)*)0;
}

void                    
QUEX_NAME_LIB(ByteLoader_print_this)(QUEX_GNAME_LIB(ByteLoader)* me)
{
    QUEX_DEBUG_PRINT("      byte_loader: {\n");
    QUEX_DEBUG_PRINT1("        binary_mode_f:    %s;\n", E_Boolean_NAME(me->binary_mode_f));
    QUEX_DEBUG_PRINT1("        element_size:     %i;\n", (int)me->element_size); 
    QUEX_DEBUG_PRINT1("        initial_position: %i;\n", (int)me->initial_position); 
    QUEX_DEBUG_PRINT1("        current_position: %i;\n", (int)me->tell(me)); 
    if( me->derived.print_this ) {
        me->derived.print_this(me);
    }
    QUEX_DEBUG_PRINT("      }\n");
}

QUEX_NAMESPACE_QUEX_CLOSE

#endif /*  QUEX_INCLUDE_GUARD__QUEX__BYTE_LOADER__BYTE_LOADER_I */
