
#include "easy/Easy.h"
#include "easy/lib/implementations.i"


#   line 6 "common.qx"

#include <easy/lib/extra/accumulator/Accumulator.i>

#   line 10 "easy/Easy.c"


Easy_Mode Easy_PROGRAM = {
    /* name               */ "PROGRAM",

    /* on_entry           */ Easy_PROGRAM_on_entry,
    /* on_exit            */ Easy_PROGRAM_on_exit,
#   if      defined(QUEX_OPTION_ASSERTS)
    /* has_base           */ Easy_PROGRAM_has_base,
    /* has_entry_from     */ Easy_PROGRAM_has_entry_from,
    /* has_exit_to        */ Easy_PROGRAM_has_exit_to,
#   endif
    {
    /* on_buffer_before_change */ Easy_PROGRAM_on_buffer_before_change,
    /* on_buffer_overflow      */ Easy_PROGRAM_on_buffer_overflow,
    /* aux                     */ (void*)0,
    },

    /* analyzer_function */ Easy_PROGRAM_analyzer_function
};
Easy_Mode Easy_STRING_READER = {
    /* name               */ "STRING_READER",

    /* on_entry           */ Easy_STRING_READER_on_entry,
    /* on_exit            */ Easy_STRING_READER_on_exit,
#   if      defined(QUEX_OPTION_ASSERTS)
    /* has_base           */ Easy_STRING_READER_has_base,
    /* has_entry_from     */ Easy_STRING_READER_has_entry_from,
    /* has_exit_to        */ Easy_STRING_READER_has_exit_to,
#   endif
    {
    /* on_buffer_before_change */ Easy_STRING_READER_on_buffer_before_change,
    /* on_buffer_overflow      */ Easy_STRING_READER_on_buffer_overflow,
    /* aux                     */ (void*)0,
    },

    /* analyzer_function */ Easy_STRING_READER_analyzer_function
};

#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Easy_tag*)me))
#define LexemeNull  (&Easy_LexemeNull)
#define FLUSH       return

void
Easy_PROGRAM_on_entry(struct Easy_tag* me, const Easy_Mode* FromMode) {
    (void)me;
    (void)FromMode;
#   ifdef QUEX_OPTION_ASSERTS
    Easy_PROGRAM.has_entry_from(FromMode);
#   endif

}

void
Easy_PROGRAM_on_exit(struct Easy_tag* me, const Easy_Mode* ToMode)  {
    (void)me;
    (void)ToMode;
#   ifdef QUEX_OPTION_ASSERTS
    Easy_PROGRAM.has_exit_to(ToMode);
#   endif

}



#ifdef QUEX_OPTION_ASSERTS
bool
Easy_PROGRAM_has_base(const Easy_Mode* Mode) {
    (void)Mode;
return false;
}

bool
Easy_PROGRAM_has_entry_from(const Easy_Mode* Mode) {
    (void)Mode;
if( Mode == &Easy_STRING_READER ) {

    return true;

    }

    else {
    return false;
    }
}

bool
Easy_PROGRAM_has_exit_to(const Easy_Mode* Mode) {
    (void)Mode;
if( Mode == &Easy_STRING_READER ) {

    return true;

    }

    else {
    return false;
    }
}
#endif    

void
Easy_PROGRAM_on_buffer_before_change(void* me /* 'aux' -> 'self' via 'me' */)
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Easy_tag*)me))


    const Easy_lexatom_t* BufferBegin = self.buffer.begin(&self.buffer);
    const Easy_lexatom_t* BufferEnd   = self.buffer.end(&self.buffer);
    (void)me; (void)BufferBegin; (void)BufferEnd;

}

 void
Easy_Buffer_print_overflow_message(Easy_Buffer* buffer); 

void
Easy_PROGRAM_on_buffer_overflow(void*  me /* 'aux' -> 'self' via 'me' */)
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Easy_tag*)me))

    const Easy_lexatom_t* LexemeBegin = self.buffer._lexeme_start_p;
    const Easy_lexatom_t* LexemeEnd   = self.buffer._read_p;
    const size_t             BufferSize  = (size_t)(self.buffer.size(&self.buffer)); 


    /* Try to double the size of the buffer, by default.                      */
    if( ! Easy_Buffer_nested_negotiate_extend(&self.buffer, 2.0) ) {
        Easy_MF_error_code_set_if_first(&self, E_Error_Buffer_Overflow_LexemeTooLong);
        Easy_Buffer_print_overflow_message(&self.buffer);
    }

    (void)me; (void)LexemeBegin; (void)LexemeEnd; (void)BufferSize;
}

void
Easy_STRING_READER_on_entry(struct Easy_tag* me, const Easy_Mode* FromMode) {
    (void)me;
    (void)FromMode;

#   line 68 "simple.qx"
#   ifdef QUEX_OPTION_ASSERTS
    Easy_STRING_READER.has_entry_from(FromMode);
#   endif
 self.accumulator.clear(&self.accumulator); 
#   line 165 "easy/Easy.c"

}

void
Easy_STRING_READER_on_exit(struct Easy_tag* me, const Easy_Mode* ToMode)  {
    (void)me;
    (void)ToMode;

#   line 69 "simple.qx"
#   ifdef QUEX_OPTION_ASSERTS
    Easy_STRING_READER.has_exit_to(ToMode);
#   endif
 
        self.accumulator.flush(&self.accumulator, QUEX_TKN_STRING); 
        self.send(&self, QUEX_TKN_QUOTE);
    
#   line 182 "easy/Easy.c"

}



#ifdef QUEX_OPTION_ASSERTS
bool
Easy_STRING_READER_has_base(const Easy_Mode* Mode) {
    (void)Mode;
return false;
}

bool
Easy_STRING_READER_has_entry_from(const Easy_Mode* Mode) {
    (void)Mode;
if( Mode == &Easy_PROGRAM ) {

    return true;

    }

    else {
    return false;
    }
}

bool
Easy_STRING_READER_has_exit_to(const Easy_Mode* Mode) {
    (void)Mode;
if( Mode == &Easy_PROGRAM ) {

    return true;

    }

    else {
    return false;
    }
}
#endif    

void
Easy_STRING_READER_on_buffer_before_change(void* me /* 'aux' -> 'self' via 'me' */)
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Easy_tag*)me))


    const Easy_lexatom_t* BufferBegin = self.buffer.begin(&self.buffer);
    const Easy_lexatom_t* BufferEnd   = self.buffer.end(&self.buffer);
    (void)me; (void)BufferBegin; (void)BufferEnd;

}

 void
Easy_Buffer_print_overflow_message(Easy_Buffer* buffer); 

void
Easy_STRING_READER_on_buffer_overflow(void*  me /* 'aux' -> 'self' via 'me' */)
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Easy_tag*)me))

    const Easy_lexatom_t* LexemeBegin = self.buffer._lexeme_start_p;
    const Easy_lexatom_t* LexemeEnd   = self.buffer._read_p;
    const size_t             BufferSize  = (size_t)(self.buffer.size(&self.buffer)); 


    /* Try to double the size of the buffer, by default.                      */
    if( ! Easy_Buffer_nested_negotiate_extend(&self.buffer, 2.0) ) {
        Easy_MF_error_code_set_if_first(&self, E_Error_Buffer_Overflow_LexemeTooLong);
        Easy_Buffer_print_overflow_message(&self.buffer);
    }

    (void)me; (void)LexemeBegin; (void)LexemeEnd; (void)BufferSize;
}
#undef self
#undef LexemeNull
#undef FLUSH

