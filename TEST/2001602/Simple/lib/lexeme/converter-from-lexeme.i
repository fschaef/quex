/* -*- C++ -*- vim: set syntax=cpp:
 * PURPOSE: 
 *
 * Provide the implementation of character and string converter functions
 * FROM the buffer's lexeme_to to utf8, utf16, utf32, char, and wchar_t.
 *
 * These functions ARE DEPENDENT on Simple_lexatom_t.
 * => Thus, they are placed in the analyzer's namespace.
 *
 * 2010 (C) Frank-Rene Schaefer; 
 * ABSOLUTELY NO WARRANTY                                                     */
#ifndef QUEX_INCLUDE_GUARD_Simple__utf8__LEXEME__CONVERTER_FROM_LEXEME_I
#define QUEX_INCLUDE_GUARD_Simple__utf8__LEXEME__CONVERTER_FROM_LEXEME_I

#include "Simple/lib/lexeme/converter-from-lexeme"

#include "Simple/lib/quex/asserts"
/* Only with 'std-lib': Memory manager required (see below).                  */
#include "Simple/lib/quex/MemoryManager"



void
/* DrainEnd pointer is not returned, since the increment is always '1' */
Simple_lexeme_to_utf8_character(const Simple_lexatom_t** input_pp, 
                                    uint8_t**                 output_pp)
{
    /* Just for comformity with other encodings: Do nothing but copying. */
    if( ((uint8_t)**input_pp & (uint8_t)0x80) == (uint8_t)0 ) {
        *((*output_pp)++) = (uint8_t)*(*input_pp)++;
    }
    else if( **input_pp < (Simple_lexatom_t)0xE0 ) { 
        *((*output_pp)++) = (uint8_t)*(*input_pp)++;
        *((*output_pp)++) = (uint8_t)*(*input_pp)++;
    }
    else if( **input_pp < (Simple_lexatom_t)0xF0 ) { 
        *((*output_pp)++) = (uint8_t)*(*input_pp)++;
        *((*output_pp)++) = (uint8_t)*(*input_pp)++; 
        *((*output_pp)++) = (uint8_t)*(*input_pp)++;
    }
    else {
        *((*output_pp)++) = (uint8_t)*(*input_pp)++; 
        *((*output_pp)++) = (uint8_t)*(*input_pp)++; 
        *((*output_pp)++) = (uint8_t)*(*input_pp)++; 
        *((*output_pp)++) = (uint8_t)*(*input_pp)++;
    }
}

void
/* DrainEnd pointer is not returned, since the increment is always '1' */
Simple_lexeme_to_utf16_character(const Simple_lexatom_t** input_pp, 
                                     uint16_t**                output_pp)
{
    const Simple_lexatom_t*  iterator = *input_pp;
    uint32_t                  tmp = 0;

    if( ((uint8_t)*iterator & (uint8_t)0x80) == (uint8_t)0 ) {
        /* Header: 0xxx.xxxx */
        **output_pp = (uint16_t)*(iterator++);

        ++(*output_pp);
    }
    else if( *iterator < (Simple_lexatom_t)0xE0 ) { /* ... max: 1101.1111 --> 0xDF, next: 0xE0               */
        /*    110x.xxxx 10yy.yyyy 
         * => 0000.0xxx:xxyy.yyyy                                                          */
        **output_pp = (uint16_t)(( ((uint16_t)*(iterator++)) & (uint16_t)0x1F ) << 6);
        **output_pp = (uint16_t)((**output_pp) | (( ((uint16_t)*(iterator++)) & (uint16_t)0x3F )));

        ++(*output_pp);
    }
    else if( *iterator < (Simple_lexatom_t)0xF0 ) { /* ... max: 1110.1111 --> 0xEF, next: 0xF0               */
        /*    1110.xxxx 10yy.yyyy 10zz.zzzz
         * => xxxx.yyyy:yyzz.zzzz                                                          */
        **output_pp = (uint16_t)(( ((uint16_t)*(iterator++)) & (uint16_t)0x0F ) << 12);
        **output_pp = (uint16_t)((**output_pp) | (( ((uint16_t)*(iterator++)) & (uint16_t)0x3F ) << 6)); 
        **output_pp = (uint16_t)((**output_pp) | (( ((uint16_t)*(iterator++)) & (uint16_t)0x3F )));

        ++(*output_pp);
    }
    else {
        /* Unicode standard defines only chars until 0x10ffff, so max(len(utf8char)) == 4.
         *
         * NO CHECK: if( *iterator < 0xF8 ) { ... max: 1111.0111 --> 0xF7, next: 0xF8 
         *
         *    1111.0uuu 10xx.xxxx 10yy.yyyy 10zz.zzzz
         * => 000u.uuxx:xxxx.yyyy:yyzz.zzzz                                                */

        /* It happens that the UTF8 domain with 4 bytes is >= 0x10000 which is the
         * starting domain for surrogates (i.e. what is mapped into 0xD800-0xE000         */
        tmp = (uint32_t)(      (((uint32_t)*(iterator++)) & (uint32_t)0x07 ) << 18); 
        tmp = (uint32_t)(tmp | (((uint32_t)*(iterator++)) & (uint32_t)0x3F ) << 12); 
        tmp = (uint32_t)(tmp | (((uint32_t)*(iterator++)) & (uint32_t)0x3F ) << 6); 
        tmp = (uint32_t)(tmp | (((uint32_t)*(iterator++)) & (uint32_t)0x3F ));

        tmp               = (uint32_t)(tmp - (uint32_t)0x10000);
        *((*output_pp)++) = (uint16_t)((tmp >> 10)             | (uint32_t)0xD800);
        *((*output_pp)++) = (uint16_t)((tmp & (uint32_t)0x3FF) | (uint32_t)0xDC00);
    }
    *input_pp = iterator;
}

