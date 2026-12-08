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
#ifndef QUEX_INCLUDE_GUARD_LexerForC__TOKEN__TOKEN_QUEUE_I
#define QUEX_INCLUDE_GUARD_LexerForC__TOKEN__TOKEN_QUEUE_I

#include "lexical_analysis/lib/definitions"
#include "lexical_analysis/lib/quex/asserts"
#include "lexical_analysis/lib/quex/MemoryManager"

/* NOTE: struct LexerForC_Token_tag must be defined at this place!                       */

#include "lexical_analysis/lib/token/TokenQueue"




#define QUEX_TOKEN_ID_IS_REPEATABLE(ID) NULL == "repeated token sending, but no token ids specified as '\repeatable'"



 void             
LexerForC_TokenQueue_push_core(LexerForC_TokenQueue* me, LexerForC_token_id_t Id);

 bool
LexerForC_TokenQueue_construct(LexerForC_TokenQueue* me, 
                                struct LexerForC_tag*    lexer,
                                const size_t           N)
/* me:     The token queue.
 * Memory: Pointer to memory of token queue, 0x0 --> no initial memory.
 * N:      Number of token objects that the array can carry.                  */
{
    struct LexerForC_Token_tag*   iterator   = 0x0;
    struct LexerForC_Token_tag*   memory     = (struct LexerForC_Token_tag*)quex_MemoryManager_allocate(
                                             N * sizeof(struct LexerForC_Token_tag),
                                             E_MemoryObjectType_TOKEN_ARRAY);
    struct LexerForC_Token_tag*   memory_end = &memory[N];

    if( ! memory ) {
        LexerForC_TokenQueue_resources_absent_mark(me);
        return false;
    }

    __quex_assert(memory != 0x0);

    /* Call placement new (plain constructor) for all tokens in chunk.        */
    for(iterator = memory; iterator != memory_end; ++iterator) {
        LexerForC_Token_construct(iterator);
    }
    LexerForC_TokenQueue_init(me, memory, memory_end); 
    me->the_lexer = lexer;
    return true;
}

 void
LexerForC_TokenQueue_reset(LexerForC_TokenQueue* me) 
{                                                    
    me->read_iterator  = (struct LexerForC_Token_tag*)me->begin; 
    me->write_iterator = (struct LexerForC_Token_tag*)me->begin; 
}

 void
LexerForC_TokenQueue_init(LexerForC_TokenQueue* me, 
                           struct LexerForC_Token_tag*       Memory, 
                           struct LexerForC_Token_tag*       MemoryEnd) 
{
    me->begin = Memory;                           
    me->end   = MemoryEnd;                        
    LexerForC_TokenQueue_reset(me);                                
}

 void
LexerForC_TokenQueue_resources_absent_mark(LexerForC_TokenQueue* me) 
{
    me->begin          = (struct LexerForC_Token_tag*)0;                           
    me->end            = (struct LexerForC_Token_tag*)0;
    me->read_iterator  = (struct LexerForC_Token_tag*)0; 
    me->write_iterator = (struct LexerForC_Token_tag*)0; 
    me->the_lexer      = (struct LexerForC_tag*)0; 
}

 bool
LexerForC_TokenQueue_resources_absent(LexerForC_TokenQueue* me) 
{
    return    me->begin          == (struct LexerForC_Token_tag*)0                           
           && me->end            == (struct LexerForC_Token_tag*)0
           && me->read_iterator  == (struct LexerForC_Token_tag*)0 
           && me->write_iterator == (struct LexerForC_Token_tag*)0
           && me->the_lexer      == (struct LexerForC_tag*)0;
}

 void
LexerForC_TokenQueue_destruct(LexerForC_TokenQueue* me)
{
    struct LexerForC_Token_tag* iterator = 0x0;
    /* Call explicit destructors for all tokens in array                      */
    for(iterator = me->begin; iterator != me->end; ++iterator) {
        LexerForC_Token_destruct(iterator);
    }

    quex_MemoryManager_free((void*)&me->begin[0],
                               E_MemoryObjectType_TOKEN_ARRAY);

    /* The memory chunk for the token queue itself is located inside the
     * analyzer object. Thus, no explicit free is necessary. In case of user
     * managed token queue memory the user takes care of the deletion.        */
    LexerForC_TokenQueue_resources_absent_mark(me);
}

 void   
LexerForC_TokenQueue_remainder_get(LexerForC_TokenQueue* me,
                                    struct LexerForC_Token_tag**      begin,
                                    struct LexerForC_Token_tag**      end)
{
    *begin = me->read_iterator;
    *end   = me->write_iterator;
    LexerForC_TokenQueue_reset(me);
}

 void 
LexerForC_TokenQueue_memory_get(LexerForC_TokenQueue* me,
                                 struct LexerForC_Token_tag**      memory,
                                 size_t*                n)
{
    *memory = me->begin;
    *n      = (size_t)(me->end - me->begin);
}

 bool 
LexerForC_TokenQueue_is_full(LexerForC_TokenQueue* me) 
{ return me->write_iterator >= me->end; }

 bool 