static void
Easy_PROGRAM_counter_on_arbitrary_lexeme(struct Easy_tag* me, Easy_lexatom_t* LexemeBegin, Easy_lexatom_t* LexemeEnd)
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Easy_tag*)me))
/*  'QUEX_GOTO_STATE' requires 'QUEX_LABEL_STATE_ROUTER' */
#   define QUEX_LABEL_STATE_ROUTER _46
    Easy_lexatom_t    input                   = (Easy_lexatom_t)(0x00);
    Easy_goto_label_t target_state_index      = (Easy_goto_label_t)-1;
    Easy_goto_label_t target_state_else_index = (Easy_goto_label_t)-1;
#ifdef QUEX_OPTION_DEBUG_SHOW_EXT
    Easy_lexatom_t** position = (Easy_lexatom_t**)0;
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
_29:
    /* (310 from BEFORE_ENTRY)  */
    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _36;


    __quex_debug_init_state("PROGRAM:skip", 310);
switch( input ) {
case 0x0: goto _36;
case 0x9: goto _31;
case 0xA: goto _30;
default: goto _32;
}


    __quex_assert_no_passage();
_36:
    /* (DROP_OUT from 310)  */
goto _40;

    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_33:
    /* (DROP_OUT from 304)  */
goto _37;


    __quex_assert_no_passage();
_34:
    /* (DROP_OUT from 306)  */
goto _38;


    __quex_assert_no_passage();
_35:
    /* (DROP_OUT from 308)  */
goto _39;


    __quex_assert_no_passage();
_30:
    /* (304 from 310)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _33;


    __quex_debug_state(304);
goto _33;


    __quex_assert_no_passage();
_31:
    /* (306 from 310)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _34;


    __quex_debug_state(306);
goto _34;


    __quex_assert_no_passage();
_32:
    /* (308 from 310)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _35;


    __quex_debug_state(308);
goto _35;

    /* (*) Terminal states _______________________________________________________
     *
     * States that implement actions of the 'winner patterns.                     */
_37:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter (single step)>\n");
    me->counter._line_number_at_end += ((size_t)1); __quex_debug_counter();

    me->counter._column_number_at_end = (1); __quex_debug_counter();
    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _29;

_38:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter (single step)>\n");

self.counter._column_number_at_end -= 1;
self.counter._column_number_at_end &= ~ ((size_t)0x3);
self.counter._column_number_at_end += 4 + 1;


    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _29;

_39:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter (single step)>\n");
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();

    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _29;

_40:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter exit>\n");
goto _28;

if(0) {
    /* Avoid unreferenced labels. */
    goto _37;
    goto _38;
    goto _39;
    goto _40;
}
_48: /* COUNT TERMINAL: BAD_LEXATOM */
;
_47: /* COUNT TERMINAL: FAILURE     */
goto _28;
_28:
/* Assert: lexeme in codec's character boundaries. */

     __quex_assert(me->buffer._read_p == LexemeEnd);
    me->buffer._lexeme_start_p = LexemeBegin;
    return;
    __quex_assert_no_passage();
    goto _46; /* prevent unused label */
_46:

#undef self


#undef QUEX_LABEL_STATE_ROUTER


     goto _46; /* in QUEX_GOTO_STATE       */
     goto _48; /* to BAD_LEXATOM           */

    /* Avoid compiler warning: 'Unused labels' */

    goto _47;
    (void)target_state_index;
    (void)target_state_else_index;
}

#include "easy/lib/buffer/Buffer"
#include "easy/lib/token/TokenQueue"

#ifdef    CONTINUE
#   undef CONTINUE
#endif
#define   CONTINUE do { goto _133; } while(0)

#ifdef    FLUSH
#   undef FLUSH
#endif
#define   FLUSH   do { goto _132; } while(0)

void  
Easy_PROGRAM_analyzer_function(struct Easy_tag* me) 
{
    /* NOTE: Different modes correspond to different analyzer functions. The 
     *       analyzer functions are all located inside the main class as static
     *       functions. That means, they are something like 'globals'. They 
     *       receive a pointer to the lexical analyzer, since static members do
     *       not have access to the 'this' pointer.                          */
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Easy_tag*)me))
#   define PROGRAM          (&Easy_PROGRAM)
#   define STRING_READER    (&Easy_STRING_READER)
/*  'QUEX_GOTO_STATE' requires 'QUEX_LABEL_STATE_ROUTER' */
#   define QUEX_LABEL_STATE_ROUTER _136

    /* Lexeme setup: 
     *
     * There is a temporary zero stored at the end of each lexeme, if the action 
     * references to the 'Lexeme'. 'LexemeNull' provides a reference to an empty
     * zero terminated string.                                                    */
#if defined(QUEX_OPTION_ASSERTS)
#   define Lexeme       Easy_access_Lexeme((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeBegin  Easy_access_LexemeBegin((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeL      Easy_access_LexemeL((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeEnd    Easy_access_LexemeEnd((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#else
#   define Lexeme       (me->buffer._lexeme_start_p)
#   define LexemeBegin  Lexeme
#   define LexemeL      ((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))
#   define LexemeEnd    me->buffer._read_p
#endif

#define LexemeNull      (&Easy_LexemeNull)
#define LineNEnd   me->counter._line_number_at_end
#define LineN      me->counter._line_number_at_begin
#define ColumnNEnd me->counter._column_number_at_end
#define ColumnN    me->counter._column_number_at_begin
    Easy_lexatom_t    input                   = (Easy_lexatom_t)(0x00);
    Easy_lexatom_t**  position                = 0x0;
    const size_t         PositionRegisterN       = (size_t)0;
    Easy_goto_label_t target_state_else_index = (Easy_goto_label_t)-1;
    Easy_goto_label_t target_state_index      = (Easy_goto_label_t)-1;
    E_LoadResult         load_result             = E_LoadResult_VOID;

    /* Post context positions do not have to be reset or initialized. If a state
     * is reached which is associated with 'end of post context' it is clear what
     * post context is meant. This results from the ways the state machine is 
     * constructed. Post context position's live cycle:
     *
     * (1)   unitialized (don't care)
     * (1.b) on buffer reload it may, or may not be adapted (don't care)
     * (2)   when a post context begin state is passed, then it is **SET** (now: take care)
     * (2.b) on buffer reload it **is adapted**.
     * (3)   when a terminal state of the post context is reached (which can only be reached
     *       for that particular post context), then the post context position is used
     *       to reset the input position.                                              */
#   if defined(QUEX_OPTION_ASSERTS)
    me->DEBUG_analyzer_function_at_entry = me->current_analyzer_function;
#   endif
_135:
    me->buffer._lexeme_start_p = me->buffer._read_p;
    QUEX_Easy_LEXEME_TERMINATING_ZERO_UNDO(&me->buffer);