void
/* DrainEnd pointer is not returned, since the increment is always '1' */
Simple_lexeme_to_utf32_character(const Simple_lexatom_t** input_pp, 
                                     uint32_t**                output_pp)
{
    const Simple_lexatom_t*  iterator = *input_pp;

    if( ((uint8_t)*iterator & (uint8_t)0x80) == (uint8_t)0 ) {
        /* Header: 0xxx.xxxx */
        **output_pp = (uint32_t)*(iterator++);
    }
    else if( *iterator < (Simple_lexatom_t)0xE0 ) { /* ... max: 1101.1111 --> 0xDF, next: 0xE0               */
        /*    110x.xxxx 10yy.yyyy 
         * => 0000.0xxx:xxyy.yyyy                                                          */
        **output_pp = (                          ( ((uint32_t)*(iterator++)) & (uint32_t)0x1F ) << 6);
        **output_pp = (uint32_t)((**output_pp) | ( ((uint32_t)*(iterator++)) & (uint32_t)0x3F ));
    }
    else if( *iterator < (Simple_lexatom_t)0xF0 ) { /* ... max: 1110.1111 --> 0xEF, next: 0xF0               */
        /*    1110.xxxx 10yy.yyyy 10zz.zzzz
         * => xxxx.yyyy:yyzz.zzzz                                                          */
        **output_pp = (                          ( ((uint32_t)*(iterator++)) & (uint32_t)0x0F ) << 12);
        **output_pp = (uint32_t)((**output_pp) | ( ((uint32_t)*(iterator++)) & (uint32_t)0x3F ) << 6); 
        **output_pp = (uint32_t)((**output_pp) | ( ((uint32_t)*(iterator++)) & (uint32_t)0x3F ));
    }
    else {
        /* Unicode standard defines only chars until 0x10ffff, so max(len(utf8char)) == 4.
         *
         * NO CHECK: if( *iterator < 0xF8 ) { ... max: 1111.0111 --> 0xF7, next: 0xF8 
         *
         *    1111.0uuu 10xx.xxxx 10yy.yyyy 10zz.zzzz
         * => 000u.uuxx:xxxx.yyyy:yyzz.zzzz                                                */
        **output_pp = (                          ( ((uint32_t)*(iterator++)) & (uint32_t)0x07 ) << 18); 
        **output_pp = (uint32_t)((**output_pp) | ( ((uint32_t)*(iterator++)) & (uint32_t)0x3F ) << 12); 
        **output_pp = (uint32_t)((**output_pp) | ( ((uint32_t)*(iterator++)) & (uint32_t)0x3F ) << 6); 
        **output_pp = (uint32_t)((**output_pp) | ( ((uint32_t)*(iterator++)) & (uint32_t)0x3F ));
    }
    ++(*output_pp);
    *input_pp = iterator;
}


/* Converters for 'char', 'pretty_char', and 'wchar_t' _________________________
 *                                                                            */
void
Simple_lexeme_to_char_character(const Simple_lexatom_t** source_pp, 
                                    char**                    drain_pp)  
{
    switch( sizeof(char) )
    {
    case 1:  Simple_lexeme_to_utf8_character(source_pp, (uint8_t**)drain_pp); break;
    case 2:  Simple_lexeme_to_utf16_character(source_pp, (uint16_t**)drain_pp); break;
    case 4:  Simple_lexeme_to_utf32_character(source_pp, (uint32_t**)drain_pp); break;
    default: __quex_assert(false); /* Cannot be handled */
    }
}

