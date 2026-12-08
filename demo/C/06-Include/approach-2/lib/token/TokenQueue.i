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
#ifndef QUEX_INCLUDE_GUARD_Easy__TOKEN__TOKEN_QUEUE_I
#define QUEX_INCLUDE_GUARD_Easy__TOKEN__TOKEN_QUEUE_I

#include "approach-2/lib/definitions"
#include "approach-2/lib/quex/asserts"
#include "approach-2/lib/quex/MemoryManager"

/* NOTE: struct Easy_Token_tag must be defined at this place!                       */

#include "approach-2/lib/token/TokenQueue"




#define QUEX_TOKEN_ID_IS_REPEATABLE(ID) NULL == "repeated token sending, but no token ids specified as '\repeatable'"



 void             
Easy_TokenQueue_push_core(Easy_TokenQueue* me, Easy_token_id_t Id);

 bool
Easy_TokenQueue_construct(Easy_TokenQueue* me, 
                                struct Easy_tag*    lexer,
                                const size_t           N)
/* me:     The token queue.
 * Memory: Pointer to memory of token queue, 0x0 --> no initial memory.
 * N:      Number of token objects that the array can carry.                  */
{
    struct Easy_Token_tag*   iterator   = 0x0;
    struct Easy_Token_tag*   memory     = (struct Easy_Token_tag*)quex_MemoryManager_allocate(
                                             N * sizeof(struct Easy_Token_tag),
                                             E_MemoryObjectType_TOKEN_ARRAY);
    struct Easy_Token_tag*   memory_end = &memory[N];

    if( ! memory ) {
        Easy_TokenQueue_resources_absent_mark(me);
        return false;
    }

    __quex_assert(memory != 0x0);

    /* Call placement new (plain constructor) for all tokens in chunk.        */
    for(iterator = memory; iterator != memory_end; ++iterator) {
        Easy_Token_construct(iterator);
    }
    Easy_TokenQueue_init(me, memory, memory_end); 
    me->the_lexer = lexer;
    return true;
}

 void
Easy_TokenQueue_reset(Easy_TokenQueue* me) 
{                                                    
    me->read_iterator  = (struct Easy_Token_tag*)me->begin; 
    me->write_iterator = (struct Easy_Token_tag*)me->begin; 
}

 void
Easy_TokenQueue_init(Easy_TokenQueue* me, 
                           struct Easy_Token_tag*       Memory, 
                           struct Easy_Token_tag*       MemoryEnd) 
{
    me->begin = Memory;                           
    me->end   = MemoryEnd;                        
    Easy_TokenQueue_reset(me);                                
}

 void
Easy_TokenQueue_resources_absent_mark(Easy_TokenQueue* me) 
{
    me->begin          = (struct Easy_Token_tag*)0;                           
    me->end            = (struct Easy_Token_tag*)0;
    me->read_iterator  = (struct Easy_Token_tag*)0; 
    me->write_iterator = (struct Easy_Token_tag*)0; 
    me->the_lexer      = (struct Easy_tag*)0; 
}

 bool
Easy_TokenQueue_resources_absent(Easy_TokenQueue* me) 
{
    return    me->begin          == (struct Easy_Token_tag*)0                           
           && me->end            == (struct Easy_Token_tag*)0
           && me->read_iterator  == (struct Easy_Token_tag*)0 
           && me->write_iterator == (struct Easy_Token_tag*)0
           && me->the_lexer      == (struct Easy_tag*)0;
}

 void
Easy_TokenQueue_destruct(Easy_TokenQueue* me)
{
    struct Easy_Token_tag* iterator = 0x0;
    /* Call explicit destructors for all tokens in array                      */
    for(iterator = me->begin; iterator != me->end; ++iterator) {
        Easy_Token_destruct(iterator);
    }

    quex_MemoryManager_free((void*)&me->begin[0],
                               E_MemoryObjectType_TOKEN_ARRAY);

    /* The memory chunk for the token queue itself is located inside the
     * analyzer object. Thus, no explicit free is necessary. In case of user
     * managed token queue memory the user takes care of the deletion.        */
    Easy_TokenQueue_resources_absent_mark(me);
}

 void   
Easy_TokenQueue_remainder_get(Easy_TokenQueue* me,
                                    struct Easy_Token_tag**      begin,
                                    struct Easy_Token_tag**      end)
{
    *begin = me->read_iterator;
    *end   = me->write_iterator;
    Easy_TokenQueue_reset(me);
}

 void 
