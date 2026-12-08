/* -*- C++ -*- vim:set syntax=cpp:
 *
 * (C) 2005-2009 Frank-Rene Schaefer                                        */
#ifndef QUEX_INCLUDE_GUARD_Simple__EXTRA__ACCUMULATOR__ACCUMULATOR_I
#define QUEX_INCLUDE_GUARD_Simple__EXTRA__ACCUMULATOR__ACCUMULATOR_I

#include "Simple/lib/definitions"
#include "Simple/lib/extra/accumulator/Accumulator"
#include "Simple/lib/quex/MemoryManager"



inline void
Simple_Accumulator_destruct(Simple_Accumulator* me);
                      
inline bool      
Simple_Accumulator__extend(Simple_Accumulator* me, size_t MinAddSize);
                      
inline void      
Simple_Accumulator_print_this(Simple_Accumulator* me);
                      
inline bool
Simple_Accumulator__flush(Simple_Accumulator*   me,
                              const Simple_token_id_t  TokenID);
                      
inline bool
Simple_Accumulator__memory_resources_allocate(Simple_Accumulator*   me);

inline bool      
Simple_Accumulator_construct(Simple_Accumulator*   me, 
                                 Simple*       lexer)
{
    me->the_lexer = lexer;

    if( ! Simple_Accumulator__memory_resources_allocate(me) ) {
        Simple_Accumulator_resources_absent_mark(me);
        return false;
    }
        
       me->_begin_line   = 0;
     me->_begin_column = 0;



    return true;
}


inline void
Simple_Accumulator_destruct(Simple_Accumulator* me)
{
    if( me->text.begin ) {
        quex::MemoryManager_free((void*)me->text.begin,
                                   E_MemoryObjectType_TEXT);
    }
    Simple_Accumulator_resources_absent_mark(me);
}

inline void
Simple_Accumulator_resources_absent_mark(Simple_Accumulator* me)
{
    me->the_lexer       = 0x0;
    me->text.begin      = 0x0;
    me->text.end        = 0x0;
    me->text.memory_end = 0x0;
}

inline bool
Simple_Accumulator_resources_absent(Simple_Accumulator* me)
{
    return    me->the_lexer == 0x0 && me->text.begin      == 0x0 
           && me->text.end  == 0x0 && me->text.memory_end == 0x0;
}


inline bool
Simple_Accumulator__memory_resources_allocate(Simple_Accumulator*   me) 
{
    Simple_lexatom_t* chunk = (Simple_lexatom_t*)0;

    if( QUEX_Simple_SETTING_ACCUMULATOR_INITIAL_SIZE ) {
        chunk = (Simple_lexatom_t*)
                quex::MemoryManager_allocate(
                           QUEX_Simple_SETTING_ACCUMULATOR_INITIAL_SIZE * sizeof(Simple_lexatom_t),
                           E_MemoryObjectType_TEXT);
        if( ! chunk ) return false;
    }
    me->text.begin      = chunk;
    me->text.end        = me->text.begin;
    me->text.memory_end = &me->text.begin[QUEX_Simple_SETTING_ACCUMULATOR_INITIAL_SIZE];
    return true;
}

inline bool
Simple_Accumulator__extend(Simple_Accumulator* me, size_t MinAddSize)
{
    const size_t  OldContentSize = (size_t)(me->text.end - me->text.begin);
    const size_t  Size    = (size_t)(me->text.memory_end - me->text.begin);
    const size_t  AddSize = (size_t)((float)Size * (float)QUEX_Simple_SETTING_ACCUMULATOR_GRANULARITY_FACTOR);
    const size_t  NewSize = Size + (AddSize < MinAddSize ? MinAddSize : AddSize);

    Simple_lexatom_t*  chunk = \
          (Simple_lexatom_t*)
          quex::MemoryManager_allocate(NewSize*sizeof(Simple_lexatom_t),
                                         E_MemoryObjectType_TEXT);

    if( chunk == 0x0 ) return false;

    __quex_assert(me->text.end >= me->text.begin);
    __quex_assert(me->text.memory_end >= me->text.begin);

    std::memcpy(chunk, me->text.begin, sizeof(Simple_lexatom_t) * Size);

    quex::MemoryManager_free((void*)me->text.begin, E_MemoryObjectType_TEXT);

    me->text.begin      = chunk;
    me->text.end        = chunk + OldContentSize;
    me->text.memory_end = chunk + NewSize;
    return true;
}

inline void
Simple_Accumulator__clear(Simple_Accumulator* me)
{
    me->text.end = me->text.begin;
}

