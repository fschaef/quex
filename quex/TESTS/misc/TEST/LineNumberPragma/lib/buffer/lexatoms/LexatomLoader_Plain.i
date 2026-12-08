/*  -*- C++ -*-  vim: set syntax=cpp: */
/* (C) 2008 Frank-Rene Schaefer*/
#ifndef  QUEX_INCLUDE_GUARD_LineNumberPragma__BUFFER__LEXATOMS__LEXATOM_LOADER_PLAIN_I
#define  QUEX_INCLUDE_GUARD_LineNumberPragma__BUFFER__LEXATOMS__LEXATOM_LOADER_PLAIN_I
/**/


#include <cerrno>
#include <stdexcept>

#include "LineNumberPragma/lib/definitions"
#include "LineNumberPragma/lib/buffer/Buffer"
#include "LineNumberPragma/lib/buffer/lexatoms/LexatomLoader"
#include "LineNumberPragma/lib/quex/MemoryManager"



inline void
LineNumberPragma_LexatomLoader_Plain_construct(LineNumberPragma_LexatomLoader_Plain*, quex::ByteLoader* byte_loader);

inline ptrdiff_t 
LineNumberPragma_LexatomLoader_Plain_stomach_byte_n(LineNumberPragma_LexatomLoader* alter_ego);

inline void 
LineNumberPragma_LexatomLoader_Plain_stomach_clear(LineNumberPragma_LexatomLoader* alter_ego);

inline void   
LineNumberPragma_LexatomLoader_Plain_destruct(LineNumberPragma_LexatomLoader* alter_ego);

inline size_t 
LineNumberPragma_LexatomLoader_Plain_load_lexatoms(LineNumberPragma_LexatomLoader* alter_ego,
                                             LineNumberPragma_lexatom_t*     RegionBeginP, 
                                             const size_t           N,
                                             bool*                  end_of_stream_f,
                                             bool*                  encoding_error_f);

inline void 
LineNumberPragma_LexatomLoader_Plain_fill_prepare(LineNumberPragma_LexatomLoader*  alter_ego,
                                            LineNumberPragma_Buffer*         buffer,
                                            void**                     begin_p,
                                            const void**               end_p);

inline ptrdiff_t 
LineNumberPragma_LexatomLoader_Plain_fill_finish(LineNumberPragma_LexatomLoader*  alter_ego,
                                           LineNumberPragma_lexatom_t*         insertion_p,
                                           const LineNumberPragma_lexatom_t*   BufferEnd,
                                           const void*                ContentEnd);

inline void 
LineNumberPragma_LexatomLoader_Plain_get_fill_boundaries(LineNumberPragma_LexatomLoader* alter_ego,
                                                   LineNumberPragma_Buffer*        buffer,
                                                   void**                    begin_p, 
                                                   const void**              end_p);

inline void 
LineNumberPragma_LexatomLoader_Plain_print_this(LineNumberPragma_LexatomLoader* alter_ego);

inline LineNumberPragma_LexatomLoader*
LineNumberPragma_LexatomLoader_Plain_new(quex::ByteLoader* byte_loader)
{
    LineNumberPragma_LexatomLoader_Plain*  me = \
         (LineNumberPragma_LexatomLoader_Plain*) \
          quex::MemoryManager_allocate(sizeof(LineNumberPragma_LexatomLoader_Plain),
                                         E_MemoryObjectType_BUFFER_FILLER);
    if( ! me ) {
        return (LineNumberPragma_LexatomLoader*)0;
    }
    /* __quex_assert(byte_loader); not for manual filling. */

    LineNumberPragma_LexatomLoader_Plain_construct(me, byte_loader);

    return &me->base;
}

inline void
LineNumberPragma_LexatomLoader_Plain_construct(LineNumberPragma_LexatomLoader_Plain* me, 
                                         quex::ByteLoader*     byte_loader)
{
    /* A linear relationship between stream position and lexatom index 
     * requires that the input stream is in 'binary mode'. That is, the 
     * stream position is proportional to the number of bytes that lie 
     * behind.                                                               */
    ptrdiff_t   byte_n_per_lexatom = byte_loader && byte_loader->binary_mode_f ? 
                                       (ptrdiff_t)sizeof(LineNumberPragma_lexatom_t) : -1;
    LineNumberPragma_LexatomLoader_setup(&me->base,
                                   LineNumberPragma_LexatomLoader_Plain_load_lexatoms,
                                   LineNumberPragma_LexatomLoader_Plain_stomach_byte_n,
                                   LineNumberPragma_LexatomLoader_Plain_stomach_clear,
                                   LineNumberPragma_LexatomLoader_Plain_destruct, 
                                   LineNumberPragma_LexatomLoader_Plain_fill_prepare, 
                                   LineNumberPragma_LexatomLoader_Plain_fill_finish, 
                                   LineNumberPragma_LexatomLoader_Plain_get_fill_boundaries,
                                   LineNumberPragma_LexatomLoader_Plain_print_this,
                                   byte_loader,
                                   byte_n_per_lexatom);
}