_49:
    /* (376 from BEFORE_ENTRY) (376 from RELOAD_FORWARD)  */

    input = *(me->buffer._read_p);


    __quex_debug_init_state("PROGRAM:Core", 376);
switch( input ) {
case 0x0: goto _81;
case 0x9: case 0xA: 
case 0x20: goto _56;
case 0x22: goto _57;
case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: case 0x35: case 0x36: case 0x37: 
case 0x38: case 0x39: goto _55;
case 0x3B: goto _53;
case 0x3D: goto _52;
case 0x61: case 0x62: case 0x63: case 0x64: case 0x65: case 0x66: case 0x67: case 0x68: goto _54;
case 0x69: goto _58;
case 0x6A: case 0x6B: case 0x6C: case 0x6D: case 0x6E: case 0x6F: 
case 0x70: case 0x71: case 0x72: goto _54;
case 0x73: goto _59;
case 0x74: case 0x75: case 0x76: case 0x77: case 0x78: case 0x79: case 0x7A: goto _54;
case 0x7B: goto _50;
case 0x7D: goto _51;
default: goto _74;
}


    __quex_assert_no_passage();
_70:
    /* (DROP_OUT from 368) (DROP_OUT from 377) (DROP_OUT from 378) (DROP_OUT from 379) (DROP_OUT from 380) (DROP_OUT from 381) (DROP_OUT from 382)  */

goto _11;
_100:
    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_66:
    /* (DROP_OUT from 350)  */
goto _5;


    __quex_assert_no_passage();
_67:
    /* (DROP_OUT from 352)  */
goto _6;


    __quex_assert_no_passage();
_68:
    /* (DROP_OUT from 354)  */
goto _7;


    __quex_assert_no_passage();
_69:
    /* (DROP_OUT from 366)  */
goto _10;


    __quex_assert_no_passage();
_71:
    /* (DROP_OUT from 370)  */
goto _12;


    __quex_assert_no_passage();
_72:
    /* (DROP_OUT from 372)  */
goto _13;


    __quex_assert_no_passage();
_73:
    /* (DROP_OUT from 374)  */
goto _14;


    __quex_assert_no_passage();
_75:
    /* (DROP_OUT from 383)  */
goto _8;


    __quex_assert_no_passage();
_76:
    /* (DROP_OUT from 384)  */
goto _9;


    __quex_assert_no_passage();
_74:
    /* (DROP_OUT from 376)  */
    me->buffer._read_p = me->buffer._lexeme_start_p + 1;
goto _16;
    goto _100;


    __quex_assert_no_passage();
_96:
    /* (384 from RELOAD_FORWARD)  */
_103:
    input = *(me->buffer._read_p);


    __quex_debug_state(384);
if     ( input >= 0x7B )  goto _76;
else if( input >= 0x61 )  goto _54;
else if( input >= 0x1 )   goto _76;
else                      goto _97;


    __quex_assert_no_passage();
_65:
    /* (384 from 377)  */
    ++(me->buffer._read_p);

    goto _103;


    __quex_assert_no_passage();
_50:
    /* (350 from 376)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(350);
goto _66;


    __quex_assert_no_passage();
_51:
    /* (352 from 376)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(352);
goto _67;


    __quex_assert_no_passage();
_52:
    /* (354 from 376)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(354);
goto _68;


    __quex_assert_no_passage();
_53:
    /* (366 from 376)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(366);
goto _69;


    __quex_assert_no_passage();
_54:
    /* (368 from 384) (368 from 368) (368 from 376) (368 from 377) (368 from 378) (368 from 379) (368 from 380) (368 from 381) (368 from 382) (368 from 383)  */

    ++(me->buffer._read_p);

_110:
    input = *(me->buffer._read_p);


    __quex_debug_state(368);
if     ( input >= 0x7B )  goto _70;
else if( input >= 0x61 )  goto _54;
else if( input >= 0x1 )   goto _70;
else                      goto _78;


    __quex_assert_no_passage();
_77:
    /* (368 from RELOAD_FORWARD)  */
    goto _110;


    __quex_assert_no_passage();
_55:
    /* (370 from 376) (370 from 370)  */

    ++(me->buffer._read_p);

_113:
    input = *(me->buffer._read_p);


    __quex_debug_state(370);
if     ( input >= 0x3A )  goto _71;
else if( input >= 0x30 )  goto _55;
else if( input >= 0x1 )   goto _71;
else                      goto _80;


    __quex_assert_no_passage();
_79:
    /* (370 from RELOAD_FORWARD)  */
    goto _113;


    __quex_assert_no_passage();
_56:
    /* (372 from 376)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(372);
goto _72;


    __quex_assert_no_passage();
_57:
    /* (374 from 376)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(374);
goto _73;


    __quex_assert_no_passage();
_82:
    /* (377 from RELOAD_FORWARD)  */
_117:
    input = *(me->buffer._read_p);


    __quex_debug_state(377);
switch( input ) {
case 0x0: goto _83;
case 0x61: case 0x62: case 0x63: case 0x64: case 0x65: goto _54;
case 0x66: goto _65;
case 0x67: 
case 0x68: case 0x69: case 0x6A: case 0x6B: case 0x6C: case 0x6D: case 0x6E: case 0x6F: 
case 0x70: case 0x71: case 0x72: case 0x73: case 0x74: case 0x75: case 0x76: case 0x77: 
case 0x78: case 0x79: case 0x7A: goto _54;
default: goto _70;
}


    __quex_assert_no_passage();
_58:
    /* (377 from 376)  */
    ++(me->buffer._read_p);

    goto _117;


    __quex_assert_no_passage();
_84:
    /* (378 from RELOAD_FORWARD)  */
_119:
    input = *(me->buffer._read_p);


    __quex_debug_state(378);
switch( input ) {
case 0x0: goto _85;
case 0x61: case 0x62: case 0x63: case 0x64: case 0x65: case 0x66: case 0x67: 
case 0x68: case 0x69: case 0x6A: case 0x6B: case 0x6C: case 0x6D: case 0x6E: case 0x6F: 
case 0x70: case 0x71: case 0x72: case 0x73: goto _54;
case 0x74: goto _60;
case 0x75: case 0x76: case 0x77: case 0x78: case 0x79: case 0x7A: goto _54;
default: goto _70;
}


    __quex_assert_no_passage();
_59:
    /* (378 from 376)  */
    ++(me->buffer._read_p);

    goto _119;


    __quex_assert_no_passage();
_86:
    /* (379 from RELOAD_FORWARD)  */
_121:
    input = *(me->buffer._read_p);


    __quex_debug_state(379);
switch( input ) {
case 0x0: goto _87;
case 0x61: case 0x62: case 0x63: case 0x64: case 0x65: case 0x66: case 0x67: 
case 0x68: case 0x69: case 0x6A: case 0x6B: case 0x6C: case 0x6D: case 0x6E: case 0x6F: 
case 0x70: case 0x71: goto _54;
case 0x72: goto _61;
case 0x73: case 0x74: case 0x75: case 0x76: case 0x77: case 0x78: case 0x79: case 0x7A: goto _54;
default: goto _70;
}


    __quex_assert_no_passage();
