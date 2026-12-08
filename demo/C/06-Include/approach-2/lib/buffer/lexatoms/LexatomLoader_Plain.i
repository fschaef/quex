/*  -*- C++ -*-  vim: set syntax=cpp: */
/* (C) 2008 Frank-Rene Schaefer*/
#ifndef  QUEX_INCLUDE_GUARD_Easy__BUFFER__LEXATOMS__LEXATOM_LOADER_PLAIN_I
#define  QUEX_INCLUDE_GUARD_Easy__BUFFER__LEXATOMS__LEXATOM_LOADER_PLAIN_I
/**/


#include "approach-2/lib/definitions"
#include "approach-2/lib/buffer/Buffer"
#include "approach-2/lib/buffer/lexatoms/LexatomLoader"
#include "approach-2/lib/quex/MemoryManager"



 void
Easy_LexatomLoader_Plain_construct(Easy_LexatomLoader_Plain*, quex_ByteLoader* byte_loader);

 ptrdiff_t 
Easy_LexatomLoader_Plain_stomach_byte_n(Easy_LexatomLoader* alter_ego);

 void 
Easy_LexatomLoader_Plain_stomach_clear(Easy_LexatomLoader* alter_ego);

 void   
Easy_LexatomLoader_Plain_destruct(Easy_LexatomLoader* alter_ego);

 size_t 
Easy_LexatomLoader_Plain_load_lexatoms(Easy_LexatomLoader* alter_ego,
                                             Easy_lexatom_t*     RegionBeginP, 
                                             const size_t           N,
                                             bool*                  end_of_stream_f,
                                             bool*                  encoding_error_f);

 void 
Easy_LexatomLoader_Plain_fill_prepare(Easy_LexatomLoader*  alter_ego,
                                            Easy_Buffer*         buffer,
                                            void**                     begin_p,
                                            const void**               end_p);

 ptrdiff_t 
Easy_LexatomLoader_Plain_fill_finish(Easy_LexatomLoader*  alter_ego,
                                           Easy_lexatom_t*         insertion_p,
                                           const Easy_lexatom_t*   BufferEnd,
                                           const void*                ContentEnd);

 void 
Easy_LexatomLoader_Plain_get_fill_boundaries(Easy_LexatomLoader* alter_ego,
                                                   Easy_Buffer*        buffer,
                                                   void**                    begin_p, 
                                                   const void**              end_p);

 void 
Easy_LexatomLoader_Plain_print_this(Easy_LexatomLoader* alter_ego);

 Easy_LexatomLoader*
Easy_LexatomLoader_Plain_new(quex_ByteLoader* byte_loader)
{
    Easy_LexatomLoader_Plain*  me = \
         (Easy_LexatomLoader_Plain*) \
          quex_MemoryManager_allocate(sizeof(Easy_LexatomLoader_Plain),
                                         E_MemoryObjectType_BUFFER_FILLER);
    if( ! me ) {
        return (Easy_LexatomLoader*)0;
    }
    /* __quex_assert(byte_loader); not for manual filling. */

    Easy_LexatomLoader_Plain_construct(me, byte_loader);

    return &me->base;
}

 void
Easy_LexatomLoader_Plain_construct(Easy_LexatomLoader_Plain* me, 
                                         quex_ByteLoader*     byte_loader)
{
    /* A linear relationship between stream position and lexatom index 
     * requires that the input stream is in 'binary mode'. That is, the 
     * stream position is proportional to the number of bytes that lie 
     * behind.                                                               */
    ptrdiff_t   byte_n_per_lexatom = byte_loader && byte_loader->binary_mode_f ? 
                                       (ptrdiff_t)sizeof(Easy_lexatom_t) : -1;
    Easy_LexatomLoader_setup(&me->base,
                                   Easy_LexatomLoader_Plain_load_lexatoms,
                                   Easy_LexatomLoader_Plain_stomach_byte_n,
                                   Easy_LexatomLoader_Plain_stomach_clear,
                                   Easy_LexatomLoader_Plain_destruct, 
                                   Easy_LexatomLoader_Plain_fill_prepare, 
                                   Easy_LexatomLoader_Plain_fill_finish, 
                                   Easy_LexatomLoader_Plain_get_fill_boundaries,
                                   Easy_LexatomLoader_Plain_print_this,
                                   byte_loader,
                                   byte_n_per_lexatom);
}

 ptrdiff_t 
