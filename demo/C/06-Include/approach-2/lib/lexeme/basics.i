/* -*- C++ -*- vim:set syntax=cpp: 
 * (C) Frank-Rene Schaefer    
 * ABSOLUTELY NO WARRANTY                                                     */
#ifndef QUEX_INCLUDE_GUARD_Easy__LEXEME__BASICS_I
#define QUEX_INCLUDE_GUARD_Easy__LEXEME__BASICS_I

#include "approach-2/lib/quex/standard_functions"
#include "approach-2/lib/quex/MemoryManager"



extern Easy_lexatom_t Easy_LexemeNull;

 size_t 
Easy_lexeme_length(const Easy_lexatom_t* Str)
{
    const Easy_lexatom_t* iterator = Str;
    while( *iterator ) ++iterator; 
    return (size_t)(iterator - Str);
}

 Easy_lexatom_t*
Easy_lexeme_clone(const Easy_lexatom_t* BeginP,
                        size_t                   Length)
{
    Easy_lexatom_t* result;

    if( ! BeginP || ! *BeginP ) {
        return &Easy_LexemeNull;
    }
    
    result = (Easy_lexatom_t*)quex_MemoryManager_allocate(
                   sizeof(Easy_lexatom_t) * (Length + 1),
                   E_MemoryObjectType_TEXT);

    if( result ) {
        memcpy((void*)result, (void*)BeginP, 
                          sizeof(Easy_lexatom_t) * (Length + 1));
    }
    else {
        result = &Easy_LexemeNull; 
    }
    return result;
}

 size_t 
Easy_lexeme_compare(const Easy_lexatom_t* it0, 
                          const Easy_lexatom_t* it1)
{
    for(; *it0 == *it1; ++it0, ++it1) {
        /* Both letters are the same and == 0?
         * => both reach terminall zero without being different.              */
        if( *it0 == 0 ) return 0;
    }
    return (size_t)(*it0) - (size_t)(*it1);
}



#endif /* QUEX_INCLUDE_GUARD_Easy__LEXEME_BASICS_I */