_60:
    /* (379 from 378)  */
    ++(me->buffer._read_p);

    goto _121;


    __quex_assert_no_passage();
_88:
    /* (380 from RELOAD_FORWARD)  */
_123:
    input = *(me->buffer._read_p);


    __quex_debug_state(380);
switch( input ) {
case 0x0: goto _89;
case 0x61: case 0x62: case 0x63: case 0x64: case 0x65: case 0x66: case 0x67: 
case 0x68: case 0x69: case 0x6A: case 0x6B: case 0x6C: case 0x6D: case 0x6E: case 0x6F: 
case 0x70: case 0x71: case 0x72: case 0x73: case 0x74: goto _54;
case 0x75: goto _62;
case 0x76: case 0x77: case 0x78: case 0x79: case 0x7A: goto _54;
default: goto _70;
}


    __quex_assert_no_passage();
_61:
    /* (380 from 379)  */
    ++(me->buffer._read_p);

    goto _123;


    __quex_assert_no_passage();
_90:
    /* (381 from RELOAD_FORWARD)  */
_125:
    input = *(me->buffer._read_p);


    __quex_debug_state(381);
switch( input ) {
case 0x0: goto _91;
case 0x61: case 0x62: goto _54;
case 0x63: goto _63;
case 0x64: case 0x65: case 0x66: case 0x67: 
case 0x68: case 0x69: case 0x6A: case 0x6B: case 0x6C: case 0x6D: case 0x6E: case 0x6F: 
case 0x70: case 0x71: case 0x72: case 0x73: case 0x74: case 0x75: case 0x76: case 0x77: 
case 0x78: case 0x79: case 0x7A: goto _54;
default: goto _70;
}


    __quex_assert_no_passage();
_62:
    /* (381 from 380)  */
    ++(me->buffer._read_p);

    goto _125;


    __quex_assert_no_passage();
_92:
    /* (382 from RELOAD_FORWARD)  */
_127:
    input = *(me->buffer._read_p);


    __quex_debug_state(382);
switch( input ) {
case 0x0: goto _93;
case 0x61: case 0x62: case 0x63: case 0x64: case 0x65: case 0x66: case 0x67: 
case 0x68: case 0x69: case 0x6A: case 0x6B: case 0x6C: case 0x6D: case 0x6E: case 0x6F: 
case 0x70: case 0x71: case 0x72: case 0x73: goto _54;
case 0x74: goto _64;
case 0x75: case 0x76: case 0x77: case 0x78: case 0x79: case 0x7A: goto _54;
default: goto _70;
}


    __quex_assert_no_passage();
_63:
    /* (382 from 381)  */
    ++(me->buffer._read_p);

    goto _127;


    __quex_assert_no_passage();
_94:
    /* (383 from RELOAD_FORWARD)  */
_129:
    input = *(me->buffer._read_p);


    __quex_debug_state(383);
if     ( input >= 0x7B )  goto _75;
else if( input >= 0x61 )  goto _54;
else if( input >= 0x1 )   goto _75;
else                      goto _95;


    __quex_assert_no_passage();
_64:
    /* (383 from 382)  */
    ++(me->buffer._read_p);

    goto _129;

    /* (*) Terminal states _______________________________________________________
     *
     * States that implement actions of the 'winner patterns.                     */
