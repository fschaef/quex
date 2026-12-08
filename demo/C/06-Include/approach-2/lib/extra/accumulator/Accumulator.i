/* -*- C++ -*- vim:set syntax=cpp:
 *
 * (C) 2005-2009 Frank-Rene Schaefer                                        */
#ifndef QUEX_INCLUDE_GUARD_Easy__EXTRA__ACCUMULATOR__ACCUMULATOR_I
#define QUEX_INCLUDE_GUARD_Easy__EXTRA__ACCUMULATOR__ACCUMULATOR_I

#include "approach-2/lib/definitions"
#include "approach-2/lib/extra/accumulator/Accumulator"
#include "approach-2/lib/quex/MemoryManager"



 void
Easy_Accumulator_destruct(Easy_Accumulator* me);
                      
 bool      
Easy_Accumulator__extend(Easy_Accumulator* me, size_t MinAddSize);
                      
 void      
Easy_Accumulator_print_this(Easy_Accumulator* me);
                      
 bool
Easy_Accumulator__flush(Easy_Accumulator*   me,
                              const Easy_token_id_t  TokenID);
                      
 bool
Easy_Accumulator__memory_resources_allocate(Easy_Accumulator*   me);

 bool      
Easy_Accumulator_construct(Easy_Accumulator*   me, 
                                 struct Easy_tag*       lexer)
{
    me->the_lexer = lexer;

    if( ! Easy_Accumulator__memory_resources_allocate(me) ) {
        Easy_Accumulator_resources_absent_mark(me);
        return false;
    }
        
       me->_begin_line   = 0;
     me->_begin_column = 0;


    me->destruct      = Easy_Accumulator_destruct;
    me->clear         = Easy_Accumulator__clear;
    me->add           = Easy_Accumulator__add;
    me->add_character = Easy_Accumulator__add_character;
    me->extend        = Easy_Accumulator__extend;
    me->flush         = Easy_Accumulator__flush;
    me->print_this    = Easy_Accumulator_print_this;


    return true;
}


 void
Easy_Accumulator_destruct(Easy_Accumulator* me)
{
    if( me->text.begin ) {
        quex_MemoryManager_free((void*)me->text.begin,
                                   E_MemoryObjectType_TEXT);
    }
    Easy_Accumulator_resources_absent_mark(me);
}

 void
Easy_Accumulator_resources_absent_mark(Easy_Accumulator* me)
{
    me->the_lexer       = 0x0;
    me->text.begin      = 0x0;
    me->text.end        = 0x0;
    me->text.memory_end = 0x0;
}

 bool
Easy_Accumulator_resources_absent(Easy_Accumulator* me)
{
    return    me->the_lexer == 0x0 && me->text.begin      == 0x0 
           && me->text.end  == 0x0 && me->text.memory_end == 0x0;
}


 bool
Easy_Accumulator__memory_resources_allocate(Easy_Accumulator*   me) 
{
    Easy_lexatom_t* chunk = (Easy_lexatom_t*)0;

    if( QUEX_Easy_SETTING_ACCUMULATOR_INITIAL_SIZE ) {
        chunk = (Easy_lexatom_t*)
                quex_MemoryManager_allocate(
                           QUEX_Easy_SETTING_ACCUMULATOR_INITIAL_SIZE * sizeof(Easy_lexatom_t),
                           E_MemoryObjectType_TEXT);
        if( ! chunk ) return false;
    }
    me->text.begin      = chunk;
    me->text.end        = me->text.begin;
    me->text.memory_end = &me->text.begin[QUEX_Easy_SETTING_ACCUMULATOR_INITIAL_SIZE];
    return true;
}

 bool
Easy_Accumulator__extend(Easy_Accumulator* me, size_t MinAddSize)
{
    const size_t  OldContentSize = (size_t)(me->text.end - me->text.begin);
    const size_t  Size    = (size_t)(me->text.memory_end - me->text.begin);
    const size_t  AddSize = (size_t)((float)Size * (float)QUEX_Easy_SETTING_ACCUMULATOR_GRANULARITY_FACTOR);
    const size_t  NewSize = Size + (AddSize < MinAddSize ? MinAddSize : AddSize);

    Easy_lexatom_t*  chunk = \
          (Easy_lexatom_t*)
          quex_MemoryManager_allocate(NewSize*sizeof(Easy_lexatom_t),
                                         E_MemoryObjectType_TEXT);

    if( chunk == 0x0 ) return false;

    __quex_assert(me->text.end >= me->text.begin);
    __quex_assert(me->text.memory_end >= me->text.begin);

    memcpy(chunk, me->text.begin, sizeof(Easy_lexatom_t) * Size);

    quex_MemoryManager_free((void*)me->text.begin, E_MemoryObjectType_TEXT);

    me->text.begin      = chunk;
    me->text.end        = chunk + OldContentSize;
    me->text.memory_end = chunk + NewSize;
    return true;
}

 void