Easy_LexatomLoader_Plain_stomach_byte_n(Easy_LexatomLoader* alter_ego) 
{
    (void)alter_ego;
    return (ptrdiff_t)0;
}

 void 
Easy_LexatomLoader_Plain_stomach_clear(Easy_LexatomLoader* alter_ego) 
{
    (void)alter_ego;
}

 void 
Easy_LexatomLoader_Plain_destruct(Easy_LexatomLoader* alter_ego) 
/* destruct_self: Free resources occupied by 'me' BUT NOT 'myself'.
 * delete_self:   Free resources occupied by 'me' AND 'myself'.              */
{
    (void)alter_ego;
    /* There is nothing allocated by a LexatomLoader_Plain. 
     * Nothing to do.                                                        */
}

 size_t   
Easy_LexatomLoader_Plain_load_lexatoms(Easy_LexatomLoader*  alter_ego,
                                             Easy_lexatom_t*         RegionBeginP, 
                                             const size_t               N,
                                             bool*                      end_of_stream_f,  
                                             bool*                      encoding_error_f)
/* Loads content into a region of memory. Does NOT effect any of the buffer's
 * variables. 
 *
 * RETURNS: Number of loaded lexatoms into the given region.               */
{ 
    Easy_LexatomLoader_Plain* me = (Easy_LexatomLoader_Plain*)alter_ego;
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
                                               N * sizeof(Easy_lexatom_t),
                                               end_of_stream_f);

    if( loaded_byte_n % sizeof(Easy_lexatom_t) ) {
        QUEX_DEBUG_PRINT("Error: End of file cuts in the middle of a multi-byte character.");
    }
    loaded_n = loaded_byte_n / sizeof(Easy_lexatom_t);

    return loaded_n;
}

 void 
Easy_LexatomLoader_Plain_fill_prepare(Easy_LexatomLoader* alter_ego,
                                            Easy_Buffer*        buffer,
                                            void**                    begin_p,
                                            const void**              end_p)
{
    /* Move-away of passed content in engine's buffer is done by caller. */
    alter_ego->derived.get_fill_boundaries(alter_ego, buffer, begin_p, end_p);
}

 void 
Easy_LexatomLoader_Plain_get_fill_boundaries(Easy_LexatomLoader* alter_ego,
                                                   Easy_Buffer*        buffer,
                                                   void**                    begin_p, 
                                                   const void**              end_p)
{
    (void)alter_ego;

    *begin_p = (void*)buffer->content_end(buffer);
    *end_p   = (void*)buffer->content_space_end(buffer);
}

 ptrdiff_t 
Easy_LexatomLoader_Plain_fill_finish(Easy_LexatomLoader*  alter_ego,
                                           Easy_lexatom_t*         insertion_p,
                                           const Easy_lexatom_t*   BufferEnd,
                                           const void*                FilledEndP_raw)
{
    const Easy_lexatom_t*  FilledEndP = (const Easy_lexatom_t*)FilledEndP_raw;
    (void)alter_ego;
    (void)BufferEnd;

    __quex_assert(FilledEndP >= insertion_p);
    __quex_assert(FilledEndP <= BufferEnd);
    /* Assert triggers => FilledEndP points WRONGLY BEHIND terminating zero. 
     * (FilledEndP, may point to it, at max.)                                */
    __quex_assert(   FilledEndP     <= insertion_p 
                  || FilledEndP[-1] != QUEX_Easy_SETTING_BUFFER_LEXATOM_BUFFER_BORDER);

    /* Copying of content is done, already, by caller.                       */
    /* Inserted number of lexatoms = End - Begin.                            */
    return (ptrdiff_t)(FilledEndP - insertion_p);
}

 void 
Easy_LexatomLoader_Plain_print_this(Easy_LexatomLoader* alter_ego)
{
    (void)alter_ego;
    QUEX_DEBUG_PRINT("      type:                           plain;\n");
}



#include "approach-2/lib/buffer/lexatoms/LexatomLoader.i"

#endif /* __INCLUDE_GUARD__QUEX_BUFFER_INPUT_STRATEGY_PLAIN_I__ */