Easy_TokenQueue_memory_get(Easy_TokenQueue* me,
                                 struct Easy_Token_tag**      memory,
                                 size_t*                n)
{
    *memory = me->begin;
    *n      = (size_t)(me->end - me->begin);
}

 bool 
Easy_TokenQueue_is_full(Easy_TokenQueue* me) 
{ return me->write_iterator >= me->end; }

 bool 
Easy_TokenQueue_is_empty(Easy_TokenQueue* me)
{ return me->read_iterator == me->write_iterator; }

 void             
Easy_TokenQueue_push(Easy_TokenQueue* me,
                           Easy_token_id_t     Id)
/* Push a token and set only its token identifier.                           */
{

    if( QUEX_TOKEN_ID_IS_REPEATABLE(Id) ) {
        me->write_iterator->number = 1;
    }

    Easy_TokenQueue_push_core(me, Id);
}

 void             
Easy_TokenQueue_push_core(Easy_TokenQueue* me,
                                Easy_token_id_t     Id)
{
    if( Easy_TokenQueue_is_full(me) ) {
        me->the_lexer->error_code = E_Error_Token_QueueOverflow;
        return;
    }
    Easy_TokenQueue_assert_before_sending(me);  

       me->write_iterator->line_n   = me->the_lexer->counter._line_number_at_begin;
     me->write_iterator->column_n = me->the_lexer->counter._column_number_at_begin;

    me->write_iterator->id = Id;              
    ++(me->write_iterator);       
}


 void             
Easy_TokenQueue_push_text(Easy_TokenQueue* me,
                                Easy_token_id_t     Id,
                                Easy_lexatom_t*     BeginP,
                                Easy_lexatom_t*     EndP)
/* Push a token and set its 'text' member.                                    */
{
    Easy_TokenQueue_assert_before_sending(me);
    Easy_Token_take_text(me->write_iterator, BeginP, EndP);
    Easy_TokenQueue_push(me, Id);
}





 void             
Easy_TokenQueue_push_repeated(Easy_TokenQueue* me,
                                    Easy_token_id_t     Id,
                                    size_t                 RepetitionN)
/* Push a repeated token by 'RepetitionN' times. This is only addmissible for
 * TokenId-s specified in the 'repeated_token' section of the '.qx' file.     */
{
    Easy_TokenQueue_assert_before_sending(me);  
    __quex_assert(RepetitionN != 0);        
    __quex_assert(QUEX_TOKEN_ID_IS_REPEATABLE(Id));

    me->write_iterator->number = RepetitionN;
    Easy_TokenQueue_push_core(me, Id);
}


 struct Easy_Token_tag* 
Easy_TokenQueue_pop(Easy_TokenQueue* me)
{
    __quex_assert(Easy_TokenQueue_begin(me) != 0x0);

    if( Easy_TokenQueue_is_empty(me) ) {        
        return (struct Easy_Token_tag*)0;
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




 struct Easy_Token_tag* Easy_TokenQueue_begin(Easy_TokenQueue* me)
{ return me->begin; }

 struct Easy_Token_tag* Easy_TokenQueue_back(Easy_TokenQueue* me)
{ return me->end - 1; }

 struct Easy_Token_tag* Easy_TokenQueue_last_token(Easy_TokenQueue* me)
{ return me->write_iterator == me->begin ? (struct Easy_Token_tag*)0 : &me->write_iterator[-1]; }

 size_t Easy_TokenQueue_available_n(Easy_TokenQueue* me) 
{ return (size_t)(me->end - me->write_iterator); }

 void
Easy_TokenQueue_set_token_TERMINATION(Easy_TokenQueue* me) 
/* Reset entire token queue and set the token 'TERMINATION'. This should
 * only be called in case of a detected error.                                */
{
    Easy_TokenQueue_reset(me);

    Easy_TokenQueue_push_text(me, QUEX_TKN_TERMINATION, 
                                    (Easy_lexatom_t*)0, (Easy_lexatom_t*)0);


}

 bool             
Easy_TokenQueue_assert_before_sending(Easy_TokenQueue* me)
{                                                                              
    if( ! Easy_TokenQueue_assert_after_sending(me) ) {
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
Easy_TokenQueue_assert_after_sending(Easy_TokenQueue* me)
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



#endif /* QUEX_INCLUDE_GUARD_Easy__TOKEN__TOKEN_QUEUE_I */
