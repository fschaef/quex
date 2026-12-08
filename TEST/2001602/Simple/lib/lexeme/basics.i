/* -*- C++ -*- vim:set syntax=cpp: 
 * (C) Frank-Rene Schaefer    
 * ABSOLUTELY NO WARRANTY                                                     */
#ifndef QUEX_INCLUDE_GUARD_Simple__LEXEME__BASICS_I
#define QUEX_INCLUDE_GUARD_Simple__LEXEME__BASICS_I

#include "Simple/lib/quex/standard_functions"
#include "Simple/lib/quex/MemoryManager"



extern Simple_lexatom_t Simple_LexemeNull;

inline size_t 
Simple_lexeme_length(const Simple_lexatom_t* Str)
{
    const Simple_lexatom_t* iterator = Str;
    while( *iterator ) ++iterator; 
    return (size_t)(iterator - Str);
}

inline Simple_lexatom_t*
Simple_lexeme_clone(const Simple_lexatom_t* BeginP,
                        size_t                   Length)
{
    Simple_lexatom_t* result;

    if( ! BeginP || ! *BeginP ) {
        return &Simple_LexemeNull;
    }
    
    result = (Simple_lexatom_t*)quex::MemoryManager_allocate(
                   sizeof(Simple_lexatom_t) * (Length + 1),
                   E_MemoryObjectType_TEXT);

    if( result ) {
        std::memcpy((void*)result, (void*)BeginP, 
                          sizeof(Simple_lexatom_t) * (Length + 1));
    }
    else {
        result = &Simple_LexemeNull; 
    }
    return result;
}

inline size_t 
Simple_lexeme_compare(const Simple_lexatom_t* it0, 
                          const Simple_lexatom_t* it1)
{
    for(; *it0 == *it1; ++it0, ++it1) {
        /* Both letters are the same and == 0?
         * => both reach terminall zero without being different.              */
        if( *it0 == 0 ) return 0;
    }
    return (size_t)(*it0) - (size_t)(*it1);
}



#endif /* QUEX_INCLUDE_GUARD_Simple__LEXEME_BASICS_I */