Easy_Accumulator__clear(Easy_Accumulator* me)
{
    me->text.end = me->text.begin;
}

 void 
Easy_Accumulator__add(Easy_Accumulator* me,
                           const Easy_lexatom_t* Begin, const Easy_lexatom_t* End)
{ 
    const size_t L = (size_t)(End - Begin);
    __quex_assert(End > Begin);

    /* If it is the first string to be appended, the store the location */
    if( me->text.begin == me->text.end ) {
           me->_begin_line   = me->the_lexer->counter._line_number_at_begin;
         me->_begin_column = me->the_lexer->counter._column_number_at_begin;
    }

    /* Ensure, that there is one more cell between end and .memory_end to store
     * the terminating zero for flushing or printing.                           */
    if( me->text.memory_end <= me->text.end + L ) {
        /* L + 1 we need space for the string + the terminating zero */
        if( Easy_Accumulator__extend(me, L + 1) == false ) {
            if( me->the_lexer ) {
                Easy_MF_error_code_set_if_first(me->the_lexer, 
                                                      E_Error_Accumulator_OutOfMemory);
                return;
            }
        }
    }

    memcpy(me->text.end, Begin, L * sizeof(Easy_lexatom_t));
    me->text.end += L;
}


 void 
Easy_Accumulator__add_character(Easy_Accumulator*     me,
                                      const Easy_lexatom_t  Character)
{ 
    /* If it is the first string to be appended, the store the location */
    if( me->text.begin == me->text.end ) {
           me->_begin_line   = me->the_lexer->counter._line_number_at_begin;
         me->_begin_column = me->the_lexer->counter._column_number_at_begin;
    }

    /* Ensure, that there is one more cell between end and .memory_end to store
     * the terminating zero for flushing or printing.                           */
    if( me->text.memory_end <= me->text.end + 1 ) {
        /* 1 + 1 we need space for the character + the terminating zero */
        if( Easy_Accumulator__extend(me, 2) == false ) {
            if( me->the_lexer ) {
                Easy_MF_error_code_set_if_first(me->the_lexer, 
                                                      E_Error_Accumulator_OutOfMemory);
                return;
            }
        }
    }

    *(me->text.end) = Character;
    ++(me->text.end);
}

 bool
Easy_Accumulator__flush(Easy_Accumulator*   me,
                              const Easy_token_id_t  TokenID)
{
    Easy_lexatom_t* begin_p;
    Easy_lexatom_t* end_p;

    if( Easy_TokenQueue_is_full(&me->the_lexer->_token_queue) ) {
        Easy_MF_error_code_set_if_first(me->the_lexer, 
                                              E_Error_Token_QueueOverflow);
        return false;
    }

    /* All functions must ensure: there is one cell to store terminating zero.*/  
    __quex_assert(me->text.end < me->text.memory_end);   

    if( me->text.begin == me->text.end ) {               
        begin_p = &Easy_LexemeNull;
        end_p   = &Easy_LexemeNull;             /* -> terminating zero. */
    }
    else {
        begin_p  = me->text.begin;
        end_p    = me->text.end;
        end_p[0] = (Easy_lexatom_t)0;              /* -> terminating zero. */
    }                                                                              
    /* 'end_p' points *to* terminating zero, *not* behind it.                 */

    /* If no text is to be flushed, behave the same as self_send              */             
    /* That is: self_token_set_id(ID);                                        */             
    /*          QUEX_TOKEN_POLICY_PREPARE_NEXT();                             */             
    /*          BUT: We clear the text of the otherwise void token.           */             
    Easy_TokenQueue_push_text(&me->the_lexer->_token_queue, TokenID, begin_p, end_p);
    Easy_Accumulator__clear(me);                       

    return true;
}

 void  
Easy_Accumulator_print_this(Easy_Accumulator* me)
{
    /* All functions must ensure that there is one cell left to store the terminating zero. */


    QUEX_DEBUG_PRINT("  accumulator: ");
    if( ! me->text.end || ! me->text.begin ) {
        QUEX_DEBUG_PRINT("<uninitialized>\n");
    }
    else {
        __quex_assert(me->text.end < me->text.memory_end);
        *(me->text.end) = (Easy_lexatom_t)0; /* see above '__quex_assert()' */
        QUEX_DEBUG_PRINT1("'%s'\n", (const char*)me->text.begin);
    }
}





#endif /* QUEX_INCLUDE_GUARD_EXTRA__ACCUMULATOR__ACCUMULATOR_I */
