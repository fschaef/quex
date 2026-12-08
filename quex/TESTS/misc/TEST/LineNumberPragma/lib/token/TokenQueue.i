/* -*- C++ -*- vim: set syntax=cpp: 
 * PURPOSE: Token Queue 
 *
 * A token queue is a queue where read and write cycles are separate.
 * That is, when the queue is filled, it is not read until the 
 * filling terminated. Then, the read does not terminate before there
 * is no more token left.
 *
 * Wrap-arround is neither necessary nor meaningful!
 *
 * (C) 2004-2017 Frank-Rene Schaefer                                          */
#ifndef QUEX_INCLUDE_GUARD_LineNumberPragma__TOKEN__TOKEN_QUEUE_I
#define QUEX_INCLUDE_GUARD_LineNumberPragma__TOKEN__TOKEN_QUEUE_I

#include "LineNumberPragma/lib/definitions"
#include "LineNumberPragma/lib/quex/asserts"
#include "LineNumberPragma/lib/quex/MemoryManager"

/* NOTE: LineNumberPragma_Token must be defined at this place!                       */

#include "LineNumberPragma/lib/token/TokenQueue"




#define QUEX_TOKEN_ID_IS_REPEATABLE(ID) ((ID) == QUEX_TKN_DEDENT) 



inline void             
LineNumberPragma_TokenQueue_push_core(LineNumberPragma_TokenQueue* me, LineNumberPragma_token_id_t Id);

inline bool
LineNumberPragma_TokenQueue_construct(LineNumberPragma_TokenQueue* me, 
                                LineNumberPragma*    lexer,
                                const size_t           N)
/* me:     The token queue.
 * Memory: Pointer to memory of token queue, 0x0 --> no initial memory.
 * N:      Number of token objects that the array can carry.                  */
{
    LineNumberPragma_Token*   iterator   = 0x0;
    LineNumberPragma_Token*   memory     = (LineNumberPragma_Token*)quex::MemoryManager_allocate(
                                             N * sizeof(LineNumberPragma_Token),
                                             E_MemoryObjectType_TOKEN_ARRAY);
    LineNumberPragma_Token*   memory_end = &memory[N];

    if( ! memory ) {
        LineNumberPragma_TokenQueue_resources_absent_mark(me);
        return false;
    }

    __quex_assert(memory != 0x0);

    /* Call placement new (plain constructor) for all tokens in chunk.        */
    for(iterator = memory; iterator != memory_end; ++iterator) {
        LineNumberPragma_Token_construct(iterator);
    }
    LineNumberPragma_TokenQueue_init(me, memory, memory_end); 
    me->the_lexer = lexer;
    return true;
}

inline void
LineNumberPragma_TokenQueue_reset(LineNumberPragma_TokenQueue* me) 
{                                                    
    me->read_iterator  = (LineNumberPragma_Token*)me->begin; 
    me->write_iterator = (LineNumberPragma_Token*)me->begin; 
}

inline void
LineNumberPragma_TokenQueue_init(LineNumberPragma_TokenQueue* me, 
                           LineNumberPragma_Token*       Memory, 
                           LineNumberPragma_Token*       MemoryEnd) 
{
    me->begin = Memory;                           
    me->end   = MemoryEnd;                        
    LineNumberPragma_TokenQueue_reset(me);                                
}

inline void
LineNumberPragma_TokenQueue_resources_absent_mark(LineNumberPragma_TokenQueue* me) 
{
    me->begin          = (LineNumberPragma_Token*)0;                           
    me->end            = (LineNumberPragma_Token*)0;
    me->read_iterator  = (LineNumberPragma_Token*)0; 
    me->write_iterator = (LineNumberPragma_Token*)0; 
    me->the_lexer      = (LineNumberPragma*)0; 
}

