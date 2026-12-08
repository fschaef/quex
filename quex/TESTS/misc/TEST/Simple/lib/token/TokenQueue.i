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
#ifndef QUEX_INCLUDE_GUARD_Simple__TOKEN__TOKEN_QUEUE_I
#define QUEX_INCLUDE_GUARD_Simple__TOKEN__TOKEN_QUEUE_I

#include "Simple/lib/definitions"
#include "Simple/lib/quex/asserts"
#include "Simple/lib/quex/MemoryManager"

/* NOTE: struct Simple_Token_tag must be defined at this place!                       */

#include "Simple/lib/token/TokenQueue"




#define QUEX_TOKEN_ID_IS_REPEATABLE(ID) NULL == "repeated token sending, but no token ids specified as '\repeatable'"



 void             
Simple_TokenQueue_push_core(Simple_TokenQueue* me, Simple_token_id_t Id);

 bool
Simple_TokenQueue_construct(Simple_TokenQueue* me, 
                                struct Simple_tag*    lexer,
                                const size_t           N)
/* me:     The token queue.
 * Memory: Pointer to memory of token queue, 0x0 --> no initial memory.
 * N:      Number of token objects that the array can carry.                  */
{
    struct Simple_Token_tag*   iterator   = 0x0;
    struct Simple_Token_tag*   memory     = (struct Simple_Token_tag*)quex_MemoryManager_allocate(
                                             N * sizeof(struct Simple_Token_tag),
                                             E_MemoryObjectType_TOKEN_ARRAY);
    struct Simple_Token_tag*   memory_end = &memory[N];

    if( ! memory ) {
        Simple_TokenQueue_resources_absent_mark(me);
        return false;
    }

    __quex_assert(memory != 0x0);

    /* Call placement new (plain constructor) for all tokens in chunk.        */
    for(iterator = memory; iterator != memory_end; ++iterator) {
        Simple_Token_construct(iterator);
    }
    Simple_TokenQueue_init(me, memory, memory_end); 
    me->the_lexer = lexer;
    return true;
}

 void
Simple_TokenQueue_reset(Simple_TokenQueue* me) 
{                                                    
    me->read_iterator  = (struct Simple_Token_tag*)me->begin; 
    me->write_iterator = (struct Simple_Token_tag*)me->begin; 
}

 void
Simple_TokenQueue_init(Simple_TokenQueue* me, 
                           struct Simple_Token_tag*       Memory, 
                           struct Simple_Token_tag*       MemoryEnd) 
{
    me->begin = Memory;                           
    me->end   = MemoryEnd;                        
    Simple_TokenQueue_reset(me);                                
}

 void
Simple_TokenQueue_resources_absent_mark(Simple_TokenQueue* me) 
{
    me->begin          = (struct Simple_Token_tag*)0;                           
    me->end            = (struct Simple_Token_tag*)0;
    me->read_iterator  = (struct Simple_Token_tag*)0; 
    me->write_iterator = (struct Simple_Token_tag*)0; 
    me->the_lexer      = (struct Simple_tag*)0; 
}

 bool
Simple_TokenQueue_resources_absent(Simple_TokenQueue* me) 
{
    return    me->begin          == (struct Simple_Token_tag*)0                           
           && me->end            == (struct Simple_Token_tag*)0
           && me->read_iterator  == (struct Simple_Token_tag*)0 
           && me->write_iterator == (struct Simple_Token_tag*)0
           && me->the_lexer      == (struct Simple_tag*)0;
}

 void
Simple_TokenQueue_destruct(Simple_TokenQueue* me)
{
    struct Simple_Token_tag* iterator = 0x0;
    /* Call explicit destructors for all tokens in array                      */
    for(iterator = me->begin; iterator != me->end; ++iterator) {
        Simple_Token_destruct(iterator);
    }

    quex_MemoryManager_free((void*)&me->begin[0],
                               E_MemoryObjectType_TOKEN_ARRAY);

    /* The memory chunk for the token queue itself is located inside the
     * analyzer object. Thus, no explicit free is necessary. In case of user
     * managed token queue memory the user takes care of the deletion.        */
    Simple_TokenQueue_resources_absent_mark(me);
}

 void   
Simple_TokenQueue_remainder_get(Simple_TokenQueue* me,
                                    struct Simple_Token_tag**      begin,
                                    struct Simple_Token_tag**      end)
{
    *begin = me->read_iterator;
    *end   = me->write_iterator;
    Simple_TokenQueue_reset(me);
}

 void 
