/* -*- C++ -*- vim:set syntax=cpp:
 *
 * (C) 2005-2009 Frank-Rene Schaefer                                        */
#ifndef QUEX_INCLUDE_GUARD_LineNumberPragma__EXTRA__ACCUMULATOR__ACCUMULATOR_I
#define QUEX_INCLUDE_GUARD_LineNumberPragma__EXTRA__ACCUMULATOR__ACCUMULATOR_I

#include "LineNumberPragma/lib/definitions"
#include "LineNumberPragma/lib/extra/accumulator/Accumulator"
#include "LineNumberPragma/lib/quex/MemoryManager"



inline void
LineNumberPragma_Accumulator_destruct(LineNumberPragma_Accumulator* me);
                      
inline bool      
LineNumberPragma_Accumulator__extend(LineNumberPragma_Accumulator* me, size_t MinAddSize);
                      
inline void      
LineNumberPragma_Accumulator_print_this(LineNumberPragma_Accumulator* me);
                      
inline bool
LineNumberPragma_Accumulator__flush(LineNumberPragma_Accumulator*   me,
                              const LineNumberPragma_token_id_t  TokenID);
                      
inline bool
LineNumberPragma_Accumulator__memory_resources_allocate(LineNumberPragma_Accumulator*   me);

inline bool      
LineNumberPragma_Accumulator_construct(LineNumberPragma_Accumulator*   me, 
                                 LineNumberPragma*       lexer)
{
    me->the_lexer = lexer;

    if( ! LineNumberPragma_Accumulator__memory_resources_allocate(me) ) {
        LineNumberPragma_Accumulator_resources_absent_mark(me);
        return false;
    }
        
       me->_begin_line   = 0;
     me->_begin_column = 0;



    return true;
}


inline void
LineNumberPragma_Accumulator_destruct(LineNumberPragma_Accumulator* me)
{
    if( me->text.begin ) {
        quex::MemoryManager_free((void*)me->text.begin,
                                   E_MemoryObjectType_TEXT);
    }
    LineNumberPragma_Accumulator_resources_absent_mark(me);
}

inline void
LineNumberPragma_Accumulator_resources_absent_mark(LineNumberPragma_Accumulator* me)
{
    me->the_lexer       = 0x0;
    me->text.begin      = 0x0;
    me->text.end        = 0x0;
    me->text.memory_end = 0x0;
}

inline bool
LineNumberPragma_Accumulator_resources_absent(LineNumberPragma_Accumulator* me)
{
    return    me->the_lexer == 0x0 && me->text.begin      == 0x0 
           && me->text.end  == 0x0 && me->text.memory_end == 0x0;
}


inline bool
LineNumberPragma_Accumulator__memory_resources_allocate(LineNumberPragma_Accumulator*   me) 
{
    LineNumberPragma_lexatom_t* chunk = (LineNumberPragma_lexatom_t*)0;

    if( QUEX_LineNumberPragma_SETTING_ACCUMULATOR_INITIAL_SIZE ) {
        chunk = (LineNumberPragma_lexatom_t*)
                quex::MemoryManager_allocate(
                           QUEX_LineNumberPragma_SETTING_ACCUMULATOR_INITIAL_SIZE * sizeof(LineNumberPragma_lexatom_t),
                           E_MemoryObjectType_TEXT);
        if( ! chunk ) return false;
    }
    me->text.begin      = chunk;
    me->text.end        = me->text.begin;
    me->text.memory_end = &me->text.begin[QUEX_LineNumberPragma_SETTING_ACCUMULATOR_INITIAL_SIZE];
    return true;
}

inline bool
LineNumberPragma_Accumulator__extend(LineNumberPragma_Accumulator* me, size_t MinAddSize)
{
    const size_t  OldContentSize = (size_t)(me->text.end - me->text.begin);
    const size_t  Size    = (size_t)(me->text.memory_end - me->text.begin);
    const size_t  AddSize = (size_t)((float)Size * (float)QUEX_LineNumberPragma_SETTING_ACCUMULATOR_GRANULARITY_FACTOR);
    const size_t  NewSize = Size + (AddSize < MinAddSize ? MinAddSize : AddSize);

    LineNumberPragma_lexatom_t*  chunk = \
          (LineNumberPragma_lexatom_t*)
          quex::MemoryManager_allocate(NewSize*sizeof(LineNumberPragma_lexatom_t),
                                         E_MemoryObjectType_TEXT);

    if( chunk == 0x0 ) return false;

    __quex_assert(me->text.end >= me->text.begin);
    __quex_assert(me->text.memory_end >= me->text.begin);

    std::memcpy(chunk, me->text.begin, sizeof(LineNumberPragma_lexatom_t) * Size);

    quex::MemoryManager_free((void*)me->text.begin, E_MemoryObjectType_TEXT);

    me->text.begin      = chunk;
    me->text.end        = chunk + OldContentSize;
    me->text.memory_end = chunk + NewSize;
    return true;
}

inline void
LineNumberPragma_Accumulator__clear(LineNumberPragma_Accumulator* me)
{
    me->text.end = me->text.begin;
}

