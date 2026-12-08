/* -*- C++ -*- vim: set syntax=cpp:
 * (C) 2005-2010 Frank-Rene Schaefer
 * ABSOLUTELY NO WARRANTY              */
#ifndef QUEX_INCLUDE_GUARD_LexerForC__ANALYZER__MEMBER__NAVIGATION_I
#define QUEX_INCLUDE_GUARD_LexerForC__ANALYZER__MEMBER__NAVIGATION_I

#include "lexical_analysis/lib/definitions"



 QUEX_TYPE_STREAM_POSITION  
LexerForC_MF_tell(struct LexerForC_tag* me)
{
    /* No 'undo terminating zero' -- we do not change the lexeme pointer here. */
    return (QUEX_TYPE_STREAM_POSITION)LexerForC_Buffer_tell(&me->buffer);
}

 void    
LexerForC_MF_seek(struct LexerForC_tag* me, const QUEX_TYPE_STREAM_POSITION CharacterIndex)
{
    QUEX_LexerForC_LEXEME_TERMINATING_ZERO_UNDO(&me->buffer);
    LexerForC_Buffer_seek(&me->buffer, (ptrdiff_t)CharacterIndex);
}

 void    
LexerForC_MF_seek_forward(struct LexerForC_tag* me, ptrdiff_t LexatomN)
{
    QUEX_LexerForC_LEXEME_TERMINATING_ZERO_UNDO(&me->buffer);
    LexerForC_Buffer_seek_forward(&me->buffer, (ptrdiff_t)LexatomN);
}

 void    
LexerForC_MF_seek_backward(struct LexerForC_tag* me, ptrdiff_t LexatomN)
{
    QUEX_LexerForC_LEXEME_TERMINATING_ZERO_UNDO(&me->buffer);
    LexerForC_Buffer_seek_backward(&me->buffer, (ptrdiff_t)LexatomN);
}

 void  
LexerForC_MF_undo(struct LexerForC_tag* me)
{
       me->counter._line_number_at_end   = me->counter._line_number_at_begin;
     me->counter._column_number_at_end = me->counter._column_number_at_begin;

    QUEX_LexerForC_LEXEME_TERMINATING_ZERO_UNDO(&me->buffer);

    me->buffer._read_p = me->buffer._lexeme_start_p;

    QUEX_LexerForC_LEXEME_TERMINATING_ZERO_SET(&me->buffer);
}

 void  
LexerForC_MF_undo_n(struct LexerForC_tag* me, ptrdiff_t DeltaN_Backward)
{
       me->counter._line_number_at_end   = me->counter._line_number_at_begin;
     me->counter._column_number_at_end = me->counter._column_number_at_begin;

    QUEX_LexerForC_LEXEME_TERMINATING_ZERO_UNDO(&me->buffer);

    me->buffer._read_p -= (ptrdiff_t)DeltaN_Backward;

    QUEX_LexerForC_LEXEME_TERMINATING_ZERO_SET(&me->buffer);

    __quex_assert(me->buffer._read_p >= me->buffer._lexeme_start_p);
}



#endif /* QUEX_INCLUDE_GUARD_LexerForC__ANALYZER__MEMBER__NAVIGATION_I */
