#include <data/check.h>

void
Lexer_TEST_MODE_counter_on_arbitrary_lexeme(struct Lexer_tag* me, Lexer_lexatom_t* LexemeBegin, Lexer_lexatom_t* LexemeEnd)
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Lexer_tag*)me))
/*  'QUEX_GOTO_STATE' requires 'QUEX_LABEL_STATE_ROUTER' */
#   define QUEX_LABEL_STATE_ROUTER _51
    Lexer_lexatom_t    input                   = (Lexer_lexatom_t)(0x00);
    Lexer_lexatom_t*   position[1]             = { 0};
    const size_t         PositionRegisterN       = (size_t)1;
    Lexer_goto_label_t target_state_index      = (Lexer_goto_label_t)-1;
    Lexer_goto_label_t target_state_else_index = (Lexer_goto_label_t)-1;
    (void)position; (void)PositionRegisterN;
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

if( me->buffer._read_p == LexemeEnd ) goto _21;


    __quex_debug_init_state("TEST_MODE:skip", 50);
switch( input ) {
case 0x0: goto _21;
case 0x9: goto _3;
case 0xA: goto _2;
case 0x61: case 0x62: case 0x63: case 0x64: goto _4;
case 0x78: goto _5;
case 0x80: case 0x81: case 0x82: case 0x83: case 0x84: case 0x85: case 0x86: case 0x87: 
case 0x88: case 0x89: case 0x8A: case 0x8B: case 0x8C: case 0x8D: case 0x8E: case 0x8F: 
case 0x90: case 0x91: case 0x92: case 0x93: case 0x94: case 0x95: case 0x96: case 0x97: 
case 0x98: case 0x99: case 0x9A: case 0x9B: case 0x9C: case 0x9D: case 0x9E: case 0x9F: 
case 0xA0: case 0xA1: case 0xA2: case 0xA3: case 0xA4: case 0xA5: case 0xA6: case 0xA7: 
case 0xA8: case 0xA9: case 0xAA: case 0xAB: case 0xAC: case 0xAD: case 0xAE: case 0xAF: 
case 0xB0: case 0xB1: case 0xB2: case 0xB3: case 0xB4: case 0xB5: case 0xB6: case 0xB7: 
case 0xB8: case 0xB9: case 0xBA: case 0xBB: case 0xBC: case 0xBD: case 0xBE: case 0xBF: goto _7;
case 0xC0: case 0xC1: goto _21;
case 0xC2: case 0xC3: case 0xC4: case 0xC5: case 0xC6: case 0xC7: 
case 0xC8: case 0xC9: case 0xCA: case 0xCB: case 0xCC: case 0xCD: case 0xCE: case 0xCF: 
case 0xD0: case 0xD1: case 0xD2: case 0xD3: case 0xD4: case 0xD5: case 0xD6: case 0xD7: 
case 0xD8: case 0xD9: case 0xDA: case 0xDB: case 0xDC: case 0xDD: case 0xDE: case 0xDF: goto _14;
case 0xE0: goto _8;
case 0xE1: case 0xE2: case 0xE3: case 0xE4: case 0xE5: case 0xE6: case 0xE7: 
case 0xE8: case 0xE9: case 0xEA: case 0xEB: case 0xEC: case 0xED: case 0xEE: case 0xEF: goto _12;
case 0xF0: goto _9;
case 0xF1: case 0xF2: case 0xF3: goto _10;
case 0xF4: goto _11;
case 0xF5: case 0xF6: case 0xF7: 
case 0xF8: case 0xF9: case 0xFA: case 0xFB: case 0xFC: case 0xFD: goto _21;
case 0xFE: case 0xFF: goto _7;
default: goto _6;
}


    __quex_assert_no_passage();
_23:
    /* (DROP_OUT from 55) (DROP_OUT from 58) (DROP_OUT from 59) (DROP_OUT from 60)  */

    me->buffer._read_p -= 1;
goto _30;
_32:
    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_16:
    /* (DROP_OUT from 40)  */
goto _25;


    __quex_assert_no_passage();
_17:
    /* (DROP_OUT from 42)  */
goto _26;


    __quex_assert_no_passage();
_18:
    /* (DROP_OUT from 44)  */
goto _27;


    __quex_assert_no_passage();
_19:
    /* (DROP_OUT from 46)  */
goto _28;


    __quex_assert_no_passage();
_20:
    /* (DROP_OUT from 48)  */
goto _29;


    __quex_assert_no_passage();
_21:
    /* (DROP_OUT from 50)  */
goto _30;


    __quex_assert_no_passage();
_22:
    /* (DROP_OUT from 51)  */
goto _34;


    __quex_assert_no_passage();
_24:
    /* (DROP_OUT from 62) (DROP_OUT from 64)  */
    __quex_assert(position[0] != (void*)0);
    me->buffer._read_p = position[0];
goto _30;
    goto _32;


    __quex_assert_no_passage();
_15:
    /* (64 from 62) (64 from 55)  */
