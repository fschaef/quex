#include <data/check.h>

void
Lexer_TEST_MODE_counter_on_arbitrary_lexeme(struct Lexer_tag* me, Lexer_lexatom_t* LexemeBegin, Lexer_lexatom_t* LexemeEnd)
{
#   define self (*me)
/*  'QUEX_GOTO_STATE' requires 'QUEX_LABEL_STATE_ROUTER' */
#   define QUEX_LABEL_STATE_ROUTER _26
    Lexer_lexatom_t    input                   = (Lexer_lexatom_t)(0x00);
    Lexer_goto_label_t target_state_else_index = (Lexer_goto_label_t)-1;
    Lexer_goto_label_t target_state_index      = (Lexer_goto_label_t)-1;
#ifdef QUEX_OPTION_DEBUG_SHOW_EXT
    Lexer_lexatom_t** position = (Lexer_lexatom_t**)0;
    const size_t        PositionRegisterN = 0;
#endif
    (void)me;
#ifdef QUEX_OPTION_DEBUG_SHOW_EXT
    (void)position; (void)PositionRegisterN;
#endif
    me->counter._column_number_at_begin = me->counter._column_number_at_end;    me->counter._line_number_at_begin = me->counter._line_number_at_end;    /* Allow LexemeBegin == LexemeEnd (e.g. END_OF_STREAM)
     * => Caller does not need to check
     * BUT, if so quit immediately after 'shift values'.
     */
    __quex_assert(LexemeBegin <= LexemeEnd);
    if( LexemeBegin == LexemeEnd ) {
        return;
    }
    me->buffer._read_p = LexemeBegin;
_1:
    /* (50 from BEFORE_ENTRY)  */
    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _12;


    __quex_debug_init_state("TEST_MODE:skip", 50);
switch( input ) {
case 0x0: goto _12;
case 0x9: goto _3;
case 0xA: goto _2;
case 0x61: case 0x62: case 0x63: case 0x64: goto _4;
case 0x78: goto _5;
default: goto _6;
}


    __quex_assert_no_passage();
_12:
    /* (DROP_OUT from 50)  */
goto _18;

    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_7:
    /* (DROP_OUT from 40)  */
goto _13;


    __quex_assert_no_passage();
_8:
    /* (DROP_OUT from 42)  */
goto _14;


    __quex_assert_no_passage();
_9:
    /* (DROP_OUT from 44)  */
goto _15;


    __quex_assert_no_passage();
_10:
    /* (DROP_OUT from 46)  */
goto _16;


    __quex_assert_no_passage();
_11:
    /* (DROP_OUT from 48)  */
goto _17;


    __quex_assert_no_passage();
_6:
    /* (48 from 50)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _11;


    __quex_debug_state(48);
goto _11;


    __quex_assert_no_passage();
_2:
    /* (40 from 50)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _7;


    __quex_debug_state(40);
goto _7;


    __quex_assert_no_passage();
_3:
    /* (42 from 50)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _8;


    __quex_debug_state(42);
goto _8;


    __quex_assert_no_passage();
_4:
    /* (44 from 50)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _9;


    __quex_debug_state(44);
goto _9;


    __quex_assert_no_passage();
_5:
    /* (46 from 50)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _10;


    __quex_debug_state(46);
goto _10;

    /* (*) Terminal states _______________________________________________________
     *
     * States that implement actions of the 'winner patterns.                     */
_13:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter (single step)>\n");
    me->counter._line_number_at_end += ((size_t)1); __quex_debug_counter();

    me->counter._column_number_at_end = (1); __quex_debug_counter();
    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _1;

_14:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter (single step)>\n");

self.counter._column_number_at_end -= 1;
self.counter._column_number_at_end &= ~ ((size_t)0x3);
self.counter._column_number_at_end += 4 + 1;


    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _1;

_15:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter (single step)>\n");
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();

    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _1;

_16:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter (single step)>\n");
    me->counter._column_number_at_end += ((size_t)4711); __quex_debug_counter();

    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _1;

_17:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter (single step)>\n");
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();

    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _1;

_18:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter exit>\n");
goto _0;

if(0) {
    /* Avoid unreferenced labels. */
    goto _13;
    goto _14;
    goto _15;
    goto _16;
    goto _17;
    goto _18;
}
_28: /* COUNT TERMINAL: BAD_LEXATOM */
;
_27: /* COUNT TERMINAL: FAILURE     */
goto _0;
_0:
/* Assert: lexeme in codec's character boundaries. */

     __quex_assert(me->buffer._read_p == LexemeEnd);
    me->buffer._lexeme_start_p = LexemeBegin;
    return;
    __quex_assert_no_passage();
    goto _26; /* prevent unused label */
_26:

#undef self


#undef QUEX_LABEL_STATE_ROUTER


     goto _26; /* in QUEX_GOTO_STATE       */
     goto _28; /* to BAD_LEXATOM           */

    /* Avoid compiler warning: 'Unused labels' */

    goto _27;
    (void)target_state_index;
    (void)target_state_else_index;
}