inline ptrdiff_t 
LineNumberPragma_LexatomLoader_Plain_stomach_byte_n(LineNumberPragma_LexatomLoader* alter_ego) 
{
    (void)alter_ego;
    return (ptrdiff_t)0;
}

inline void 
LineNumberPragma_LexatomLoader_Plain_stomach_clear(LineNumberPragma_LexatomLoader* alter_ego) 
{
    (void)alter_ego;
}

inline void 
LineNumberPragma_LexatomLoader_Plain_destruct(LineNumberPragma_LexatomLoader* alter_ego) 
/* destruct_self: Free resources occupied by 'me' BUT NOT 'myself'.
 * delete_self:   Free resources occupied by 'me' AND 'myself'.              */
{
    (void)alter_ego;
    /* There is nothing allocated by a LexatomLoader_Plain. 
     * Nothing to do.                                                        */
}

inline size_t   
LineNumberPragma_LexatomLoader_Plain_load_lexatoms(LineNumberPragma_LexatomLoader*  alter_ego,
                                             LineNumberPragma_lexatom_t*         RegionBeginP, 
                                             const size_t               N,
                                             bool*                      end_of_stream_f,  
                                             bool*                      encoding_error_f)
/* Loads content into a region of memory. Does NOT effect any of the buffer's
 * variables. 
 *
 * RETURNS: Number of loaded lexatoms into the given region.               */
{ 
    LineNumberPragma_LexatomLoader_Plain* me = (LineNumberPragma_LexatomLoader_Plain*)alter_ego;
    size_t                          loaded_byte_n = (size_t)-1;
    size_t                          loaded_n;
    (void)encoding_error_f;

    __quex_assert(0 != alter_ego); 
    __quex_assert(0 != RegionBeginP); 
    __quex_assert(0 != me->base.byte_loader); 
    /* NOT: QUEX_IF_ASSERTS_poison(RegionBeginP, &RegionBeginP[N]);
     * The buffer must remain intact, in case that not all is loaded.        */
    loaded_byte_n = me->base.byte_loader->load(me->base.byte_loader, 
                                               RegionBeginP, 
                                               N * sizeof(LineNumberPragma_lexatom_t),
                                               end_of_stream_f);

    if( loaded_byte_n % sizeof(LineNumberPragma_lexatom_t) ) {
        QUEX_DEBUG_PRINT("Error: End of file cuts in the middle of a multi-byte character.");
    }
    loaded_n = loaded_byte_n / sizeof(LineNumberPragma_lexatom_t);

    return loaded_n;
}

inline void 
LineNumberPragma_LexatomLoader_Plain_fill_prepare(LineNumberPragma_LexatomLoader* alter_ego,
                                            LineNumberPragma_Buffer*        buffer,
                                            void**                    begin_p,
                                            const void**              end_p)
{
    /* Move-away of passed content in engine's buffer is done by caller. */
    alter_ego->derived.get_fill_boundaries(alter_ego, buffer, begin_p, end_p);
}

inline void 
LineNumberPragma_LexatomLoader_Plain_get_fill_boundaries(LineNumberPragma_LexatomLoader* alter_ego,
                                                   LineNumberPragma_Buffer*        buffer,
                                                   void**                    begin_p, 
                                                   const void**              end_p)
{
    (void)alter_ego;

    *begin_p = (void*)buffer->content_end(buffer);
    *end_p   = (void*)buffer->content_space_end(buffer);
}

inline ptrdiff_t 
LineNumberPragma_LexatomLoader_Plain_fill_finish(LineNumberPragma_LexatomLoader*  alter_ego,
                                           LineNumberPragma_lexatom_t*         insertion_p,
                                           const LineNumberPragma_lexatom_t*   BufferEnd,
                                           const void*                FilledEndP_raw)
{
    const LineNumberPragma_lexatom_t*  FilledEndP = (const LineNumberPragma_lexatom_t*)FilledEndP_raw;
    (void)alter_ego;
    (void)BufferEnd;

    __quex_assert(FilledEndP >= insertion_p);
    __quex_assert(FilledEndP <= BufferEnd);
    /* Assert triggers => FilledEndP points WRONGLY BEHIND terminating zero. 
     * (FilledEndP, may point to it, at max.)                                */
    __quex_assert(   FilledEndP     <= insertion_p 
                  || FilledEndP[-1] != QUEX_LineNumberPragma_SETTING_BUFFER_LEXATOM_BUFFER_BORDER);

    /* Copying of content is done, already, by caller.                       */
    /* Inserted number of lexatoms = End - Begin.                            */
    return (ptrdiff_t)(FilledEndP - insertion_p);
}

inline void 
LineNumberPragma_LexatomLoader_Plain_print_this(LineNumberPragma_LexatomLoader* alter_ego)
{
    (void)alter_ego;
    QUEX_DEBUG_PRINT("      type:                           plain;\n");
}



#include "LineNumberPragma/lib/buffer/lexatoms/LexatomLoader.i"

#endif /* __INCLUDE_GUARD__QUEX_BUFFER_INPUT_STRATEGY_PLAIN_I__ */