Simple_TokenQueue_memory_get(Simple_TokenQueue* me,
                                 struct Simple_Token_tag**      memory,
                                 size_t*                n)
{
    *memory = me->begin;
    *n      = (size_t)(me->end - me->begin);
}

 bool 
Simple_TokenQueue_is_full(Simple_TokenQueue* me) 
{ return me->write_iterator >= me->end; }

 bool 
Simple_TokenQueue_is_empty(Simple_TokenQueue* me)
{ return me->read_iterator == me->write_iterator; }

 void             
Simple_TokenQueue_push(Simple_TokenQueue* me,
                           Simple_token_id_t     Id)
/* Push a token and set only its token identifier.                           */
{

    if( QUEX_TOKEN_ID_IS_REPEATABLE(Id) ) {
        me->write_iterator->number = 1;
    }

    Simple_TokenQueue_push_core(me, Id);
}

 void             
Simple_TokenQueue_push_core(Simple_TokenQueue* me,
                                Simple_token_id_t     Id)
{
    if( Simple_TokenQueue_is_full(me) ) {
        me->the_lexer->error_code = E_Error_Token_QueueOverflow;
        return;
    }
    Simple_TokenQueue_assert_before_sending(me);  

       me->write_iterator->line_n   = me->the_lexer->counter._line_number_at_begin;
     me->write_iterator->column_n = me->the_lexer->counter._column_number_at_begin;

    me->write_iterator->id = Id;              
    ++(me->write_iterator);       
}


 void             
Simple_TokenQueue_push_text(Simple_TokenQueue* me,
                                Simple_token_id_t     Id,
                                Simple_lexatom_t*     BeginP,
                                Simple_lexatom_t*     EndP)
/* Push a token and set its 'text' member.                                    */
{
    Simple_TokenQueue_assert_before_sending(me);
    Simple_Token_take_text(me->write_iterator, BeginP, EndP);
    Simple_TokenQueue_push(me, Id);
}





 void             
Simple_TokenQueue_push_repeated(Simple_TokenQueue* me,
                                    Simple_token_id_t     Id,
                                    size_t                 RepetitionN)
/* Push a repeated token by 'RepetitionN' times. This is only addmissible for
 * TokenId-s specified in the 'repeated_token' section of the '.qx' file.     */
{
    Simple_TokenQueue_assert_before_sending(me);  
    __quex_assert(RepetitionN != 0);        
    __quex_assert(QUEX_TOKEN_ID_IS_REPEATABLE(Id));

    me->write_iterator->number = RepetitionN;
    Simple_TokenQueue_push_core(me, Id);
}


 struct Simple_Token_tag* 
Simple_TokenQueue_pop(Simple_TokenQueue* me)
{
    __quex_assert(Simple_TokenQueue_begin(me) != 0x0);

    if( Simple_TokenQueue_is_empty(me) ) {        
        return (struct Simple_Token_tag*)0;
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




 struct Simple_Token_tag* Simple_TokenQueue_begin(Simple_TokenQueue* me)
{ return me->begin; }

 struct Simple_Token_tag* Simple_TokenQueue_back(Simple_TokenQueue* me)
{ return me->end - 1; }

 struct Simple_Token_tag* Simple_TokenQueue_last_token(Simple_TokenQueue* me)
{ return me->write_iterator == me->begin ? (struct Simple_Token_tag*)0 : &me->write_iterator[-1]; }

 size_t Simple_TokenQueue_available_n(Simple_TokenQueue* me) 
{ return (size_t)(me->end - me->write_iterator); }

 void
Simple_TokenQueue_set_token_TERMINATION(Simple_TokenQueue* me) 
/* Reset entire token queue and set the token 'TERMINATION'. This should
 * only be called in case of a detected error.                                */
{
    Simple_TokenQueue_reset(me);

    Simple_TokenQueue_push_text(me, QUEX_TKN_TERMINATION, 
                                    (Simple_lexatom_t*)0, (Simple_lexatom_t*)0);


}

 bool             
Simple_TokenQueue_assert_before_sending(Simple_TokenQueue* me)
{                                                                              
    if( ! Simple_TokenQueue_assert_after_sending(me) ) {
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
Simple_TokenQueue_assert_after_sending(Simple_TokenQueue* me)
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



#endif /* QUEX_INCLUDE_GUARD_Simple__TOKEN__TOKEN_QUEUE_I */