#if ! defined(QUEX_OPTION_WCHAR_T_DISABLED_EXT)
void
Simple_lexeme_to_wchar_t_character(const Simple_lexatom_t** source_pp, 
                                       wchar_t**                 drain_pp)  
{
    switch( sizeof(wchar_t) )
    {
    case 1:  Simple_lexeme_to_utf8_character(source_pp, (uint8_t**)drain_pp); break;
    case 2:  Simple_lexeme_to_utf16_character(source_pp, (uint16_t**)drain_pp); break;
    case 4:  Simple_lexeme_to_utf32_character(source_pp, (uint32_t**)drain_pp); break;
    default: __quex_assert(false); /* Cannot be handled */
    }
}
#endif

void
Simple_lexeme_to_pretty_char_character(const Simple_lexatom_t** source_pp, 
                                           char**                    drain_pp)  
{
    char* write_p = *drain_pp;

    Simple_lexeme_to_char_character(source_pp, drain_pp);
   
    switch( *write_p ) { 
    case (int)'\n': *write_p++ = (char)'\\'; *write_p = (char)'n'; break;
    case (int)'\t': *write_p++ = (char)'\\'; *write_p = (char)'t'; break;
    case (int)'\r': *write_p++ = (char)'\\'; *write_p = (char)'r'; break;
    case (int)'\a': *write_p++ = (char)'\\'; *write_p = (char)'a'; break;
    case (int)'\b': *write_p++ = (char)'\\'; *write_p = (char)'b'; break;
    case (int)'\f': *write_p++ = (char)'\\'; *write_p = (char)'f'; break;
    case (int)'\v': *write_p++ = (char)'\\'; *write_p = (char)'v'; break;
    default: /* 'drain_pp' has been adapted by converter!       */ return;
    }
    /* 'drain_pp' is set to the post-adapted position.          */
    *drain_pp = &write_p[1];
}


/* Converters for strings ______________________________________________________
 *                                                                            */
void
Simple_lexeme_nnzt_to_utf8(const Simple_lexatom_t**      source_pp, 
                                            const Simple_lexatom_t*        SourceEnd, 
                                            uint8_t**      drain_pp,  
                                            const uint8_t* DrainEnd)
/* Convert a lexeme that is *not necessarily zero terminated* (nnzt), adapt the 
 * pointer to begin of source and begin of drain for quick iteration over 
 * larger segments.                                                           */
{
    const Simple_lexatom_t*  source_iterator; 
    uint8_t* drain_it;
    const ptrdiff_t           TargetMaxCodeUnitN = 4; /* UF32=1, UTF16=2, utf8=... */

    __quex_assert(source_pp != 0x0);
    __quex_assert(*source_pp != 0x0);
    __quex_assert(drain_pp != 0x0);
    __quex_assert(*drain_pp != 0x0);

    drain_it  = *drain_pp;
    for(source_iterator=*source_pp; source_iterator != SourceEnd; ) { 
        if     ( source_iterator == SourceEnd ) break;
        else if( DrainEnd - drain_it < TargetMaxCodeUnitN ) break;
        Simple_lexeme_to_utf8_character(&source_iterator, &drain_it);
        __quex_assert(source_iterator >  *source_pp);
        __quex_assert(source_iterator <= SourceEnd);
    }

    *drain_pp  = drain_it;
    *source_pp = source_iterator;
}

uint8_t*
Simple_lexeme_to_utf8(const Simple_lexatom_t*         SourceBegin, 
                                        uint8_t*        drain_p,  
                                        const uint8_t*  DrainEnd)
/* Convert a zero-terminated lexeme. Adapt the drain pointer for quicker
 * iteration over write buffer. 
 * 
 * RETURNS: 0, in case that conversion failed due to insufficient drain 
 *             space.
 *          Pointer to END of converted string.                               */
{
    const Simple_lexatom_t*  source_iterator; 
    uint8_t* drain_it;
    uint8_t* terminating_zero_p;
    const ptrdiff_t           TargetMaxCodeUnitN = 4; /* UF32=1, UTF16=2, utf8=... */

    __quex_assert(SourceBegin != 0x0);
    __quex_assert(drain_p != 0x0);

    drain_it = drain_p;
    for(source_iterator=SourceBegin; *source_iterator != (Simple_lexatom_t)0; ) {
        if( DrainEnd - drain_it < TargetMaxCodeUnitN ) {
            return (uint8_t*)0;
        }
        Simple_lexeme_to_utf8_character(&source_iterator, 
                                                          &drain_it);
        __quex_assert(source_iterator > SourceBegin);
        __quex_assert(drain_it <= DrainEnd);
    } 

    terminating_zero_p = drain_it;
    if( DrainEnd - drain_it < TargetMaxCodeUnitN ) {
        return (uint8_t*)0;
    }
    Simple_lexeme_to_utf8_character(&source_iterator, 
                                                      &drain_it);
    __quex_assert(source_iterator > SourceBegin);
    __quex_assert(drain_it <= DrainEnd);

    return terminating_zero_p;
}