LexerForC_TokenQueue_is_empty(LexerForC_TokenQueue* me)
{ return me->read_iterator == me->write_iterator; }

 void             
LexerForC_TokenQueue_push(LexerForC_TokenQueue* me,
                           LexerForC_token_id_t     Id)
/* Push a token and set only its token identifier.                           */
{

    if( QUEX_TOKEN_ID_IS_REPEATABLE(Id) ) {
        me->write_iterator->number = 1;
    }

    LexerForC_TokenQueue_push_core(me, Id);
}

 void             
LexerForC_TokenQueue_push_core(LexerForC_TokenQueue* me,
                                LexerForC_token_id_t     Id)
{
    if( LexerForC_TokenQueue_is_full(me) ) {
        me->the_lexer->error_code = E_Error_Token_QueueOverflow;
        return;
    }
    LexerForC_TokenQueue_assert_before_sending(me);  

       me->write_iterator->line_n   = me->the_lexer->counter._line_number_at_begin;
     me->write_iterator->column_n = me->the_lexer->counter._column_number_at_begin;

    me->write_iterator->id = Id;              
    ++(me->write_iterator);       
}


 void             
LexerForC_TokenQueue_push_text(LexerForC_TokenQueue* me,
                                LexerForC_token_id_t     Id,
                                LexerForC_lexatom_t*     BeginP,
                                LexerForC_lexatom_t*     EndP)
/* Push a token and set its 'text' member.                                    */
{
    LexerForC_TokenQueue_assert_before_sending(me);
    LexerForC_Token_take_text(me->write_iterator, BeginP, EndP);
    LexerForC_TokenQueue_push(me, Id);
}





 void             
LexerForC_TokenQueue_push_repeated(LexerForC_TokenQueue* me,
                                    LexerForC_token_id_t     Id,
                                    size_t                 RepetitionN)
/* Push a repeated token by 'RepetitionN' times. This is only addmissible for
 * TokenId-s specified in the 'repeated_token' section of the '.qx' file.     */
{
    LexerForC_TokenQueue_assert_before_sending(me);  
    __quex_assert(RepetitionN != 0);        
    __quex_assert(QUEX_TOKEN_ID_IS_REPEATABLE(Id));

    me->write_iterator->number = RepetitionN;
    LexerForC_TokenQueue_push_core(me, Id);
}


 struct LexerForC_Token_tag* 
LexerForC_TokenQueue_pop(LexerForC_TokenQueue* me)
{
    __quex_assert(LexerForC_TokenQueue_begin(me) != 0x0);

    if( LexerForC_TokenQueue_is_empty(me) ) {        
        return (struct LexerForC_Token_tag*)0;
    }
    else if( QUEX_TOKEN_ID_IS_REPEATABLE(me->read_iterator->id) ) {
        if( me->read_iterator->number > 1 ) { 
            me->read_iterator->number -= 1;
            if( me->read_iterator->number != 0 ) {
                return me->read_iterator;  
            }
        }
    }
    /* Tokens are in queue --> take next token from queue                    */ 
    return me->read_iterator++;
}
#undef QUEX_TOKEN_ID_IS_REPEATABLE




 struct LexerForC_Token_tag* LexerForC_TokenQueue_begin(LexerForC_TokenQueue* me)
{ return me->begin; }

 struct LexerForC_Token_tag* LexerForC_TokenQueue_back(LexerForC_TokenQueue* me)
{ return me->end - 1; }

 struct LexerForC_Token_tag* LexerForC_TokenQueue_last_token(LexerForC_TokenQueue* me)
{ return me->write_iterator == me->begin ? (struct LexerForC_Token_tag*)0 : &me->write_iterator[-1]; }

 size_t LexerForC_TokenQueue_available_n(LexerForC_TokenQueue* me) 
{ return (size_t)(me->end - me->write_iterator); }

 void
LexerForC_TokenQueue_set_token_TERMINATION(LexerForC_TokenQueue* me) 
/* Reset entire token queue and set the token 'TERMINATION'. This should
 * only be called in case of a detected error.                                */
{
    LexerForC_TokenQueue_reset(me);

    LexerForC_TokenQueue_push_text(me, QUEX_TKN_TERMINATION, 
                                    (LexerForC_lexatom_t*)0, (LexerForC_lexatom_t*)0);


}

 bool             
LexerForC_TokenQueue_assert_before_sending(LexerForC_TokenQueue* me)
{                                                                              
    if( ! LexerForC_TokenQueue_assert_after_sending(me) ) {
        return false;
    } 
    /* End of token queue has not been reached.                       */          
    __quex_assert((me)->write_iterator != (me)->end);                             
    /* No token sending after 'TERMINATION'.                          */          
    __quex_assert(   (me)->write_iterator         == (me)->begin                  
                  || (me)->write_iterator[-1].id !=  QUEX_TKN_TERMINATION ); 
    return true;
} 

 bool             
LexerForC_TokenQueue_assert_after_sending(LexerForC_TokenQueue* me)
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



#endif /* QUEX_INCLUDE_GUARD_LexerForC__TOKEN__TOKEN_QUEUE_I */