inline void 
LineNumberPragma_Accumulator__add(LineNumberPragma_Accumulator* me,
                           const LineNumberPragma_lexatom_t* Begin, const LineNumberPragma_lexatom_t* End)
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
        if( LineNumberPragma_Accumulator__extend(me, L + 1) == false ) {
            if( me->the_lexer ) {
                LineNumberPragma_MF_error_code_set_if_first(me->the_lexer, 
                                                      E_Error_Accumulator_OutOfMemory);
                return;
            }
        }
    }

    std::memcpy(me->text.end, Begin, L * sizeof(LineNumberPragma_lexatom_t));
    me->text.end += L;
}


inline void 
LineNumberPragma_Accumulator__add_character(LineNumberPragma_Accumulator*     me,
                                      const LineNumberPragma_lexatom_t  Character)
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
        if( LineNumberPragma_Accumulator__extend(me, 2) == false ) {
            if( me->the_lexer ) {
                LineNumberPragma_MF_error_code_set_if_first(me->the_lexer, 
                                                      E_Error_Accumulator_OutOfMemory);
                return;
            }
        }
    }

    *(me->text.end) = Character;
    ++(me->text.end);
}

inline bool
LineNumberPragma_Accumulator__flush(LineNumberPragma_Accumulator*   me,
                              const LineNumberPragma_token_id_t  TokenID)
{
    LineNumberPragma_lexatom_t* begin_p;
    LineNumberPragma_lexatom_t* end_p;

    if( LineNumberPragma_TokenQueue_is_full(&me->the_lexer->_token_queue) ) {
        LineNumberPragma_MF_error_code_set_if_first(me->the_lexer, 
                                              E_Error_Token_QueueOverflow);
        return false;
    }

    /* All functions must ensure: there is one cell to store terminating zero.*/  
    __quex_assert(me->text.end < me->text.memory_end);   

    if( me->text.begin == me->text.end ) {               
        begin_p = &LineNumberPragma_LexemeNull;
        end_p   = &LineNumberPragma_LexemeNull;             /* -> terminating zero. */
    }
    else {
        begin_p  = me->text.begin;
        end_p    = me->text.end;
        end_p[0] = (LineNumberPragma_lexatom_t)0;              /* -> terminating zero. */
    }                                                                              
    /* 'end_p' points *to* terminating zero, *not* behind it.                 */

    /* If no text is to be flushed, behave the same as self_send              */             
    /* That is: self_token_set_id(ID);                                        */             
    /*          QUEX_TOKEN_POLICY_PREPARE_NEXT();                             */             
    /*          BUT: We clear the text of the otherwise void token.           */             
    LineNumberPragma_TokenQueue_push_text(&me->the_lexer->_token_queue, TokenID, begin_p, end_p);
    LineNumberPragma_Accumulator__clear(me);                       

    return true;
}

inline void  
LineNumberPragma_Accumulator_print_this(LineNumberPragma_Accumulator* me)
{
    /* All functions must ensure that there is one cell left to store the terminating zero. */


    QUEX_DEBUG_PRINT("  accumulator: ");
    if( ! me->text.end || ! me->text.begin ) {
        QUEX_DEBUG_PRINT("<uninitialized>\n");
    }
    else {
        __quex_assert(me->text.end < me->text.memory_end);
        *(me->text.end) = (LineNumberPragma_lexatom_t)0; /* see above '__quex_assert()' */
        QUEX_DEBUG_PRINT1("'%s'\n", (const char*)me->text.begin);
    }
}


inline 
LineNumberPragma_Accumulator::LineNumberPragma_Accumulator()
{ /* C/C++ Compability: Constructors/Destructors do nothing. */ }
                      
inline 
LineNumberPragma_Accumulator::~LineNumberPragma_Accumulator()
{ /* C/C++ Compability: Constructors/Destructors do nothing. */ }
                      
inline void      
LineNumberPragma_Accumulator::clear()
{ LineNumberPragma_Accumulator__clear(this); }
                      
inline void      
LineNumberPragma_Accumulator::add(const LineNumberPragma_lexatom_t* Begin, 
                            const LineNumberPragma_lexatom_t* End)
{ LineNumberPragma_Accumulator__add(this, Begin, End); }
                      
inline void      
LineNumberPragma_Accumulator::add_character(const LineNumberPragma_lexatom_t  Lexatom)
{ LineNumberPragma_Accumulator__add_character(this, Lexatom); }
                      
inline bool      
LineNumberPragma_Accumulator::extend(size_t MinAddSize)
{ return LineNumberPragma_Accumulator__extend(this, MinAddSize); }

inline bool      
LineNumberPragma_Accumulator::flush(const LineNumberPragma_token_id_t TokenID)
{ return LineNumberPragma_Accumulator__flush(this, TokenID); }
                      
inline void      
LineNumberPragma_Accumulator::print_this()
{ LineNumberPragma_Accumulator_print_this(this); }




#endif /* QUEX_INCLUDE_GUARD_EXTRA__ACCUMULATOR__ACCUMULATOR_I */