std::basic_string<uint8_t>
Simple_lexeme_to_utf8(const std::basic_string<Simple_lexatom_t>& Source)
{
    /* Save iteration over string with existing character converters.
     * => copy string to a temporary array.                                   */
    uint8_t    tmp_drain[4];
    uint8_t*   drain_it;
    Simple_lexatom_t*          source = (Simple_lexatom_t*)
                                                quex::MemoryManager_allocate(
                                                sizeof(Simple_lexatom_t) * (Source.length() + 1),
                                                E_MemoryObjectType_TEXT);
    const size_t                SourceLength = Source.length();
    const Simple_lexatom_t*    source_it;

    std::basic_string<uint8_t>  result;


    if( SourceLength != Source.copy(&source[0], SourceLength) ) {
        quex::MemoryManager_free(source, E_MemoryObjectType_TEXT);
        return result;
    }
    /* .copy() does not append a terminating zero ...
     * and it is not to be copied.                                            */
    for(source_it = &source[0]; source_it < &source[SourceLength]; ) {
        drain_it = tmp_drain;
        Simple_lexeme_to_utf8_character(&source_it, &drain_it);
        __quex_assert(source_it >  &source[0]);
        __quex_assert(source_it <= &source[SourceLength]);
        result.append((uint8_t*)tmp_drain, (size_t)(drain_it - tmp_drain));
    }

    quex::MemoryManager_free(source, E_MemoryObjectType_TEXT);
    return result;
}



void
Simple_lexeme_nnzt_to_utf16(const Simple_lexatom_t**      source_pp, 
                                            const Simple_lexatom_t*        SourceEnd, 
                                            uint16_t**      drain_pp,  
                                            const uint16_t* DrainEnd)
/* Convert a lexeme that is *not necessarily zero terminated* (nnzt), adapt the 
 * pointer to begin of source and begin of drain for quick iteration over 
 * larger segments.                                                           */
{
    const Simple_lexatom_t*  source_iterator; 
    uint16_t* drain_it;
    const ptrdiff_t           TargetMaxCodeUnitN = 2; /* UF32=1, UTF16=2, utf8=... */

    __quex_assert(source_pp != 0x0);
    __quex_assert(*source_pp != 0x0);
    __quex_assert(drain_pp != 0x0);
    __quex_assert(*drain_pp != 0x0);

    drain_it  = *drain_pp;
    for(source_iterator=*source_pp; source_iterator != SourceEnd; ) { 
        if     ( source_iterator == SourceEnd ) break;
        else if( DrainEnd - drain_it < TargetMaxCodeUnitN ) break;
        Simple_lexeme_to_utf16_character(&source_iterator, &drain_it);
        __quex_assert(source_iterator >  *source_pp);
        __quex_assert(source_iterator <= SourceEnd);
    }

    *drain_pp  = drain_it;
    *source_pp = source_iterator;
}

uint16_t*
Simple_lexeme_to_utf16(const Simple_lexatom_t*         SourceBegin, 
                                        uint16_t*        drain_p,  
                                        const uint16_t*  DrainEnd)
/* Convert a zero-terminated lexeme. Adapt the drain pointer for quicker
 * iteration over write buffer. 
 * 
 * RETURNS: 0, in case that conversion failed due to insufficient drain 
 *             space.
 *          Pointer to END of converted string.                               */
{
    const Simple_lexatom_t*  source_iterator; 
    uint16_t* drain_it;
    uint16_t* terminating_zero_p;
    const ptrdiff_t           TargetMaxCodeUnitN = 2; /* UF32=1, UTF16=2, utf8=... */

    __quex_assert(SourceBegin != 0x0);
    __quex_assert(drain_p != 0x0);

    drain_it = drain_p;
    for(source_iterator=SourceBegin; *source_iterator != (Simple_lexatom_t)0; ) {
        if( DrainEnd - drain_it < TargetMaxCodeUnitN ) {
            return (uint16_t*)0;
        }
        Simple_lexeme_to_utf16_character(&source_iterator, 
                                                          &drain_it);
        __quex_assert(source_iterator > SourceBegin);
        __quex_assert(drain_it <= DrainEnd);
    } 

    terminating_zero_p = drain_it;
    if( DrainEnd - drain_it < TargetMaxCodeUnitN ) {
        return (uint16_t*)0;
    }
    Simple_lexeme_to_utf16_character(&source_iterator, 
                                                      &drain_it);
    __quex_assert(source_iterator > SourceBegin);
    __quex_assert(drain_it <= DrainEnd);

    return terminating_zero_p;
}