inline bool
LineNumberPragma_TokenQueue_resources_absent(LineNumberPragma_TokenQueue* me) 
{
    return    me->begin          == (LineNumberPragma_Token*)0                           
           && me->end            == (LineNumberPragma_Token*)0
           && me->read_iterator  == (LineNumberPragma_Token*)0 
           && me->write_iterator == (LineNumberPragma_Token*)0
           && me->the_lexer      == (LineNumberPragma*)0;
}

inline void
LineNumberPragma_TokenQueue_destruct(LineNumberPragma_TokenQueue* me)
{
    LineNumberPragma_Token* iterator = 0x0;
    /* Call explicit destructors for all tokens in array                      */
    for(iterator = me->begin; iterator != me->end; ++iterator) {
        LineNumberPragma_Token_destruct(iterator);
    }

    quex::MemoryManager_free((void*)&me->begin[0],
                               E_MemoryObjectType_TOKEN_ARRAY);

    /* The memory chunk for the token queue itself is located inside the
     * analyzer object. Thus, no explicit free is necessary. In case of user
     * managed token queue memory the user takes care of the deletion.        */
    LineNumberPragma_TokenQueue_resources_absent_mark(me);
}

inline void   
LineNumberPragma_TokenQueue_remainder_get(LineNumberPragma_TokenQueue* me,
                                    LineNumberPragma_Token**      begin,
                                    LineNumberPragma_Token**      end)
{
    *begin = me->read_iterator;
    *end   = me->write_iterator;
    LineNumberPragma_TokenQueue_reset(me);
}

inline void 
LineNumberPragma_TokenQueue_memory_get(LineNumberPragma_TokenQueue* me,
                                 LineNumberPragma_Token**      memory,
                                 size_t*                n)
{
    *memory = me->begin;
    *n      = (size_t)(me->end - me->begin);
}

inline bool 
LineNumberPragma_TokenQueue_is_full(LineNumberPragma_TokenQueue* me) 
{ return me->write_iterator >= me->end; }

inline bool 
LineNumberPragma_TokenQueue_is_empty(LineNumberPragma_TokenQueue* me)
{ return me->read_iterator == me->write_iterator; }

inline void             
LineNumberPragma_TokenQueue_push(LineNumberPragma_TokenQueue* me,
                           LineNumberPragma_token_id_t     Id)
/* Push a token and set only its token identifier.                           */
{

    if( QUEX_TOKEN_ID_IS_REPEATABLE(Id) ) {
        me->write_iterator->column_n = 1;
    }

    LineNumberPragma_TokenQueue_push_core(me, Id);
}

inline void             
LineNumberPragma_TokenQueue_push_core(LineNumberPragma_TokenQueue* me,
                                LineNumberPragma_token_id_t     Id)
{
    if( LineNumberPragma_TokenQueue_is_full(me) ) {
        me->the_lexer->error_code = E_Error_Token_QueueOverflow;
        return;
    }
    LineNumberPragma_TokenQueue_assert_before_sending(me);  

       me->write_iterator->line_n   = me->the_lexer->counter._line_number_at_begin;
     me->write_iterator->column_n = me->the_lexer->counter._column_number_at_begin;

    me->write_iterator->id = Id;              
    ++(me->write_iterator);       
}


inline void             
LineNumberPragma_TokenQueue_push_text(LineNumberPragma_TokenQueue* me,
                                LineNumberPragma_token_id_t     Id,
                                LineNumberPragma_lexatom_t*     BeginP,
                                LineNumberPragma_lexatom_t*     EndP)
/* Push a token and set its 'text' member.                                    */
{
    LineNumberPragma_TokenQueue_assert_before_sending(me);
    LineNumberPragma_Token_take_text(me->write_iterator, BeginP, EndP);
    LineNumberPragma_TokenQueue_push(me, Id);
}





inline void             
LineNumberPragma_TokenQueue_push_repeated(LineNumberPragma_TokenQueue* me,
                                    LineNumberPragma_token_id_t     Id,
                                    size_t                 RepetitionN)
