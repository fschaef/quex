/* -*- C++ -*- vim:set syntax=cpp: 
 * (C) Frank-Rene Schaefer    
 * ABSOLUTELY NO WARRANTY                                                     */
#ifndef QUEX_INCLUDE_GUARD_LineNumberPragma__LEXEME__BASICS_I
#define QUEX_INCLUDE_GUARD_LineNumberPragma__LEXEME__BASICS_I

#include "LineNumberPragma/lib/quex/standard_functions"
#include "LineNumberPragma/lib/quex/MemoryManager"



extern LineNumberPragma_lexatom_t LineNumberPragma_LexemeNull;

inline size_t 
LineNumberPragma_lexeme_length(const LineNumberPragma_lexatom_t* Str)
{
    const LineNumberPragma_lexatom_t* iterator = Str;
    while( *iterator ) ++iterator; 
    return (size_t)(iterator - Str);
}

inline LineNumberPragma_lexatom_t*
LineNumberPragma_lexeme_clone(const LineNumberPragma_lexatom_t* BeginP,
                        size_t                   Length)
{
    LineNumberPragma_lexatom_t* result;

    if( ! BeginP || ! *BeginP ) {
        return &LineNumberPragma_LexemeNull;
    }
    
    result = (LineNumberPragma_lexatom_t*)quex::MemoryManager_allocate(
                   sizeof(LineNumberPragma_lexatom_t) * (Length + 1),
                   E_MemoryObjectType_TEXT);

    if( result ) {
        std::memcpy((void*)result, (void*)BeginP, 
                          sizeof(LineNumberPragma_lexatom_t) * (Length + 1));
    }
    else {
        result = &LineNumberPragma_LexemeNull; 
    }
    return result;
}

inline size_t 
LineNumberPragma_lexeme_compare(const LineNumberPragma_lexatom_t* it0, 
                          const LineNumberPragma_lexatom_t* it1)
{
    for(; *it0 == *it1; ++it0, ++it1) {
        /* Both letters are the same and == 0?
         * => both reach terminall zero without being different.              */
        if( *it0 == 0 ) return 0;
    }
    return (size_t)(*it0) - (size_t)(*it1);
}



#endif /* QUEX_INCLUDE_GUARD_LineNumberPragma__LEXEME_BASICS_I */