std::basic_string<uint16_t>
Simple_lexeme_to_utf16(const std::basic_string<Simple_lexatom_t>& Source)
{
    /* Save iteration over string with existing character converters.
     * => copy string to a temporary array.                                   */
    uint16_t    tmp_drain[2];
    uint16_t*   drain_it;
    Simple_lexatom_t*          source = (Simple_lexatom_t*)
                                                quex::MemoryManager_allocate(
                                                sizeof(Simple_lexatom_t) * (Source.length() + 1),
                                                E_MemoryObjectType_TEXT);
    const size_t                SourceLength = Source.length();
    const Simple_lexatom_t*    source_it;

    std::basic_string<uint16_t>  result;


    if( SourceLength != Source.copy(&source[0], SourceLength) ) {
        quex::MemoryManager_free(source, E_MemoryObjectType_TEXT);
        return result;
    }
    /* .copy() does not append a terminating zero ...
     * and it is not to be copied.                                            */
    for(source_it = &source[0]; source_it < &source[SourceLength]; ) {
        drain_it = tmp_drain;
        Simple_lexeme_to_utf16_character(&source_it, &drain_it);
        __quex_assert(source_it >  &source[0]);
        __quex_assert(source_it <= &source[SourceLength]);
        result.append((uint16_t*)tmp_drain, (size_t)(drain_it - tmp_drain));
    }

    quex::MemoryManager_free(source, E_MemoryObjectType_TEXT);
    return result;
}



void
Simple_lexeme_nnzt_to_utf32(const Simple_lexatom_t**      source_pp, 
                                            const Simple_lexatom_t*        SourceEnd, 
                                            uint32_t**      drain_pp,  
                                            const uint32_t* DrainEnd)
/* Convert a lexeme that is *not necessarily zero terminated* (nnzt), adapt the 
 * pointer to begin of source and begin of drain for quick iteration over 
 * larger segments.                                                           */
{
    const Simple_lexatom_t*  source_iterator; 
    uint32_t* drain_it;
    const ptrdiff_t           TargetMaxCodeUnitN = 1; /* UF32=1, UTF16=2, utf8=... */

    __quex_assert(source_pp != 0x0);
    __quex_assert(*source_pp != 0x0);
    __quex_assert(drain_pp != 0x0);
    __quex_assert(*drain_pp != 0x0);

    drain_it  = *drain_pp;
    for(source_iterator=*source_pp; source_iterator != SourceEnd; ) { 
        if     ( source_iterator == SourceEnd ) break;
        else if( DrainEnd - drain_it < TargetMaxCodeUnitN ) break;
        Simple_lexeme_to_utf32_character(&source_iterator, &drain_it);
        __quex_assert(source_iterator >  *source_pp);
        __quex_assert(source_iterator <= SourceEnd);
    }

    *drain_pp  = drain_it;
    *source_pp = source_iterator;
}

uint32_t*
Simple_lexeme_to_utf32(const Simple_lexatom_t*         SourceBegin, 
                                        uint32_t*        drain_p,  
                                        const uint32_t*  DrainEnd)
/* Convert a zero-terminated lexeme. Adapt the drain pointer for quicker
 * iteration over write buffer. 
 * 
 * RETURNS: 0, in case that conversion failed due to insufficient drain 
 *             space.
 *          Pointer to END of converted string.                               */
{
    const Simple_lexatom_t*  source_iterator; 
    uint32_t* drain_it;
    uint32_t* terminating_zero_p;
    const ptrdiff_t           TargetMaxCodeUnitN = 1; /* UF32=1, UTF16=2, utf8=... */

    __quex_assert(SourceBegin != 0x0);
    __quex_assert(drain_p != 0x0);

    drain_it = drain_p;
    for(source_iterator=SourceBegin; *source_iterator != (Simple_lexatom_t)0; ) {
        if( DrainEnd - drain_it < TargetMaxCodeUnitN ) {
            return (uint32_t*)0;
        }
        Simple_lexeme_to_utf32_character(&source_iterator, 
                                                          &drain_it);
        __quex_assert(source_iterator > SourceBegin);
        __quex_assert(drain_it <= DrainEnd);
    } 

    terminating_zero_p = drain_it;
    if( DrainEnd - drain_it < TargetMaxCodeUnitN ) {
        return (uint32_t*)0;
    }
    Simple_lexeme_to_utf32_character(&source_iterator, 
                                                      &drain_it);
    __quex_assert(source_iterator > SourceBegin);
    __quex_assert(drain_it <= DrainEnd);

    return terminating_zero_p;
}