_5:
    __quex_debug("* TERMINAL \"{\"\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();

{

#   line 44 "simple.qx"
 self.send(&self, QUEX_TKN_CURLY_BRACKET_O); FLUSH; 
#   line 968 "easy/Easy.c"

}
FLUSH;
_6:
    __quex_debug("* TERMINAL \"}\"\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();

{

#   line 45 "simple.qx"
self.send(&self, QUEX_TKN_CURLY_BRACKET_C);
return;

#   line 984 "easy/Easy.c"

}
FLUSH;
_7:
    __quex_debug("* TERMINAL \"=\"\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();

{

#   line 46 "simple.qx"
self.send(&self, QUEX_TKN_OP_ASSIGNMENT);
return;

#   line 1000 "easy/Easy.c"

}
FLUSH;
_8:
    __quex_debug("* TERMINAL struct\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)6); __quex_debug_counter();

{

#   line 47 "simple.qx"
self.send(&self, QUEX_TKN_STRUCT);
return;

#   line 1016 "easy/Easy.c"

}
FLUSH;
_9:
    __quex_debug("* TERMINAL if\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)2); __quex_debug_counter();

{

#   line 48 "simple.qx"
self.send(&self, QUEX_TKN_IF);
return;

#   line 1032 "easy/Easy.c"

}
FLUSH;
_10:
    __quex_debug("* TERMINAL \";\"\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();

{

#   line 49 "simple.qx"
self.send(&self, QUEX_TKN_SEMICOLON);
return;

#   line 1048 "easy/Easy.c"

}
FLUSH;
_11:
    __quex_debug("* TERMINAL [a-z]+\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))); __quex_debug_counter();

QUEX_Easy_LEXEME_TERMINATING_ZERO_SET(&me->buffer);
{

#   line 51 "simple.qx"
 self.send_string(&self, QUEX_TKN_IDENTIFIER, Lexeme); 
#   line 1063 "easy/Easy.c"

}
FLUSH;
_12:
    __quex_debug("* TERMINAL {P_NUMBER}\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))); __quex_debug_counter();

QUEX_Easy_LEXEME_TERMINATING_ZERO_SET(&me->buffer);
{

#   line 52 "simple.qx"
self.token_p(&self)->number = (size_t)atoi((const char*)(Lexeme));
self.send(&self, QUEX_TKN_NUMBER);

return;

#   line 1082 "easy/Easy.c"

}
FLUSH;
_13:
    __quex_debug("* TERMINAL [ \\t\\n]\n");
Easy_PROGRAM_counter_on_arbitrary_lexeme((struct Easy_tag*)me, LexemeBegin, (me->buffer._read_p));

{

#   line 54 "simple.qx"
 
#   line 1094 "easy/Easy.c"

}
FLUSH;
_14:
    __quex_debug("* TERMINAL {P_STRING_DELIMITER}\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();

{

#   line 56 "simple.qx"

        self.send(&self, QUEX_TKN_QUOTE);
        self.enter_mode(&self, STRING_READER);
        FLUSH;
    
#   line 1112 "easy/Easy.c"

}
FLUSH;
_15:
    __quex_debug("* TERMINAL BAD_LEXATOM\n");
Easy_PROGRAM_counter_on_arbitrary_lexeme((struct Easy_tag*)me, LexemeBegin, (me->buffer._read_p));

{
#define BadLexatom ((me->buffer._read_p > me->buffer._memory._front && me->buffer._read_p <= me->buffer.input.end_p) ? (me->buffer._read_p[-1]) : (Easy_lexatom_t)-1)
self.error_code_set_if_first(&self, E_Error_OnBadLexatom);
self.send(&self, QUEX_TKN_TERMINATION);
return;
#undef BadLexatom

}
    /* Bad lexatom detection FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_19:
    __quex_debug("* TERMINAL END_OF_STREAM\n");
Easy_PROGRAM_counter_on_arbitrary_lexeme((struct Easy_tag*)me, LexemeBegin, (me->buffer._read_p));

{

#   line 35 "simple.qx"
self.send_text(&self, QUEX_TKN_TERMINATION, LexemeNull, LexemeNull);
return;

#   line 1142 "easy/Easy.c"

}
    /* End of Stream FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_17:
    __quex_debug("* TERMINAL LOAD_FAILURE\n");
Easy_PROGRAM_counter_on_arbitrary_lexeme((struct Easy_tag*)me, LexemeBegin, (me->buffer._read_p));

{
self.error_code_set_if_first(&self, E_Error_OnLoadFailure);
self.send(&self, QUEX_TKN_TERMINATION);
return;

}
    /* Load failure FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_16:
    __quex_debug("* TERMINAL FAILURE\n");
Easy_PROGRAM_counter_on_arbitrary_lexeme((struct Easy_tag*)me, LexemeBegin, (me->buffer._read_p));

{
self.error_code_set_if_first(&self, E_Error_OnFailure);
self.send(&self, QUEX_TKN_TERMINATION);
return;

}
return;
_18:
    __quex_debug("* TERMINAL SKIP_RANGE_OPEN\n");
Easy_PROGRAM_counter_on_arbitrary_lexeme((struct Easy_tag*)me, LexemeBegin, (me->buffer._read_p));

{
#define Counter counter
self.error_code_set_if_first(&self, E_Error_OnSkipRangeOpen);
self.send(&self, QUEX_TKN_TERMINATION);
return;

}
    /* End of Stream appeared, while scanning for end of skip-range.
     */
return;
if(0) {
    /* Avoid unreferenced labels. */
    goto _5;
    goto _6;
    goto _7;
    goto _8;
    goto _9;
    goto _10;
    goto _11;
    goto _12;
    goto _13;
    goto _14;
    goto _15;
    goto _19;
    goto _17;
    goto _16;
    goto _18;
}
    __quex_assert_no_passage();
    goto _136; /* prevent unused label */
_136:
switch( target_state_index ) {
case 19: {
goto _19;}
case 49: {
goto _49;}
case 70: {
goto _70;}
case 71: {
goto _71;}
case 75: {
goto _75;}
case 76: {
goto _76;}
case 77: {
goto _77;}
case 79: {
goto _79;}
case 82: {
goto _82;}
case 84: {
goto _84;}
case 86: {
goto _86;}
case 88: {
goto _88;}
case 90: {
goto _90;}
case 92: {
goto _92;}
case 94: {
goto _94;}
case 96: {
goto _96;}
default: {
goto _96;}
}


    __quex_assert_no_passage();
_93:
    /* (RELOAD_FORWARD from 382)  */
    target_state_index = 92; target_state_else_index = 70;

_131:
if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _70;

_130:

    __quex_debug3("RELOAD_FORWARD: success->%i; failure->%i", 
                  (int)target_state_index, (int)target_state_else_index);
    __quex_assert(*(me->buffer._read_p) == QUEX_Easy_SETTING_BUFFER_LEXATOM_BUFFER_BORDER);
    
    __quex_debug_reload_before();                 
    /* Callbacks: 'on_buffer_before_change()' and 'on_buffer_overflow()'
     * are called during load process upon occurrence.                        */
    load_result = Easy_Buffer_load_forward(&me->buffer, (Easy_lexatom_t**)position, PositionRegisterN);
    __quex_debug_reload_after(load_result);

    switch( load_result ) {
    case E_LoadResult_DONE: {
        /* FallbackN must be maintained at any cost!                          */
        __quex_assert(   ! me->buffer.input.lexatom_index_begin
                      || ! me->buffer._lexeme_start_p
                      ||   me->buffer._lexeme_start_p - me->buffer.content_begin(&me->buffer) >= me->buffer._fallback_n);
        __quex_assert(   ! me->buffer.input.lexatom_index_begin
                      || ! me->buffer._read_p
                      ||   me->buffer._read_p        - me->buffer.content_begin(&me->buffer) >= me->buffer._fallback_n);
        { target_state_index = target_state_index; goto QUEX_LABEL_STATE_ROUTER; }      
    }
    case E_LoadResult_NO_MORE_DATA:   { target_state_index = target_state_else_index; goto QUEX_LABEL_STATE_ROUTER; } 
    case E_LoadResult_ENCODING_ERROR: goto _15;
    case E_LoadResult_OVERFLOW:       Easy_MF_error_code_set_if_first(me, E_Error_Buffer_Overflow_LexemeTooLong); FLUSH;
    default:                          __quex_assert(false);
    }


    __quex_assert_no_passage();
_78:
    /* (RELOAD_FORWARD from 368)  */
    target_state_index = 77; target_state_else_index = 70;

    goto _131;


    __quex_assert_no_passage();
_83:
    /* (RELOAD_FORWARD from 377)  */
    target_state_index = 82; target_state_else_index = 70;

    goto _131;


    __quex_assert_no_passage();
_85:
    /* (RELOAD_FORWARD from 378)  */
    target_state_index = 84; target_state_else_index = 70;

    goto _131;


    __quex_assert_no_passage();
_87:
    /* (RELOAD_FORWARD from 379)  */
    target_state_index = 86; target_state_else_index = 70;

    goto _131;


    __quex_assert_no_passage();
_89:
    /* (RELOAD_FORWARD from 380)  */
    target_state_index = 88; target_state_else_index = 70;

    goto _131;


    __quex_assert_no_passage();
_91:
    /* (RELOAD_FORWARD from 381)  */
    target_state_index = 90; target_state_else_index = 70;

    goto _131;


    __quex_assert_no_passage();
_80:
    /* (RELOAD_FORWARD from 370)  */
    target_state_index = 79; target_state_else_index = 71;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _71;

    goto _130;


    __quex_assert_no_passage();
_81:
    /* (RELOAD_FORWARD from 376)  */
    target_state_index = 49; target_state_else_index = 19;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _74;

    goto _130;


    __quex_assert_no_passage();
_95:
    /* (RELOAD_FORWARD from 383)  */
    target_state_index = 94; target_state_else_index = 75;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _75;

    goto _130;


    __quex_assert_no_passage();
_97:
    /* (RELOAD_FORWARD from 384)  */
    target_state_index = 96; target_state_else_index = 76;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _76;

    goto _130;

_132:
/* FLUSH: return after executing 'on_after_match' code. */
    return;


_133:
/* CONTINUE -- after executing 'on_after_match' code. */

_134:
/* CONTINUE -- without executing 'on_after_match' (e.g. on FAILURE). */


    /* Mode change = another function takes over the analysis.
     * => After mode change the analyzer function needs to be quit!
     * ASSERT: 'CONTINUE' after mode change is not allowed.                   */
    __quex_assert(   me->DEBUG_analyzer_function_at_entry 
                  == me->current_analyzer_function);


    if( Easy_TokenQueue_is_full(&self._token_queue) ) {
        return;
    }


goto _135;

    __quex_assert_no_passage();

    /* Following labels are referenced in macros. It cannot be detected
     * whether the macros are applied in user code or not. To avoid compiler.
     * warnings of unused labels, they are referenced in unreachable code.   */
    goto _132; /* in FLUSH                 */
    goto _133; /* in CONTINUE              */
    goto _134; /* in CONTINUE and skippers */

    goto _136; /* in QUEX_GOTO_STATE       */


    /* Prevent compiler warning 'unused variable'.                           */
    (void)Easy_LexemeNull;
    /* target_state_index and target_state_else_index appear when 
     * QUEX_GOTO_STATE is used without computed goto-s.                      */
    (void)target_state_index;
    (void)target_state_else_index;

#   undef Lexeme
#   undef LexemeBegin
#   undef LexemeEnd
#   undef LexemeNull
#   undef LexemeL
#undef ColumnN
#undef ColumnNEnd
#undef LineN
#undef LineNEnd
#   undef PROGRAM
#   undef STRING_READER
#   undef self
#   undef QUEX_LABEL_STATE_ROUTER
}
static void
Easy_STRING_READER_counter_on_arbitrary_lexeme(struct Easy_tag* me, Easy_lexatom_t* LexemeBegin, Easy_lexatom_t* LexemeEnd)
{
(void)me; (void)LexemeBegin; (void)LexemeEnd;
Easy_PROGRAM_counter_on_arbitrary_lexeme((struct Easy_tag*)me, LexemeBegin, (me->buffer._read_p));
}

#include "easy/lib/buffer/Buffer"
#include "easy/lib/token/TokenQueue"

#ifdef    CONTINUE
#   undef CONTINUE
#endif
#define   CONTINUE do { goto _161; } while(0)

#ifdef    FLUSH
#   undef FLUSH
#endif
#define   FLUSH   do { goto _160; } while(0)

void  
Easy_STRING_READER_analyzer_function(struct Easy_tag* me) 
{
    /* NOTE: Different modes correspond to different analyzer functions. The 
     *       analyzer functions are all located inside the main class as static
     *       functions. That means, they are something like 'globals'. They 
     *       receive a pointer to the lexical analyzer, since static members do
     *       not have access to the 'this' pointer.                          */
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Easy_tag*)me))
#   define PROGRAM          (&Easy_PROGRAM)
#   define STRING_READER    (&Easy_STRING_READER)
/*  'QUEX_GOTO_STATE' requires 'QUEX_LABEL_STATE_ROUTER' */
#   define QUEX_LABEL_STATE_ROUTER _164

    /* Lexeme setup: 
     *
     * There is a temporary zero stored at the end of each lexeme, if the action 
     * references to the 'Lexeme'. 'LexemeNull' provides a reference to an empty
     * zero terminated string.                                                    */
#if defined(QUEX_OPTION_ASSERTS)
#   define Lexeme       Easy_access_Lexeme((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeBegin  Easy_access_LexemeBegin((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeL      Easy_access_LexemeL((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeEnd    Easy_access_LexemeEnd((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#else
#   define Lexeme       (me->buffer._lexeme_start_p)
#   define LexemeBegin  Lexeme
#   define LexemeL      ((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))
#   define LexemeEnd    me->buffer._read_p
#endif

#define LexemeNull      (&Easy_LexemeNull)
#define LineNEnd   me->counter._line_number_at_end
#define LineN      me->counter._line_number_at_begin
#define ColumnNEnd me->counter._column_number_at_end
#define ColumnN    me->counter._column_number_at_begin
    Easy_lexatom_t    input                   = (Easy_lexatom_t)(0x00);
    Easy_lexatom_t**  position                = 0x0;
    const size_t         PositionRegisterN       = (size_t)0;
    Easy_goto_label_t target_state_else_index = (Easy_goto_label_t)-1;
    Easy_goto_label_t target_state_index      = (Easy_goto_label_t)-1;
    E_LoadResult         load_result             = E_LoadResult_VOID;

    /* Post context positions do not have to be reset or initialized. If a state
     * is reached which is associated with 'end of post context' it is clear what
     * post context is meant. This results from the ways the state machine is 
     * constructed. Post context position's live cycle:
     *
     * (1)   unitialized (don't care)
     * (1.b) on buffer reload it may, or may not be adapted (don't care)
     * (2)   when a post context begin state is passed, then it is **SET** (now: take care)
     * (2.b) on buffer reload it **is adapted**.
     * (3)   when a terminal state of the post context is reached (which can only be reached
     *       for that particular post context), then the post context position is used
     *       to reset the input position.                                              */
#   if defined(QUEX_OPTION_ASSERTS)
    me->DEBUG_analyzer_function_at_entry = me->current_analyzer_function;
#   endif
_163:
    me->buffer._lexeme_start_p = me->buffer._read_p;
    QUEX_Easy_LEXEME_TERMINATING_ZERO_UNDO(&me->buffer);
_137:
    /* (404 from BEFORE_ENTRY) (404 from RELOAD_FORWARD)  */

    input = *(me->buffer._read_p);


    __quex_debug_init_state("STRING_READER:Core", 404);
switch( input ) {
case 0x0: goto _146;
case 0x22: goto _140;
case 0x5C: goto _141;
default: goto _145;
}


    __quex_assert_no_passage();
_145:
    /* (DROP_OUT from 404) (DROP_OUT from 405)  */

    me->buffer._read_p = me->buffer._lexeme_start_p + 1;
goto _24;

    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_142:
    /* (DROP_OUT from 397)  */
goto _20;


    __quex_assert_no_passage();
_143:
    /* (DROP_OUT from 400)  */
goto _21;


    __quex_assert_no_passage();
_144:
    /* (DROP_OUT from 402)  */
goto _22;


    __quex_assert_no_passage();
_139:
    /* (400 from 405)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(400);
goto _143;


    __quex_assert_no_passage();
_140:
    /* (402 from 404)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(402);
goto _144;


    __quex_assert_no_passage();
_147:
    /* (405 from RELOAD_FORWARD)  */
_156:
    input = *(me->buffer._read_p);


    __quex_debug_state(405);
switch( input ) {
case 0x0: goto _148;
case 0x22: goto _138;
case 0x5C: goto _139;
default: goto _145;
}


    __quex_assert_no_passage();
_141:
    /* (405 from 404)  */
    ++(me->buffer._read_p);

    goto _156;


    __quex_assert_no_passage();
_138:
    /* (397 from 405)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(397);
goto _142;

    /* (*) Terminal states _______________________________________________________
     *
     * States that implement actions of the 'winner patterns.                     */
_20:
    __quex_debug("* TERMINAL {P_BACKSLASHED_STRING_DELIMITER}\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)2); __quex_debug_counter();

QUEX_Easy_LEXEME_TERMINATING_ZERO_SET(&me->buffer);
{

#   line 74 "simple.qx"
 self.accumulator.add(&self.accumulator, Lexeme, LexemeEnd); 
#   line 1631 "easy/Easy.c"

}
FLUSH;
_21:
    __quex_debug("* TERMINAL {P_BACKSLASHED_BACKSLASH}\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)2); __quex_debug_counter();

QUEX_Easy_LEXEME_TERMINATING_ZERO_SET(&me->buffer);
{

#   line 75 "simple.qx"
 self.accumulator.add(&self.accumulator, Lexeme, LexemeEnd); 
#   line 1646 "easy/Easy.c"

}
FLUSH;
_22:
    __quex_debug("* TERMINAL {P_STRING_DELIMITER}\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();

{

#   line 77 "simple.qx"
 self.enter_mode(&self, PROGRAM); return; 
#   line 1660 "easy/Easy.c"

}
FLUSH;
_23:
    __quex_debug("* TERMINAL BAD_LEXATOM\n");
Easy_STRING_READER_counter_on_arbitrary_lexeme((struct Easy_tag*)me, LexemeBegin, (me->buffer._read_p));

{
#define BadLexatom ((me->buffer._read_p > me->buffer._memory._front && me->buffer._read_p <= me->buffer.input.end_p) ? (me->buffer._read_p[-1]) : (Easy_lexatom_t)-1)
self.error_code_set_if_first(&self, E_Error_OnBadLexatom);
self.send(&self, QUEX_TKN_TERMINATION);
return;
#undef BadLexatom

}
    /* Bad lexatom detection FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_27:
    __quex_debug("* TERMINAL END_OF_STREAM\n");
Easy_STRING_READER_counter_on_arbitrary_lexeme((struct Easy_tag*)me, LexemeBegin, (me->buffer._read_p));

{

#   line 35 "simple.qx"
self.send_text(&self, QUEX_TKN_TERMINATION, LexemeNull, LexemeNull);
return;

#   line 1690 "easy/Easy.c"

}
    /* End of Stream FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_25:
    __quex_debug("* TERMINAL LOAD_FAILURE\n");
Easy_STRING_READER_counter_on_arbitrary_lexeme((struct Easy_tag*)me, LexemeBegin, (me->buffer._read_p));

{
self.error_code_set_if_first(&self, E_Error_OnLoadFailure);
self.send(&self, QUEX_TKN_TERMINATION);
return;

}
    /* Load failure FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_24:
    __quex_debug("* TERMINAL FAILURE\n");
Easy_STRING_READER_counter_on_arbitrary_lexeme((struct Easy_tag*)me, LexemeBegin, (me->buffer._read_p));

QUEX_Easy_LEXEME_TERMINATING_ZERO_SET(&me->buffer);
{

#   line 79 "simple.qx"
self.error_code_set_if_first(&self, E_Error_OnFailure);

        self.accumulator.add(&self.accumulator, Lexeme, LexemeEnd); 
        self.error_code_clear_this(&self, E_Error_OnFailure);
    
#   line 1724 "easy/Easy.c"

}
return;
_26:
    __quex_debug("* TERMINAL SKIP_RANGE_OPEN\n");
Easy_STRING_READER_counter_on_arbitrary_lexeme((struct Easy_tag*)me, LexemeBegin, (me->buffer._read_p));

{
#define Counter counter
self.error_code_set_if_first(&self, E_Error_OnSkipRangeOpen);
self.send(&self, QUEX_TKN_TERMINATION);
return;

}
    /* End of Stream appeared, while scanning for end of skip-range.
     */
return;
if(0) {
    /* Avoid unreferenced labels. */
    goto _20;
    goto _21;
    goto _22;
    goto _23;
    goto _27;
    goto _25;
    goto _24;
    goto _26;
}
    __quex_assert_no_passage();
    goto _164; /* prevent unused label */
_164:
switch( target_state_index ) {
case 27: {
goto _27;}
case 137: {
goto _137;}
case 145: {
goto _145;}
case 147: {
goto _147;}
default: {
goto _147;}
}


    __quex_assert_no_passage();
_148:
    /* (RELOAD_FORWARD from 405)  */
    target_state_index = 147; target_state_else_index = 145;

_159:
if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _145;



    __quex_debug3("RELOAD_FORWARD: success->%i; failure->%i", 
                  (int)target_state_index, (int)target_state_else_index);
    __quex_assert(*(me->buffer._read_p) == QUEX_Easy_SETTING_BUFFER_LEXATOM_BUFFER_BORDER);
    
    __quex_debug_reload_before();                 
    /* Callbacks: 'on_buffer_before_change()' and 'on_buffer_overflow()'
     * are called during load process upon occurrence.                        */
    load_result = Easy_Buffer_load_forward(&me->buffer, (Easy_lexatom_t**)position, PositionRegisterN);
    __quex_debug_reload_after(load_result);

    switch( load_result ) {
    case E_LoadResult_DONE: {
        /* FallbackN must be maintained at any cost!                          */
        __quex_assert(   ! me->buffer.input.lexatom_index_begin
                      || ! me->buffer._lexeme_start_p
                      ||   me->buffer._lexeme_start_p - me->buffer.content_begin(&me->buffer) >= me->buffer._fallback_n);
        __quex_assert(   ! me->buffer.input.lexatom_index_begin
                      || ! me->buffer._read_p
                      ||   me->buffer._read_p        - me->buffer.content_begin(&me->buffer) >= me->buffer._fallback_n);
        { target_state_index = target_state_index; goto QUEX_LABEL_STATE_ROUTER; }      
    }
    case E_LoadResult_NO_MORE_DATA:   { target_state_index = target_state_else_index; goto QUEX_LABEL_STATE_ROUTER; } 
    case E_LoadResult_ENCODING_ERROR: goto _23;
    case E_LoadResult_OVERFLOW:       Easy_MF_error_code_set_if_first(me, E_Error_Buffer_Overflow_LexemeTooLong); FLUSH;
    default:                          __quex_assert(false);
    }


    __quex_assert_no_passage();
_146:
    /* (RELOAD_FORWARD from 404)  */
    target_state_index = 137; target_state_else_index = 27;

    goto _159;

_160:
/* FLUSH: return after executing 'on_after_match' code. */
    return;


_161:
/* CONTINUE -- after executing 'on_after_match' code. */

_162:
/* CONTINUE -- without executing 'on_after_match' (e.g. on FAILURE). */


    /* Mode change = another function takes over the analysis.
     * => After mode change the analyzer function needs to be quit!
     * ASSERT: 'CONTINUE' after mode change is not allowed.                   */
    __quex_assert(   me->DEBUG_analyzer_function_at_entry 
                  == me->current_analyzer_function);


    if( Easy_TokenQueue_is_full(&self._token_queue) ) {
        return;
    }


goto _163;

    __quex_assert_no_passage();

    /* Following labels are referenced in macros. It cannot be detected
     * whether the macros are applied in user code or not. To avoid compiler.
     * warnings of unused labels, they are referenced in unreachable code.   */
    goto _160; /* in FLUSH                 */
    goto _161; /* in CONTINUE              */
    goto _162; /* in CONTINUE and skippers */

    goto _164; /* in QUEX_GOTO_STATE       */


    /* Prevent compiler warning 'unused variable'.                           */
    (void)Easy_LexemeNull;
    /* target_state_index and target_state_else_index appear when 
     * QUEX_GOTO_STATE is used without computed goto-s.                      */
    (void)target_state_index;
    (void)target_state_else_index;

#   undef Lexeme
#   undef LexemeBegin
#   undef LexemeEnd
#   undef LexemeNull
#   undef LexemeL
#undef ColumnN
#undef ColumnNEnd
#undef LineN
#undef LineNEnd
#   undef PROGRAM
#   undef STRING_READER
#   undef self
#   undef QUEX_LABEL_STATE_ROUTER
}


#include "easy/Easy-token_ids.h"




void
Easy_member_functions_assign(struct Easy_tag* me)
{
    me->reset = Easy_MF_reset;
    me->reset_file_name = Easy_MF_reset_file_name;
    me->reset_ByteLoader = Easy_MF_reset_ByteLoader;
    me->reset_memory = Easy_MF_reset_memory;
    me->include_push_file_name = Easy_MF_include_push_file_name;
    me->include_push_ByteLoader = Easy_MF_include_push_ByteLoader;
    me->include_push_memory = Easy_MF_include_push_memory;
    me->include_pop = Easy_MF_include_pop;
    me->include_stack_delete = Easy_MF_include_stack_delete;
    me->include_detect_recursion = Easy_MF_include_detect_recursion;
    me->run = Easy_MF_run;
    me->receive = Easy_MF_receive;
    me->token_p = Easy_MF_token_p;
    me->send = Easy_MF_send;
    me->send_n = Easy_MF_send_n;
    me->send_text = Easy_MF_send_text;
    me->send_string = Easy_MF_send_string;
    me->mode = Easy_MF_mode;
    me->set_mode_brutally = Easy_MF_set_mode_brutally;
    me->enter_mode = Easy_MF_enter_mode;
    me->pop_mode = Easy_MF_pop_mode;
    me->pop_drop_mode = Easy_MF_pop_drop_mode;
    me->push_mode = Easy_MF_push_mode;
    me->line_number = Easy_MF_line_number;
    me->line_number_at_begin = Easy_MF_line_number_at_begin;
    me->line_number_at_end = Easy_MF_line_number_at_end;
    me->line_number_set = Easy_MF_line_number_set;
    me->column_number = Easy_MF_column_number;
    me->column_number_at_begin = Easy_MF_column_number_at_begin;
    me->column_number_at_end = Easy_MF_column_number_at_end;
    me->column_number_set = Easy_MF_column_number_set;
    me->version = Easy_MF_version;
    me->print_this = Easy_MF_print_this;
    me->input_name = Easy_MF_input_name;
    me->input_name_set = Easy_MF_input_name_set;
    me->tell = Easy_MF_tell;
    me->seek = Easy_MF_seek;
    me->seek_forward = Easy_MF_seek_forward;
    me->seek_backward = Easy_MF_seek_backward;
    me->undo = Easy_MF_undo;
    me->undo_n = Easy_MF_undo_n;
    me->byte_order_reversion = Easy_MF_byte_order_reversion;
    me->byte_order_reversion_set = Easy_MF_byte_order_reversion_set;
    me->error_code_clear = Easy_MF_error_code_clear;
    me->error_code_clear_this = Easy_MF_error_code_clear_this;
    me->error_code_is_void = Easy_MF_error_code_is_void;
    me->error_code_set_void = Easy_MF_error_code_set_void;
    me->error_code_set_if_first = Easy_MF_error_code_set_if_first;
    me->collect_user_memory = Easy_MF_collect_user_memory;
    me->resources_absent_mark = Easy_MF_resources_absent_mark;
    me->resources_absent = Easy_MF_resources_absent;
}


bool
Easy_user_constructor(struct Easy_tag* me)
{
    (void)me;

#define self  (*(struct Easy_tag*)me)
/* START: User's constructor extensions _______________________________________*/

#   line 12 "common.qx"

    if( ! Easy_Accumulator_construct(&me->accumulator, me) ) {
        return false;
    }

#   line 1952 "easy/Easy.c"

/* END: _______________________________________________________________________*/
#undef self
    return true;
}

void
Easy_user_destructor(struct Easy_tag* me)
{
    (void)me;

#define self  (*(struct Easy_tag*)me)
/* START: User's constructor extensions _______________________________________*/

#   line 17 "common.qx"

    Easy_Accumulator_destruct(&me->accumulator);

#   line 1971 "easy/Easy.c"

/* END: _______________________________________________________________________*/
#undef self
}

bool
Easy_user_reset(struct Easy_tag* me)
{
    (void)me;

#define self  (*(struct Easy_tag*)me)
/* START: User's 'reset' ______________________________________________________*/

/* END: _______________________________________________________________________*/
#undef self
    return true;
}

void
Easy_user_print(struct Easy_tag* me)
{
    (void)me;

#define self  (*(struct Easy_tag*)me)
/* START: User's constructor extensions _______________________________________*/

#   line 20 "common.qx"

    Easy_Accumulator_print_this(&me->accumulator);

#   line 2002 "easy/Easy.c"

/* END: _______________________________________________________________________*/
#undef self
}

bool
Easy_user_memento_pack(struct Easy_tag* me, 
                             const char*         InputName, 
                             Easy_Memento* memento) 
{
    (void)me; (void)memento; (void)InputName;

#define self  (*(struct Easy_tag*)me)
/* START: User's memento 'pack' _______________________________________________*/

/* END: _______________________________________________________________________*/
#undef self
    return true;
}

void
Easy_user_memento_unpack(struct Easy_tag*  me, 
                               Easy_Memento*  memento)
{
    (void)me; (void)memento;

#define self  (*(struct Easy_tag*)me)
/* START: User's memento 'unpack' _____________________________________________*/

/* END: _______________________________________________________________________*/
#undef self
}

const char*
Easy_map_token_id_to_name(const Easy_token_id_t TokenID)
/* NOTE: This function is not element of the token namespace, since the token
 *       identifiers are lied to the generated lexical analyzer. The token class
 *       may be used over multiple lexical analyzers.                         */
{
   switch( TokenID ) {
   default: {
       return "<NUMERIC VALUE OF TOKEN-ID UNDEFINED>";
   }

   case QUEX_TKN_TERMINATION:    return "<TERMINATION>";
   case QUEX_TKN_UNINITIALIZED:  return "<UNINITIALIZED>";

   case QUEX_TKN_BRACKET_C:       return "BRACKET_C";
   case QUEX_TKN_BRACKET_O:       return "BRACKET_O";
   case QUEX_TKN_CURLY_BRACKET_C: return "CURLY_BRACKET_C";
   case QUEX_TKN_CURLY_BRACKET_O: return "CURLY_BRACKET_O";
   case QUEX_TKN_IDENTIFIER:      return "IDENTIFIER";
   case QUEX_TKN_IF:              return "IF";
   case QUEX_TKN_NUMBER:          return "NUMBER";
   case QUEX_TKN_OP_ASSIGNMENT:   return "OP_ASSIGNMENT";
   case QUEX_TKN_QUOTE:           return "QUOTE";
   case QUEX_TKN_SEMICOLON:       return "SEMICOLON";
   case QUEX_TKN_STRING:          return "STRING";
   case QUEX_TKN_STRUCT:          return "STRUCT";


   }
}





