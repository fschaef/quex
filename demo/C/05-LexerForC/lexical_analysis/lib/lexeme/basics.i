/* -*- C++ -*- vim:set syntax=cpp: 
 * (C) Frank-Rene Schaefer    
 * ABSOLUTELY NO WARRANTY                                                     */
#ifndef QUEX_INCLUDE_GUARD_LexerForC__LEXEME__BASICS_I
#define QUEX_INCLUDE_GUARD_LexerForC__LEXEME__BASICS_I

#include "lexical_analysis/lib/quex/standard_functions"
#include "lexical_analysis/lib/quex/MemoryManager"



extern LexerForC_lexatom_t LexerForC_LexemeNull;

 size_t 
LexerForC_lexeme_length(const LexerForC_lexatom_t* Str)
{
    const LexerForC_lexatom_t* iterator = Str;
    while( *iterator ) ++iterator; 
    return (size_t)(iterator - Str);
}

 LexerForC_lexatom_t*
LexerForC_lexeme_clone(const LexerForC_lexatom_t* BeginP,
                        size_t                   Length)
{
    LexerForC_lexatom_t* result;

    if( ! BeginP || ! *BeginP ) {
        return &LexerForC_LexemeNull;
    }
    
    result = (LexerForC_lexatom_t*)quex_MemoryManager_allocate(
                   sizeof(LexerForC_lexatom_t) * (Length + 1),
                   E_MemoryObjectType_TEXT);

    if( result ) {
        memcpy((void*)result, (void*)BeginP, 
                          sizeof(LexerForC_lexatom_t) * (Length + 1));
    }
    else {
        result = &LexerForC_LexemeNull; 
    }
    return result;
}

 size_t 
LexerForC_lexeme_compare(const LexerForC_lexatom_t* it0, 
                          const LexerForC_lexatom_t* it1)
{
    for(; *it0 == *it1; ++it0, ++it1) {
        /* Both letters are the same and == 0?
         * => both reach terminall zero without being different.              */
        if( *it0 == 0 ) return 0;
    }
    return (size_t)(*it0) - (size_t)(*it1);
}



#endif /* QUEX_INCLUDE_GUARD_LexerForC__LEXEME_BASICS_I */