std::basic_string<uint32_t>
Simple_lexeme_to_utf32(const std::basic_string<Simple_lexatom_t>& Source)
{
    /* Save iteration over string with existing character converters.
     * => copy string to a temporary array.                                   */
    uint32_t    tmp_drain[1];
    uint32_t*   drain_it;
    Simple_lexatom_t*          source = (Simple_lexatom_t*)
                                                quex::MemoryManager_allocate(
                                                sizeof(Simple_lexatom_t) * (Source.length() + 1),
                                                E_MemoryObjectType_TEXT);
    const size_t                SourceLength = Source.length();
    const Simple_lexatom_t*    source_it;

    std::basic_string<uint32_t>  result;


    if( SourceLength != Source.copy(&source[0], SourceLength) ) {
        quex::MemoryManager_free(source, E_MemoryObjectType_TEXT);
        return result;
    }
    /* .copy() does not append a terminating zero ...
     * and it is not to be copied.                                            */
    for(source_it = &source[0]; source_it < &source[SourceLength]; ) {
        drain_it = tmp_drain;
        Simple_lexeme_to_utf32_character(&source_it, &drain_it);
        __quex_assert(source_it >  &source[0]);
        __quex_assert(source_it <= &source[SourceLength]);
        result.append((uint32_t*)tmp_drain, (size_t)(drain_it - tmp_drain));
    }

    quex::MemoryManager_free(source, E_MemoryObjectType_TEXT);
    return result;
}



void
Simple_lexeme_nnzt_to_char(const Simple_lexatom_t**      source_pp, 
                                            const Simple_lexatom_t*        SourceEnd, 
                                            char**      drain_pp,  
                                            const char* DrainEnd)
/* Convert a lexeme that is *not necessarily zero terminated* (nnzt), adapt the 
 * pointer to begin of source and begin of drain for quick iteration over 
 * larger segments.                                                           */
{
    const Simple_lexatom_t*  source_iterator; 
    char* drain_it;
    const ptrdiff_t           TargetMaxCodeUnitN = 4; /* UF32=1, UTF16=2, utf8=... */

    __quex_assert(source_pp != 0x0);
    __quex_assert(*source_pp != 0x0);
    __quex_assert(drain_pp != 0x0);
    __quex_assert(*drain_pp != 0x0);

    drain_it  = *drain_pp;
    for(source_iterator=*source_pp; source_iterator != SourceEnd; ) { 
        if     ( source_iterator == SourceEnd ) break;
        else if( DrainEnd - drain_it < TargetMaxCodeUnitN ) break;
        Simple_lexeme_to_char_character(&source_iterator, &drain_it);
        __quex_assert(source_iterator >  *source_pp);
        __quex_assert(source_iterator <= SourceEnd);
    }

    *drain_pp  = drain_it;
    *source_pp = source_iterator;
}

char*
Simple_lexeme_to_char(const Simple_lexatom_t*         SourceBegin, 
                                        char*        drain_p,  
                                        const char*  DrainEnd)
/* Convert a zero-terminated lexeme. Adapt the drain pointer for quicker
 * iteration over write buffer. 
 * 
 * RETURNS: 0, in case that conversion failed due to insufficient drain 
 *             space.
 *          Pointer to END of converted string.                               */
{
    const Simple_lexatom_t*  source_iterator; 
    char* drain_it;
    char* terminating_zero_p;
    const ptrdiff_t           TargetMaxCodeUnitN = 4; /* UF32=1, UTF16=2, utf8=... */

    __quex_assert(SourceBegin != 0x0);
    __quex_assert(drain_p != 0x0);

    drain_it = drain_p;
    for(source_iterator=SourceBegin; *source_iterator != (Simple_lexatom_t)0; ) {
        if( DrainEnd - drain_it < TargetMaxCodeUnitN ) {
            return (char*)0;
        }
        Simple_lexeme_to_char_character(&source_iterator, 
                                                          &drain_it);
        __quex_assert(source_iterator > SourceBegin);
        __quex_assert(drain_it <= DrainEnd);
    } 

    terminating_zero_p = drain_it;
    if( DrainEnd - drain_it < TargetMaxCodeUnitN ) {
        return (char*)0;
    }
    Simple_lexeme_to_char_character(&source_iterator, 
                                                      &drain_it);
    __quex_assert(source_iterator > SourceBegin);
    __quex_assert(drain_it <= DrainEnd);

    return terminating_zero_p;
}


std::basic_string<char>
Simple_lexeme_to_char(const std::basic_string<Simple_lexatom_t>& Source)
{
    /* Save iteration over string with existing character converters.
     * => copy string to a temporary array.                                   */
    char    tmp_drain[4];
    char*   drain_it;
    Simple_lexatom_t*          source = (Simple_lexatom_t*)
                                                quex::MemoryManager_allocate(
                                                sizeof(Simple_lexatom_t) * (Source.length() + 1),
                                                E_MemoryObjectType_TEXT);
    const size_t                SourceLength = Source.length();
    const Simple_lexatom_t*    source_it;

    std::basic_string<char>  result;


    if( SourceLength != Source.copy(&source[0], SourceLength) ) {
        quex::MemoryManager_free(source, E_MemoryObjectType_TEXT);
        return result;
    }
    /* .copy() does not append a terminating zero ...
     * and it is not to be copied.                                            */
    for(source_it = &source[0]; source_it < &source[SourceLength]; ) {
        drain_it = tmp_drain;
        Simple_lexeme_to_char_character(&source_it, &drain_it);
        __quex_assert(source_it >  &source[0]);
        __quex_assert(source_it <= &source[SourceLength]);
        result.append((char*)tmp_drain, (size_t)(drain_it - tmp_drain));
    }

    quex::MemoryManager_free(source, E_MemoryObjectType_TEXT);
    return result;
}