/* Push a repeated token by 'RepetitionN' times. This is only addmissible for
 * TokenId-s specified in the 'repeated_token' section of the '.qx' file.     */
{
    LineNumberPragma_TokenQueue_assert_before_sending(me);  
    __quex_assert(RepetitionN != 0);        
    __quex_assert(QUEX_TOKEN_ID_IS_REPEATABLE(Id));

    me->write_iterator->column_n = RepetitionN;
    LineNumberPragma_TokenQueue_push_core(me, Id);
}


inline LineNumberPragma_Token* 
LineNumberPragma_TokenQueue_pop(LineNumberPragma_TokenQueue* me)
{
    __quex_assert(LineNumberPragma_TokenQueue_begin(me) != 0x0);

    if( LineNumberPragma_TokenQueue_is_empty(me) ) {        
        return (LineNumberPragma_Token*)0;
    }
    else if( QUEX_TOKEN_ID_IS_REPEATABLE(me->read_iterator->id) ) {
        if( me->read_iterator->column_n > 1 ) { 
            me->read_iterator->column_n -= 1;
            if( me->read_iterator->column_n != 0 ) {
                return me->read_iterator;  
            }
        }
    }
    /* Tokens are in queue --> take next token from queue                    */ 
    return me->read_iterator++;
}
#undef QUEX_TOKEN_ID_IS_REPEATABLE




inline LineNumberPragma_Token* LineNumberPragma_TokenQueue_begin(LineNumberPragma_TokenQueue* me)
{ return me->begin; }

inline LineNumberPragma_Token* LineNumberPragma_TokenQueue_back(LineNumberPragma_TokenQueue* me)
{ return me->end - 1; }

inline LineNumberPragma_Token* LineNumberPragma_TokenQueue_last_token(LineNumberPragma_TokenQueue* me)
{ return me->write_iterator == me->begin ? (LineNumberPragma_Token*)0 : &me->write_iterator[-1]; }

inline size_t LineNumberPragma_TokenQueue_available_n(LineNumberPragma_TokenQueue* me) 
{ return (size_t)(me->end - me->write_iterator); }

inline void
LineNumberPragma_TokenQueue_set_token_TERMINATION(LineNumberPragma_TokenQueue* me) 
/* Reset entire token queue and set the token 'TERMINATION'. This should
 * only be called in case of a detected error.                                */
{
    LineNumberPragma_TokenQueue_reset(me);

    LineNumberPragma_TokenQueue_push_text(me, QUEX_TKN_TERMINATION, 
                                    (LineNumberPragma_lexatom_t*)0, (LineNumberPragma_lexatom_t*)0);


}

inline bool             
LineNumberPragma_TokenQueue_assert_before_sending(LineNumberPragma_TokenQueue* me)
{                                                                              
    if( ! LineNumberPragma_TokenQueue_assert_after_sending(me) ) {
        return false;
    } 
    /* End of token queue has not been reached.                       */          
    __quex_assert((me)->write_iterator != (me)->end);                             
    /* No token sending after 'TERMINATION'.                          */          
    __quex_assert(   (me)->write_iterator         == (me)->begin                  
                  || (me)->write_iterator[-1].id !=  QUEX_TKN_TERMINATION ); 
    return true;
} 

inline bool             
LineNumberPragma_TokenQueue_assert_after_sending(LineNumberPragma_TokenQueue* me)
{                                                                     
    __quex_assert((me)->begin != 0x0);                                   
    __quex_assert((me)->read_iterator  >= (me)->begin);                  
    __quex_assert((me)->write_iterator >= (me)->read_iterator);          
    /* If the following breaks, then the given queue size was to small*/ 
    if( (me)->write_iterator > (me)->end ) {                            
        QUEX_ERROR_EXIT("Error: Token queue overflow.");                 
        return false;
    }                                                                    
    return true;
}



#endif /* QUEX_INCLUDE_GUARD_LineNumberPragma__TOKEN__TOKEN_QUEUE_I */