_36:
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(64);
if     ( input >= 0xC0 )  goto _7;
else if( input >= 0x80 )  goto _6;
else if( input >= 0x1 )   goto _7;
else                      goto _24;


    __quex_assert_no_passage();
_14:
    /* (64 from 50)  */
    position[0] = me->buffer._read_p; __quex_debug("position[0] = input_p;\n");

    goto _36;


    __quex_assert_no_passage();
_2:
    /* (40 from 50)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _16;


    __quex_debug_state(40);
goto _16;


    __quex_assert_no_passage();
_3:
    /* (42 from 50)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _17;


    __quex_debug_state(42);
goto _17;


    __quex_assert_no_passage();
_4:
    /* (44 from 50)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _18;


    __quex_debug_state(44);
goto _18;


    __quex_assert_no_passage();
_5:
    /* (46 from 50)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _19;


    __quex_debug_state(46);
goto _19;


    __quex_assert_no_passage();
_6:
    /* (48 from 64) (48 from 50)  */

    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _20;


    __quex_debug_state(48);
goto _20;


    __quex_assert_no_passage();
_7:
    /* (51 from 64) (51 from 50) (51 from 55) (51 from 58) (51 from 59) (51 from 60) (51 from 62)  */

    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(51);
goto _22;


    __quex_assert_no_passage();
_8:
    /* (55 from 50)  */
    position[0] = me->buffer._read_p; __quex_debug("position[0] = input_p;\n");

    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(55);
if     ( input >= 0xC0 )  goto _7;
else if( input >= 0xA0 )  goto _15;
else if( input >= 0x80 )  goto _23;
else if( input >= 0x1 )   goto _7;
else                      goto _23;


    __quex_assert_no_passage();
_9:
    /* (58 from 50)  */
    position[0] = me->buffer._read_p; __quex_debug("position[0] = input_p;\n");

    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(58);
if     ( input >= 0xC0 )  goto _7;
else if( input >= 0x90 )  goto _13;
else if( input >= 0x80 )  goto _23;
else if( input >= 0x1 )   goto _7;
else                      goto _23;


    __quex_assert_no_passage();
_10:
    /* (59 from 50)  */
    position[0] = me->buffer._read_p; __quex_debug("position[0] = input_p;\n");

    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(59);
if     ( input >= 0xC0 )  goto _7;
else if( input >= 0x80 )  goto _13;
else if( input >= 0x1 )   goto _7;
else                      goto _23;


    __quex_assert_no_passage();
_11:
    /* (60 from 50)  */
    position[0] = me->buffer._read_p; __quex_debug("position[0] = input_p;\n");

    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(60);
if     ( input >= 0xC0 )  goto _7;
else if( input >= 0x90 )  goto _23;
else if( input >= 0x80 )  goto _13;
else if( input >= 0x1 )   goto _7;
else                      goto _23;


    __quex_assert_no_passage();
_13:
    /* (62 from 59) (62 from 60) (62 from 58)  */
_50:
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(62);
if     ( input >= 0xC0 )  goto _7;
else if( input >= 0x80 )  goto _15;
else if( input >= 0x1 )   goto _7;
else                      goto _24;


    __quex_assert_no_passage();
_12:
    /* (62 from 50)  */
    position[0] = me->buffer._read_p; __quex_debug("position[0] = input_p;\n");

    goto _50;

    /* (*) Terminal states _______________________________________________________
     *
     * States that implement actions of the 'winner patterns.                     */
_25:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter (single step)>\n");
    me->counter._line_number_at_end += ((size_t)1); __quex_debug_counter();

    me->counter._column_number_at_end = (1); __quex_debug_counter();
    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _1;

_26:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter (single step)>\n");

self.counter._column_number_at_end -= 1;
self.counter._column_number_at_end -= (self.counter._column_number_at_end % (4));
self.counter._column_number_at_end += 4 + 1;


    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _1;

_27:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter (single step)>\n");
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();

    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _1;

_28:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter (single step)>\n");
    me->counter._column_number_at_end += ((size_t)4711); __quex_debug_counter();

    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _1;

_29:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter (single step)>\n");
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();

    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _1;

_30:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter exit>\n");
goto _0;

if(0) {
    /* Avoid unreferenced labels. */
    goto _25;
    goto _26;
    goto _27;
    goto _28;
    goto _29;
    goto _30;
}
_34: /* COUNT TERMINAL: BAD_LEXATOM */
;
_52: /* COUNT TERMINAL: FAILURE     */
goto _0;
_0:
/* Assert: lexeme in codec's character boundaries. */

     __quex_assert(me->buffer._read_p == LexemeEnd);
    me->buffer._lexeme_start_p = LexemeBegin;
    return;
    __quex_assert_no_passage();
    goto _51; /* prevent unused label */
_51:

#undef self


#undef QUEX_LABEL_STATE_ROUTER


     goto _51; /* in QUEX_GOTO_STATE       */
     goto _34; /* to BAD_LEXATOM           */

    /* Avoid compiler warning: 'Unused labels' */

    goto _52;
    (void)target_state_index;
    (void)target_state_else_index;
}