void
Simple_lexeme_nnzt_to_pretty_char(const Simple_lexatom_t**      source_pp, 
                                            const Simple_lexatom_t*        SourceEnd, 
                                            char**      drain_pp,  
                                            const char* DrainEnd)
/* Convert a lexeme that is *not necessarily zero terminated* (nnzt), adapt the 
 * pointer to begin of source and begin of drain for quick iteration over 
 * larger segments.                                                           */
{
    const Simple_lexatom_t*  source_iterator; 
    char* drain_it;
    const ptrdiff_t           TargetMaxCodeUnitN = 4; /* UF32=1, UTF16=2, utf8=... */

    __quex_assert(source_pp != 0x0);
    __quex_assert(*source_pp != 0x0);
    __quex_assert(drain_pp != 0x0);
    __quex_assert(*drain_pp != 0x0);

    drain_it  = *drain_pp;
    for(source_iterator=*source_pp; source_iterator != SourceEnd; ) { 
        if     ( source_iterator == SourceEnd ) break;
        else if( DrainEnd - drain_it < TargetMaxCodeUnitN ) break;
        Simple_lexeme_to_pretty_char_character(&source_iterator, &drain_it);
        __quex_assert(source_iterator >  *source_pp);
        __quex_assert(source_iterator <= SourceEnd);
    }

    *drain_pp  = drain_it;
    *source_pp = source_iterator;
}

char*
Simple_lexeme_to_pretty_char(const Simple_lexatom_t*         SourceBegin, 
                                        char*        drain_p,  
                                        const char*  DrainEnd)
/* Convert a zero-terminated lexeme. Adapt the drain pointer for quicker
 * iteration over write buffer. 
 * 
 * RETURNS: 0, in case that conversion failed due to insufficient drain 
 *             space.
 *          Pointer to END of converted string.                               */
{
    const Simple_lexatom_t*  source_iterator; 
    char* drain_it;
    char* terminating_zero_p;
    const ptrdiff_t           TargetMaxCodeUnitN = 4; /* UF32=1, UTF16=2, utf8=... */

    __quex_assert(SourceBegin != 0x0);
    __quex_assert(drain_p != 0x0);

    drain_it = drain_p;
    for(source_iterator=SourceBegin; *source_iterator != (Simple_lexatom_t)0; ) {
        if( DrainEnd - drain_it < TargetMaxCodeUnitN ) {
            return (char*)0;
        }
        Simple_lexeme_to_pretty_char_character(&source_iterator, 
                                                          &drain_it);
        __quex_assert(source_iterator > SourceBegin);
        __quex_assert(drain_it <= DrainEnd);
    } 

    terminating_zero_p = drain_it;
    if( DrainEnd - drain_it < TargetMaxCodeUnitN ) {
        return (char*)0;
    }
    Simple_lexeme_to_pretty_char_character(&source_iterator, 
                                                      &drain_it);
    __quex_assert(source_iterator > SourceBegin);
    __quex_assert(drain_it <= DrainEnd);

    return terminating_zero_p;
}


std::basic_string<char>
Simple_lexeme_to_pretty_char(const std::basic_string<Simple_lexatom_t>& Source)
{
    /* Save iteration over string with existing character converters.
     * => copy string to a temporary array.                                   */
    char    tmp_drain[4];
    char*   drain_it;
    Simple_lexatom_t*          source = (Simple_lexatom_t*)
                                                quex::MemoryManager_allocate(
                                                sizeof(Simple_lexatom_t) * (Source.length() + 1),
                                                E_MemoryObjectType_TEXT);
    const size_t                SourceLength = Source.length();
    const Simple_lexatom_t*    source_it;

    std::basic_string<char>  result;


    if( SourceLength != Source.copy(&source[0], SourceLength) ) {
        quex::MemoryManager_free(source, E_MemoryObjectType_TEXT);
        return result;
    }
    /* .copy() does not append a terminating zero ...
     * and it is not to be copied.                                            */
    for(source_it = &source[0]; source_it < &source[SourceLength]; ) {
        drain_it = tmp_drain;
        Simple_lexeme_to_pretty_char_character(&source_it, &drain_it);
        __quex_assert(source_it >  &source[0]);
        __quex_assert(source_it <= &source[SourceLength]);
        result.append((char*)tmp_drain, (size_t)(drain_it - tmp_drain));
    }

    quex::MemoryManager_free(source, E_MemoryObjectType_TEXT);
    return result;
}