inline void 
Simple_Accumulator__add(Simple_Accumulator* me,
                           const Simple_lexatom_t* Begin, const Simple_lexatom_t* End)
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
        if( Simple_Accumulator__extend(me, L + 1) == false ) {
            if( me->the_lexer ) {
                Simple_MF_error_code_set_if_first(me->the_lexer, 
                                                      E_Error_Accumulator_OutOfMemory);
                return;
            }
        }
    }

    std::memcpy(me->text.end, Begin, L * sizeof(Simple_lexatom_t));
    me->text.end += L;
}


inline void 
Simple_Accumulator__add_character(Simple_Accumulator*     me,
                                      const Simple_lexatom_t  Character)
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
        if( Simple_Accumulator__extend(me, 2) == false ) {
            if( me->the_lexer ) {
                Simple_MF_error_code_set_if_first(me->the_lexer, 
                                                      E_Error_Accumulator_OutOfMemory);
                return;
            }
        }
    }

    *(me->text.end) = Character;
    ++(me->text.end);
}

inline bool
Simple_Accumulator__flush(Simple_Accumulator*   me,
                              const Simple_token_id_t  TokenID)
{
    Simple_lexatom_t* begin_p;
    Simple_lexatom_t* end_p;

    if( Simple_TokenQueue_is_full(&me->the_lexer->_token_queue) ) {
        Simple_MF_error_code_set_if_first(me->the_lexer, 
                                              E_Error_Token_QueueOverflow);
        return false;
    }

    /* All functions must ensure: there is one cell to store terminating zero.*/  
    __quex_assert(me->text.end < me->text.memory_end);   

    if( me->text.begin == me->text.end ) {               
        begin_p = &Simple_LexemeNull;
        end_p   = &Simple_LexemeNull;             /* -> terminating zero. */
    }
    else {
        begin_p  = me->text.begin;
        end_p    = me->text.end;
        end_p[0] = (Simple_lexatom_t)0;              /* -> terminating zero. */
    }                                                                              
    /* 'end_p' points *to* terminating zero, *not* behind it.                 */

    /* If no text is to be flushed, behave the same as self_send              */             
    /* That is: self_token_set_id(ID);                                        */             
    /*          QUEX_TOKEN_POLICY_PREPARE_NEXT();                             */             
    /*          BUT: We clear the text of the otherwise void token.           */             
    Simple_TokenQueue_push_text(&me->the_lexer->_token_queue, TokenID, begin_p, end_p);
    Simple_Accumulator__clear(me);                       

    return true;
}

inline void  
Simple_Accumulator_print_this(Simple_Accumulator* me)
{
    /* All functions must ensure that there is one cell left to store the terminating zero. */


    QUEX_DEBUG_PRINT("  accumulator: ");
    if( ! me->text.end || ! me->text.begin ) {
        QUEX_DEBUG_PRINT("<uninitialized>\n");
    }
    else {
        __quex_assert(me->text.end < me->text.memory_end);
        *(me->text.end) = (Simple_lexatom_t)0; /* see above '__quex_assert()' */
        QUEX_DEBUG_PRINT1("'%s'\n", (const char*)me->text.begin);
    }
}


inline 
Simple_Accumulator::Simple_Accumulator()
{ /* C/C++ Compability: Constructors/Destructors do nothing. */ }
                      
inline 
Simple_Accumulator::~Simple_Accumulator()
{ /* C/C++ Compability: Constructors/Destructors do nothing. */ }
                      
inline void      
Simple_Accumulator::clear()
{ Simple_Accumulator__clear(this); }
                      
inline void      
Simple_Accumulator::add(const Simple_lexatom_t* Begin, 
                            const Simple_lexatom_t* End)
{ Simple_Accumulator__add(this, Begin, End); }
                      
inline void      
Simple_Accumulator::add_character(const Simple_lexatom_t  Lexatom)
{ Simple_Accumulator__add_character(this, Lexatom); }
                      
inline bool      
Simple_Accumulator::extend(size_t MinAddSize)
{ return Simple_Accumulator__extend(this, MinAddSize); }

inline bool      
Simple_Accumulator::flush(const Simple_token_id_t TokenID)
{ return Simple_Accumulator__flush(this, TokenID); }
                      
inline void      
Simple_Accumulator::print_this()
{ Simple_Accumulator_print_this(this); }




#endif /* QUEX_INCLUDE_GUARD_EXTRA__ACCUMULATOR__ACCUMULATOR_I */