#if ! defined(QUEX_OPTION_WCHAR_T_DISABLED_EXT)
void
Simple_lexeme_nnzt_to_wchar_t(const Simple_lexatom_t**      source_pp, 
                                            const Simple_lexatom_t*        SourceEnd, 
                                            wchar_t**      drain_pp,  
                                            const wchar_t* DrainEnd)
/* Convert a lexeme that is *not necessarily zero terminated* (nnzt), adapt the 
 * pointer to begin of source and begin of drain for quick iteration over 
 * larger segments.                                                           */
{
    const Simple_lexatom_t*  source_iterator; 
    wchar_t* drain_it;
    const ptrdiff_t           TargetMaxCodeUnitN = 4; /* UF32=1, UTF16=2, utf8=... */

    __quex_assert(source_pp != 0x0);
    __quex_assert(*source_pp != 0x0);
    __quex_assert(drain_pp != 0x0);
    __quex_assert(*drain_pp != 0x0);

    drain_it  = *drain_pp;
    for(source_iterator=*source_pp; source_iterator != SourceEnd; ) { 
        if     ( source_iterator == SourceEnd ) break;
        else if( DrainEnd - drain_it < TargetMaxCodeUnitN ) break;
        Simple_lexeme_to_wchar_t_character(&source_iterator, &drain_it);
        __quex_assert(source_iterator >  *source_pp);
        __quex_assert(source_iterator <= SourceEnd);
    }

    *drain_pp  = drain_it;
    *source_pp = source_iterator;
}

wchar_t*
Simple_lexeme_to_wchar_t(const Simple_lexatom_t*         SourceBegin, 
                                        wchar_t*        drain_p,  
                                        const wchar_t*  DrainEnd)
/* Convert a zero-terminated lexeme. Adapt the drain pointer for quicker
 * iteration over write buffer. 
 * 
 * RETURNS: 0, in case that conversion failed due to insufficient drain 
 *             space.
 *          Pointer to END of converted string.                               */
{
    const Simple_lexatom_t*  source_iterator; 
    wchar_t* drain_it;
    wchar_t* terminating_zero_p;
    const ptrdiff_t           TargetMaxCodeUnitN = 4; /* UF32=1, UTF16=2, utf8=... */

    __quex_assert(SourceBegin != 0x0);
    __quex_assert(drain_p != 0x0);

    drain_it = drain_p;
    for(source_iterator=SourceBegin; *source_iterator != (Simple_lexatom_t)0; ) {
        if( DrainEnd - drain_it < TargetMaxCodeUnitN ) {
            return (wchar_t*)0;
        }
        Simple_lexeme_to_wchar_t_character(&source_iterator, 
                                                          &drain_it);
        __quex_assert(source_iterator > SourceBegin);
        __quex_assert(drain_it <= DrainEnd);
    } 

    terminating_zero_p = drain_it;
    if( DrainEnd - drain_it < TargetMaxCodeUnitN ) {
        return (wchar_t*)0;
    }
    Simple_lexeme_to_wchar_t_character(&source_iterator, 
                                                      &drain_it);
    __quex_assert(source_iterator > SourceBegin);
    __quex_assert(drain_it <= DrainEnd);

    return terminating_zero_p;
}


std::basic_string<wchar_t>
Simple_lexeme_to_wchar_t(const std::basic_string<Simple_lexatom_t>& Source)
{
    /* Save iteration over string with existing character converters.
     * => copy string to a temporary array.                                   */
    wchar_t    tmp_drain[4];
    wchar_t*   drain_it;
    Simple_lexatom_t*          source = (Simple_lexatom_t*)
                                                quex::MemoryManager_allocate(
                                                sizeof(Simple_lexatom_t) * (Source.length() + 1),
                                                E_MemoryObjectType_TEXT);
    const size_t                SourceLength = Source.length();
    const Simple_lexatom_t*    source_it;

    std::basic_string<wchar_t>  result;


    if( SourceLength != Source.copy(&source[0], SourceLength) ) {
        quex::MemoryManager_free(source, E_MemoryObjectType_TEXT);
        return result;
    }
    /* .copy() does not append a terminating zero ...
     * and it is not to be copied.                                            */
    for(source_it = &source[0]; source_it < &source[SourceLength]; ) {
        drain_it = tmp_drain;
        Simple_lexeme_to_wchar_t_character(&source_it, &drain_it);
        __quex_assert(source_it >  &source[0]);
        __quex_assert(source_it <= &source[SourceLength]);
        result.append((wchar_t*)tmp_drain, (size_t)(drain_it - tmp_drain));
    }

    quex::MemoryManager_free(source, E_MemoryObjectType_TEXT);
    return result;
}



#endif



#endif /* QUEX_INCLUDE_GUARD_Simple__utf8__LEXEME__CONVERTER_FROM_LEXEME_I                 */
