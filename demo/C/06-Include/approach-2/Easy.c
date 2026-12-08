
#include "approach-2/Easy.h"
#include "approach-2/lib/implementations.i"



Easy_Mode Easy_MAIN = {
    /* name               */ "MAIN",

    /* on_entry           */ Easy_MAIN_on_entry,
    /* on_exit            */ Easy_MAIN_on_exit,
#   if      defined(QUEX_OPTION_ASSERTS)
    /* has_base           */ Easy_MAIN_has_base,
    /* has_entry_from     */ Easy_MAIN_has_entry_from,
    /* has_exit_to        */ Easy_MAIN_has_exit_to,
#   endif
    {
    /* on_buffer_before_change */ Easy_MAIN_on_buffer_before_change,
    /* on_buffer_overflow      */ Easy_MAIN_on_buffer_overflow,
    /* aux                     */ (void*)0,
    },

    /* analyzer_function */ Easy_MAIN_analyzer_function
};
Easy_Mode Easy_FIND_INCLUDE_NAME = {
    /* name               */ "FIND_INCLUDE_NAME",

    /* on_entry           */ Easy_FIND_INCLUDE_NAME_on_entry,
    /* on_exit            */ Easy_FIND_INCLUDE_NAME_on_exit,
#   if      defined(QUEX_OPTION_ASSERTS)
    /* has_base           */ Easy_FIND_INCLUDE_NAME_has_base,
    /* has_entry_from     */ Easy_FIND_INCLUDE_NAME_has_entry_from,
    /* has_exit_to        */ Easy_FIND_INCLUDE_NAME_has_exit_to,
#   endif
    {
    /* on_buffer_before_change */ Easy_FIND_INCLUDE_NAME_on_buffer_before_change,
    /* on_buffer_overflow      */ Easy_FIND_INCLUDE_NAME_on_buffer_overflow,
    /* aux                     */ (void*)0,
    },

    /* analyzer_function */ Easy_FIND_INCLUDE_NAME_analyzer_function
};

#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Easy_tag*)me))
#define LexemeNull  (&Easy_LexemeNull)
#define FLUSH       return

void
Easy_MAIN_on_entry(struct Easy_tag* me, const Easy_Mode* FromMode) {
    (void)me;
    (void)FromMode;
#   ifdef QUEX_OPTION_ASSERTS
    Easy_MAIN.has_entry_from(FromMode);
#   endif

}

void
Easy_MAIN_on_exit(struct Easy_tag* me, const Easy_Mode* ToMode)  {
    (void)me;
    (void)ToMode;
#   ifdef QUEX_OPTION_ASSERTS
    Easy_MAIN.has_exit_to(ToMode);
#   endif

}



#ifdef QUEX_OPTION_ASSERTS
bool
Easy_MAIN_has_base(const Easy_Mode* Mode) {
    (void)Mode;
return false;
}

bool
Easy_MAIN_has_entry_from(const Easy_Mode* Mode) {
    (void)Mode;
if( Mode == &Easy_MAIN ) {

    return true;

    }

    else if( Mode == &Easy_FIND_INCLUDE_NAME ) {

    return true;

    }

    else {
    return false;
    }
}

bool
Easy_MAIN_has_exit_to(const Easy_Mode* Mode) {
    (void)Mode;
if( Mode == &Easy_MAIN ) {

    return true;

    }

    else if( Mode == &Easy_FIND_INCLUDE_NAME ) {

    return true;

    }

    else if( Mode == &Easy_FIND_INCLUDE_NAME ) {

    return true;

    }

    else {
    return false;
    }
}
#endif    

void
Easy_MAIN_on_buffer_before_change(void* me /* 'aux' -> 'self' via 'me' */)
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
Easy_MAIN_on_buffer_overflow(void*  me /* 'aux' -> 'self' via 'me' */)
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
Easy_FIND_INCLUDE_NAME_on_entry(struct Easy_tag* me, const Easy_Mode* FromMode) {
    (void)me;
    (void)FromMode;
#   ifdef QUEX_OPTION_ASSERTS
    Easy_FIND_INCLUDE_NAME.has_entry_from(FromMode);
#   endif

}

void
Easy_FIND_INCLUDE_NAME_on_exit(struct Easy_tag* me, const Easy_Mode* ToMode)  {
    (void)me;
    (void)ToMode;
#   ifdef QUEX_OPTION_ASSERTS
    Easy_FIND_INCLUDE_NAME.has_exit_to(ToMode);
#   endif

}



#ifdef QUEX_OPTION_ASSERTS
bool
Easy_FIND_INCLUDE_NAME_has_base(const Easy_Mode* Mode) {
    (void)Mode;
return false;
}

bool
Easy_FIND_INCLUDE_NAME_has_entry_from(const Easy_Mode* Mode) {
    (void)Mode;
if( Mode == &Easy_MAIN ) {

    return true;

    }

    else if( Mode == &Easy_FIND_INCLUDE_NAME ) {

    return true;

    }

    else {
    return false;
    }
}

bool
Easy_FIND_INCLUDE_NAME_has_exit_to(const Easy_Mode* Mode) {
    (void)Mode;
if( Mode == &Easy_MAIN ) {

    return true;

    }

    else if( Mode == &Easy_FIND_INCLUDE_NAME ) {

    return true;

    }

    else if( Mode == &Easy_MAIN ) {

    return true;

    }

    else {
    return false;
    }
}
#endif    

void
Easy_FIND_INCLUDE_NAME_on_buffer_before_change(void* me /* 'aux' -> 'self' via 'me' */)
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
Easy_FIND_INCLUDE_NAME_on_buffer_overflow(void*  me /* 'aux' -> 'self' via 'me' */)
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
Easy_MAIN_counter_on_arbitrary_lexeme(struct Easy_tag* me, Easy_lexatom_t* LexemeBegin, Easy_lexatom_t* LexemeEnd)
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Easy_tag*)me))
/*  'QUEX_GOTO_STATE' requires 'QUEX_LABEL_STATE_ROUTER' */
#   define QUEX_LABEL_STATE_ROUTER _91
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
_74:
    /* (380 from BEFORE_ENTRY)  */
    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _81;


    __quex_debug_init_state("MAIN:skip", 380);
switch( input ) {
case 0x0: goto _81;
case 0x9: goto _76;
case 0xA: goto _75;
default: goto _77;
}


    __quex_assert_no_passage();
_81:
    /* (DROP_OUT from 380)  */
goto _85;

    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_78:
    /* (DROP_OUT from 374)  */
goto _82;


    __quex_assert_no_passage();
_79:
    /* (DROP_OUT from 376)  */
goto _83;


    __quex_assert_no_passage();
_80:
    /* (DROP_OUT from 378)  */
goto _84;


    __quex_assert_no_passage();
_76:
    /* (376 from 380)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _79;


    __quex_debug_state(376);
goto _79;


    __quex_assert_no_passage();
_77:
    /* (378 from 380)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _80;


    __quex_debug_state(378);
goto _80;


    __quex_assert_no_passage();
_75:
    /* (374 from 380)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _78;


    __quex_debug_state(374);
goto _78;

    /* (*) Terminal states _______________________________________________________
     *
     * States that implement actions of the 'winner patterns.                     */
_82:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter (single step)>\n");
    me->counter._line_number_at_end += ((size_t)1); __quex_debug_counter();

    me->counter._column_number_at_end = (1); __quex_debug_counter();
    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _74;

_83:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter (single step)>\n");

self.counter._column_number_at_end -= 1;
self.counter._column_number_at_end &= ~ ((size_t)0x3);
self.counter._column_number_at_end += 4 + 1;


    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _74;

_84:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter (single step)>\n");
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();

    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _74;

_85:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter exit>\n");
goto _73;

if(0) {
    /* Avoid unreferenced labels. */
    goto _82;
    goto _83;
    goto _84;
    goto _85;
}
_93: /* COUNT TERMINAL: BAD_LEXATOM */
;
_92: /* COUNT TERMINAL: FAILURE     */
goto _73;
_73:
/* Assert: lexeme in codec's character boundaries. */

     __quex_assert(me->buffer._read_p == LexemeEnd);
    me->buffer._lexeme_start_p = LexemeBegin;
    return;
    __quex_assert_no_passage();
    goto _91; /* prevent unused label */
_91:

#undef self


#undef QUEX_LABEL_STATE_ROUTER


     goto _91; /* in QUEX_GOTO_STATE       */
     goto _93; /* to BAD_LEXATOM           */

    /* Avoid compiler warning: 'Unused labels' */

    goto _92;
    (void)target_state_index;
    (void)target_state_else_index;
}

#include "approach-2/lib/buffer/Buffer"
#include "approach-2/lib/token/TokenQueue"

#ifdef    CONTINUE
#   undef CONTINUE
#endif
#define   CONTINUE do { goto _175; } while(0)

#ifdef    FLUSH
#   undef FLUSH
#endif
#define   FLUSH   do { goto _174; } while(0)

void  
Easy_MAIN_analyzer_function(struct Easy_tag* me) 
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
#   define MAIN                 (&Easy_MAIN)
#   define FIND_INCLUDE_NAME    (&Easy_FIND_INCLUDE_NAME)
/*  'QUEX_GOTO_STATE' requires 'QUEX_LABEL_STATE_ROUTER' */
#   define QUEX_LABEL_STATE_ROUTER _177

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
_176:
    me->buffer._lexeme_start_p = me->buffer._read_p;
    QUEX_Easy_LEXEME_TERMINATING_ZERO_UNDO(&me->buffer);
_94:
    /* (434 from BEFORE_ENTRY) (434 from RELOAD_FORWARD)  */

    input = *(me->buffer._read_p);


    __quex_debug_init_state("MAIN:Core", 434);
switch( input ) {
case 0x0: goto _118;
case 0x9: goto _96;
case 0xA: goto _95;
case 0xD: 
case 0x20: goto _97;
case 0x27: goto _100;
case 0x28: goto _98;
case 0x29: goto _99;
case 0x2E: case 0x2F: 
case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47: 
case 0x48: case 0x49: case 0x4A: case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F: 
case 0x50: case 0x51: case 0x52: case 0x53: case 0x54: case 0x55: case 0x56: case 0x57: 
case 0x58: case 0x59: case 0x5A: 
case 0x5F: 
case 0x61: case 0x62: case 0x63: case 0x64: case 0x65: case 0x66: case 0x67: case 0x68: goto _100;
case 0x69: goto _101;
case 0x6A: case 0x6B: case 0x6C: case 0x6D: case 0x6E: case 0x6F: 
case 0x70: case 0x71: case 0x72: case 0x73: case 0x74: case 0x75: case 0x76: case 0x77: 
case 0x78: case 0x79: case 0x7A: goto _100;
default: goto _114;
}


    __quex_assert_no_passage();
_113:
    /* (DROP_OUT from 432) (DROP_OUT from 435) (DROP_OUT from 436) (DROP_OUT from 437) (DROP_OUT from 438) (DROP_OUT from 439) (DROP_OUT from 440)  */

goto _37;
_135:
    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_108:
    /* (DROP_OUT from 414)  */
goto _31;


    __quex_assert_no_passage();
_109:
    /* (DROP_OUT from 416)  */
goto _32;


    __quex_assert_no_passage();
_110:
    /* (DROP_OUT from 418)  */
goto _33;


    __quex_assert_no_passage();
_111:
    /* (DROP_OUT from 420)  */
goto _34;


    __quex_assert_no_passage();
_112:
    /* (DROP_OUT from 422)  */
goto _35;


    __quex_assert_no_passage();
_115:
    /* (DROP_OUT from 441)  */
goto _36;


    __quex_assert_no_passage();
_114:
    /* (DROP_OUT from 434)  */
    me->buffer._read_p = me->buffer._lexeme_start_p + 1;
goto _39;
    goto _135;


    __quex_assert_no_passage();
_96:
    /* (416 from 434)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(416);
goto _109;


    __quex_assert_no_passage();
_97:
    /* (418 from 434)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(418);
goto _110;


    __quex_assert_no_passage();
_98:
    /* (420 from 434)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(420);
goto _111;


    __quex_assert_no_passage();
_99:
    /* (422 from 434)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(422);
goto _112;


    __quex_assert_no_passage();
_100:
    /* (432 from 432) (432 from 434) (432 from 435) (432 from 436) (432 from 437) (432 from 438) (432 from 439) (432 from 440) (432 from 441)  */

    ++(me->buffer._read_p);

_143:
    input = *(me->buffer._read_p);


    __quex_debug_state(432);
switch( input ) {
case 0x0: goto _117;
case 0x27: 
case 0x2E: case 0x2F: 
case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47: 
case 0x48: case 0x49: case 0x4A: case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F: 
case 0x50: case 0x51: case 0x52: case 0x53: case 0x54: case 0x55: case 0x56: case 0x57: 
case 0x58: case 0x59: case 0x5A: 
case 0x5F: 
case 0x61: case 0x62: case 0x63: case 0x64: case 0x65: case 0x66: case 0x67: 
case 0x68: case 0x69: case 0x6A: case 0x6B: case 0x6C: case 0x6D: case 0x6E: case 0x6F: 
case 0x70: case 0x71: case 0x72: case 0x73: case 0x74: case 0x75: case 0x76: case 0x77: 
case 0x78: case 0x79: case 0x7A: goto _100;
default: goto _113;
}


    __quex_assert_no_passage();
_116:
    /* (432 from RELOAD_FORWARD)  */
    goto _143;


    __quex_assert_no_passage();
_119:
    /* (435 from RELOAD_FORWARD)  */
_145:
    input = *(me->buffer._read_p);


    __quex_debug_state(435);
switch( input ) {
case 0x0: goto _120;
case 0x27: 
case 0x2E: case 0x2F: 
case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47: 
case 0x48: case 0x49: case 0x4A: case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F: 
case 0x50: case 0x51: case 0x52: case 0x53: case 0x54: case 0x55: case 0x56: case 0x57: 
case 0x58: case 0x59: case 0x5A: 
case 0x5F: 
case 0x61: case 0x62: case 0x63: case 0x64: case 0x65: case 0x66: case 0x67: 
case 0x68: case 0x69: case 0x6A: case 0x6B: case 0x6C: case 0x6D: goto _100;
case 0x6E: goto _102;
case 0x6F: 
case 0x70: case 0x71: case 0x72: case 0x73: case 0x74: case 0x75: case 0x76: case 0x77: 
case 0x78: case 0x79: case 0x7A: goto _100;
default: goto _113;
}


    __quex_assert_no_passage();
_101:
    /* (435 from 434)  */
    ++(me->buffer._read_p);

    goto _145;


    __quex_assert_no_passage();
_121:
    /* (436 from RELOAD_FORWARD)  */
_147:
    input = *(me->buffer._read_p);


    __quex_debug_state(436);
switch( input ) {
case 0x0: goto _122;
case 0x27: 
case 0x2E: case 0x2F: 
case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47: 
case 0x48: case 0x49: case 0x4A: case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F: 
case 0x50: case 0x51: case 0x52: case 0x53: case 0x54: case 0x55: case 0x56: case 0x57: 
case 0x58: case 0x59: case 0x5A: 
case 0x5F: 
case 0x61: case 0x62: goto _100;
case 0x63: goto _103;
case 0x64: case 0x65: case 0x66: case 0x67: 
case 0x68: case 0x69: case 0x6A: case 0x6B: case 0x6C: case 0x6D: case 0x6E: case 0x6F: 
case 0x70: case 0x71: case 0x72: case 0x73: case 0x74: case 0x75: case 0x76: case 0x77: 
case 0x78: case 0x79: case 0x7A: goto _100;
default: goto _113;
}


    __quex_assert_no_passage();
_102:
    /* (436 from 435)  */
    ++(me->buffer._read_p);

    goto _147;


    __quex_assert_no_passage();
_123:
    /* (437 from RELOAD_FORWARD)  */
_149:
    input = *(me->buffer._read_p);


    __quex_debug_state(437);
switch( input ) {
case 0x0: goto _124;
case 0x27: 
case 0x2E: case 0x2F: 
case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47: 
case 0x48: case 0x49: case 0x4A: case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F: 
case 0x50: case 0x51: case 0x52: case 0x53: case 0x54: case 0x55: case 0x56: case 0x57: 
case 0x58: case 0x59: case 0x5A: 
case 0x5F: 
case 0x61: case 0x62: case 0x63: case 0x64: case 0x65: case 0x66: case 0x67: 
case 0x68: case 0x69: case 0x6A: case 0x6B: goto _100;
case 0x6C: goto _104;
case 0x6D: case 0x6E: case 0x6F: 
case 0x70: case 0x71: case 0x72: case 0x73: case 0x74: case 0x75: case 0x76: case 0x77: 
case 0x78: case 0x79: case 0x7A: goto _100;
default: goto _113;
}


    __quex_assert_no_passage();
_103:
    /* (437 from 436)  */
    ++(me->buffer._read_p);

    goto _149;


    __quex_assert_no_passage();
_125:
    /* (438 from RELOAD_FORWARD)  */
_151:
    input = *(me->buffer._read_p);


    __quex_debug_state(438);
switch( input ) {
case 0x0: goto _126;
case 0x27: 
case 0x2E: case 0x2F: 
case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47: 
case 0x48: case 0x49: case 0x4A: case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F: 
case 0x50: case 0x51: case 0x52: case 0x53: case 0x54: case 0x55: case 0x56: case 0x57: 
case 0x58: case 0x59: case 0x5A: 
case 0x5F: 
case 0x61: case 0x62: case 0x63: case 0x64: case 0x65: case 0x66: case 0x67: 
case 0x68: case 0x69: case 0x6A: case 0x6B: case 0x6C: case 0x6D: case 0x6E: case 0x6F: 
case 0x70: case 0x71: case 0x72: case 0x73: case 0x74: goto _100;
case 0x75: goto _105;
case 0x76: case 0x77: case 0x78: case 0x79: case 0x7A: goto _100;
default: goto _113;
}


    __quex_assert_no_passage();
_104:
    /* (438 from 437)  */
    ++(me->buffer._read_p);

    goto _151;


    __quex_assert_no_passage();
_127:
    /* (439 from RELOAD_FORWARD)  */
_153:
    input = *(me->buffer._read_p);


    __quex_debug_state(439);
switch( input ) {
case 0x0: goto _128;
case 0x27: 
case 0x2E: case 0x2F: 
case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47: 
case 0x48: case 0x49: case 0x4A: case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F: 
case 0x50: case 0x51: case 0x52: case 0x53: case 0x54: case 0x55: case 0x56: case 0x57: 
case 0x58: case 0x59: case 0x5A: 
case 0x5F: 
case 0x61: case 0x62: case 0x63: goto _100;
case 0x64: goto _106;
case 0x65: case 0x66: case 0x67: 
case 0x68: case 0x69: case 0x6A: case 0x6B: case 0x6C: case 0x6D: case 0x6E: case 0x6F: 
case 0x70: case 0x71: case 0x72: case 0x73: case 0x74: case 0x75: case 0x76: case 0x77: 
case 0x78: case 0x79: case 0x7A: goto _100;
default: goto _113;
}


    __quex_assert_no_passage();
_105:
    /* (439 from 438)  */
    ++(me->buffer._read_p);

    goto _153;


    __quex_assert_no_passage();
_129:
    /* (440 from RELOAD_FORWARD)  */
_155:
    input = *(me->buffer._read_p);


    __quex_debug_state(440);
switch( input ) {
case 0x0: goto _130;
case 0x27: 
case 0x2E: case 0x2F: 
case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47: 
case 0x48: case 0x49: case 0x4A: case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F: 
case 0x50: case 0x51: case 0x52: case 0x53: case 0x54: case 0x55: case 0x56: case 0x57: 
case 0x58: case 0x59: case 0x5A: 
case 0x5F: 
case 0x61: case 0x62: case 0x63: case 0x64: goto _100;
case 0x65: goto _107;
case 0x66: case 0x67: 
case 0x68: case 0x69: case 0x6A: case 0x6B: case 0x6C: case 0x6D: case 0x6E: case 0x6F: 
case 0x70: case 0x71: case 0x72: case 0x73: case 0x74: case 0x75: case 0x76: case 0x77: 
case 0x78: case 0x79: case 0x7A: goto _100;
default: goto _113;
}


    __quex_assert_no_passage();
_106:
    /* (440 from 439)  */
    ++(me->buffer._read_p);

    goto _155;


    __quex_assert_no_passage();
_131:
    /* (441 from RELOAD_FORWARD)  */
_157:
    input = *(me->buffer._read_p);


    __quex_debug_state(441);
switch( input ) {
case 0x0: goto _132;
case 0x27: 
case 0x2E: case 0x2F: 
case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47: 
case 0x48: case 0x49: case 0x4A: case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F: 
case 0x50: case 0x51: case 0x52: case 0x53: case 0x54: case 0x55: case 0x56: case 0x57: 
case 0x58: case 0x59: case 0x5A: 
case 0x5F: 
case 0x61: case 0x62: case 0x63: case 0x64: case 0x65: case 0x66: case 0x67: 
case 0x68: case 0x69: case 0x6A: case 0x6B: case 0x6C: case 0x6D: case 0x6E: case 0x6F: 
case 0x70: case 0x71: case 0x72: case 0x73: case 0x74: case 0x75: case 0x76: case 0x77: 
case 0x78: case 0x79: case 0x7A: goto _100;
default: goto _115;
}


    __quex_assert_no_passage();
_107:
    /* (441 from 440)  */
    ++(me->buffer._read_p);

    goto _157;


    __quex_assert_no_passage();
_95:
    /* (414 from 434)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(414);
goto _108;
_9:
    /* (245 from BEFORE_ENTRY)  */
    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

_160:
    input = *(me->buffer._read_p);


    __quex_debug_init_state("MAIN:Extra", 245);
switch( input ) {
case 0x0: goto _26;
case 0x9: goto _12;
case 0xA: goto _11;
case 0xD: 
case 0x20: goto _13;
default: goto _17;
}


    __quex_assert_no_passage();
_24:
    /* (245 from RELOAD_FORWARD)  */
    goto _160;


    __quex_assert_no_passage();
_17:
    /* (DROP_OUT from 245)  */
goto _30;

    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_14:
    /* (DROP_OUT from 239)  */
goto _27;


    __quex_assert_no_passage();
_15:
    /* (DROP_OUT from 241)  */
goto _28;


    __quex_assert_no_passage();
_16:
    /* (DROP_OUT from 243)  */
goto _29;


    __quex_assert_no_passage();
_12:
    /* (241 from 241) (241 from 245)  */

    ++(me->buffer._read_p);

_164:
    input = *(me->buffer._read_p);


    __quex_debug_state(241);
if     ( input == 0x9 )  goto _12;
else if( input == 0x0 )  goto _21;
else                     goto _15;


    __quex_assert_no_passage();
_20:
    /* (241 from RELOAD_FORWARD)  */
    goto _164;


    __quex_assert_no_passage();
_13:
    /* (243 from 243) (243 from 245)  */

    ++(me->buffer._read_p);

_167:
    input = *(me->buffer._read_p);


    __quex_debug_state(243);
switch( input ) {
case 0x0: goto _23;
case 0xD: 
case 0x20: goto _13;
default: goto _16;
}


    __quex_assert_no_passage();
_22:
    /* (243 from RELOAD_FORWARD)  */
    goto _167;


    __quex_assert_no_passage();
_11:
    /* (239 from 245) (239 from 239)  */

    ++(me->buffer._read_p);

_170:
    input = *(me->buffer._read_p);


    __quex_debug_state(239);
if     ( input == 0xA )  goto _11;
else if( input == 0x0 )  goto _19;
else                     goto _14;


    __quex_assert_no_passage();
_18:
    /* (239 from RELOAD_FORWARD)  */
    goto _170;

    /* (*) Terminal states _______________________________________________________
     *
     * States that implement actions of the 'winner patterns.                     */
_27:
    __quex_debug("* TERMINAL <TERMINAL skip_character_set (multi step)>\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._line_number_at_end += ((size_t)((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))); __quex_debug_counter();

    me->counter._column_number_at_end = (1); __quex_debug_counter();
    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _9;

_28:
    __quex_debug("* TERMINAL <TERMINAL skip_character_set (multi step)>\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;

self.counter._column_number_at_end -= 1;
self.counter._column_number_at_end &= ~ ((size_t)0x3);
self.counter._column_number_at_end += 4 * ((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p)) + 1;


    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _9;

_29:
    __quex_debug("* TERMINAL <TERMINAL skip_character_set (multi step)>\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))); __quex_debug_counter();

    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _9;

_30:
    __quex_debug("* TERMINAL <TERMINAL skip_character_set exit>\n");
goto _10;

_31:
    __quex_debug("* TERMINAL <skip>\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._line_number_at_end += ((size_t)1); __quex_debug_counter();

    me->counter._column_number_at_end = (1); __quex_debug_counter();
goto _9;

_32:
    __quex_debug("* TERMINAL <skip>\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;

self.counter._column_number_at_end -= 1;
self.counter._column_number_at_end &= ~ ((size_t)0x3);
self.counter._column_number_at_end += 4 + 1;


goto _9;

_33:
    __quex_debug("* TERMINAL <skip>\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();

goto _9;

_34:
    __quex_debug("* TERMINAL \"(\"\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();

{

#   line 60 "approach-2.qx"
self.send_text(&self, QUEX_TKN_BRACKET_OPEN, LexemeNull, LexemeNull);
return;

#   line 1170 "approach-2/Easy.c"

}
FLUSH;
_35:
    __quex_debug("* TERMINAL \")\"\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();

{

#   line 61 "approach-2.qx"
self.send_text(&self, QUEX_TKN_BRACKET_CLOSE, LexemeNull, LexemeNull);
return;

#   line 1186 "approach-2/Easy.c"

}
FLUSH;
_36:
    __quex_debug("* TERMINAL \"include\"\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)7); __quex_debug_counter();

QUEX_Easy_LEXEME_TERMINATING_ZERO_SET(&me->buffer);
{

#   line 63 "approach-2.qx"
 
        self.letter_count += strlen((char*)Lexeme); 
        self.enter_mode(&self, FIND_INCLUDE_NAME);
        FLUSH;
    
#   line 1205 "approach-2/Easy.c"

}
FLUSH;
_37:
    __quex_debug("* TERMINAL ([_a-zA-Z]|(\"/\"|\".\"|\"'\"))+\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))); __quex_debug_counter();

QUEX_Easy_LEXEME_TERMINATING_ZERO_SET(&me->buffer);
{

#   line 69 "approach-2.qx"
 
        self.send_string(&self, QUEX_TKN_IDENTIFIER, Lexeme); 
        self.letter_count += strlen((char*)Lexeme); 
    
#   line 1223 "approach-2/Easy.c"

}
FLUSH;
_38:
    __quex_debug("* TERMINAL BAD_LEXATOM\n");
Easy_MAIN_counter_on_arbitrary_lexeme((struct Easy_tag*)me, LexemeBegin, (me->buffer._read_p));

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
_25:
    __quex_debug("* TERMINAL END_OF_STREAM\n");
Easy_MAIN_counter_on_arbitrary_lexeme((struct Easy_tag*)me, LexemeBegin, (me->buffer._read_p));

{

#   line 46 "approach-2.qx"

        if( self.include_pop(&self) == false ) {
           self.error_code_clear(&self);
           self.send(&self, QUEX_TKN_TERMINATION);
        }
        else { 
           my_print(&self, "<< return from include", 0x0, 0x0);
        }
    
#   line 1259 "approach-2/Easy.c"

}
    /* End of Stream FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_40:
    __quex_debug("* TERMINAL LOAD_FAILURE\n");
Easy_MAIN_counter_on_arbitrary_lexeme((struct Easy_tag*)me, LexemeBegin, (me->buffer._read_p));

{
self.error_code_set_if_first(&self, E_Error_OnLoadFailure);
self.send(&self, QUEX_TKN_TERMINATION);
return;

}
    /* Load failure FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_39:
    __quex_debug("* TERMINAL FAILURE\n");
Easy_MAIN_counter_on_arbitrary_lexeme((struct Easy_tag*)me, LexemeBegin, (me->buffer._read_p));

{
self.error_code_set_if_first(&self, E_Error_OnFailure);
self.send(&self, QUEX_TKN_TERMINATION);
return;

}
return;
_41:
    __quex_debug("* TERMINAL SKIP_RANGE_OPEN\n");
Easy_MAIN_counter_on_arbitrary_lexeme((struct Easy_tag*)me, LexemeBegin, (me->buffer._read_p));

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
    goto _27;
    goto _28;
    goto _29;
    goto _30;
    goto _31;
    goto _32;
    goto _33;
    goto _34;
    goto _35;
    goto _36;
    goto _37;
    goto _38;
    goto _25;
    goto _40;
    goto _39;
    goto _41;
}
    __quex_assert_no_passage();
    goto _177; /* prevent unused label */
_177:
switch( target_state_index ) {
case 14: {
goto _14;}
case 15: {
goto _15;}
case 16: {
goto _16;}
case 18: {
goto _18;}
case 20: {
goto _20;}
case 22: {
goto _22;}
case 24: {
goto _24;}
case 25: {
goto _25;}
case 94: {
goto _94;}
case 113: {
goto _113;}
case 115: {
goto _115;}
case 116: {
goto _116;}
case 119: {
goto _119;}
case 121: {
goto _121;}
case 123: {
goto _123;}
case 125: {
goto _125;}
case 127: {
goto _127;}
case 129: {
goto _129;}
case 131: {
goto _131;}
default: {
goto _131;}
}


    __quex_assert_no_passage();
_130:
    /* (RELOAD_FORWARD from 440)  */
    target_state_index = 129; target_state_else_index = 113;

_173:
if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _113;

_171:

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
    case E_LoadResult_ENCODING_ERROR: goto _38;
    case E_LoadResult_OVERFLOW:       Easy_MF_error_code_set_if_first(me, E_Error_Buffer_Overflow_LexemeTooLong); FLUSH;
    default:                          __quex_assert(false);
    }


    __quex_assert_no_passage();
_117:
    /* (RELOAD_FORWARD from 432)  */
    target_state_index = 116; target_state_else_index = 113;

    goto _173;


    __quex_assert_no_passage();
_120:
    /* (RELOAD_FORWARD from 435)  */
    target_state_index = 119; target_state_else_index = 113;

    goto _173;


    __quex_assert_no_passage();
_122:
    /* (RELOAD_FORWARD from 436)  */
    target_state_index = 121; target_state_else_index = 113;

    goto _173;


    __quex_assert_no_passage();
_124:
    /* (RELOAD_FORWARD from 437)  */
    target_state_index = 123; target_state_else_index = 113;

    goto _173;


    __quex_assert_no_passage();
_126:
    /* (RELOAD_FORWARD from 438)  */
    target_state_index = 125; target_state_else_index = 113;

    goto _173;


    __quex_assert_no_passage();
_128:
    /* (RELOAD_FORWARD from 439)  */
    target_state_index = 127; target_state_else_index = 113;

    goto _173;


    __quex_assert_no_passage();
_21:
    /* (RELOAD_FORWARD from 241)  */
    target_state_index = 20; target_state_else_index = 15;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _15;

    goto _172;


    __quex_assert_no_passage();
_23:
    /* (RELOAD_FORWARD from 243)  */
    target_state_index = 22; target_state_else_index = 16;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _16;

    goto _172;


    __quex_assert_no_passage();
_26:
    /* (RELOAD_FORWARD from 245)  */
    target_state_index = 24; target_state_else_index = 25;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _17;

    goto _172;


    __quex_assert_no_passage();
_118:
    /* (RELOAD_FORWARD from 434)  */
    target_state_index = 94; target_state_else_index = 25;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _114;

    goto _171;


    __quex_assert_no_passage();
_132:
    /* (RELOAD_FORWARD from 441)  */
    target_state_index = 131; target_state_else_index = 115;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _115;

    goto _171;


    __quex_assert_no_passage();
_19:
    /* (RELOAD_FORWARD from 239)  */
    target_state_index = 18; target_state_else_index = 14;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _14;

_172:
Easy_MAIN_counter_on_arbitrary_lexeme((struct Easy_tag*)me, LexemeBegin, (me->buffer._read_p));

    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

    goto _171;

_174:
/* FLUSH: return after executing 'on_after_match' code. */
    return;


_175:
/* CONTINUE -- after executing 'on_after_match' code. */

_10:
/* CONTINUE -- without executing 'on_after_match' (e.g. on FAILURE). */


    /* Mode change = another function takes over the analysis.
     * => After mode change the analyzer function needs to be quit!
     * ASSERT: 'CONTINUE' after mode change is not allowed.                   */
    __quex_assert(   me->DEBUG_analyzer_function_at_entry 
                  == me->current_analyzer_function);


    if( Easy_TokenQueue_is_full(&self._token_queue) ) {
        return;
    }


goto _176;

    __quex_assert_no_passage();

    /* Following labels are referenced in macros. It cannot be detected
     * whether the macros are applied in user code or not. To avoid compiler.
     * warnings of unused labels, they are referenced in unreachable code.   */
    goto _174; /* in FLUSH                 */
    goto _175; /* in CONTINUE              */
    goto _10; /* in CONTINUE and skippers */

    goto _177; /* in QUEX_GOTO_STATE       */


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
#   undef MAIN
#   undef FIND_INCLUDE_NAME
#   undef self
#   undef QUEX_LABEL_STATE_ROUTER
}
static void
Easy_FIND_INCLUDE_NAME_counter_on_arbitrary_lexeme(struct Easy_tag* me, Easy_lexatom_t* LexemeBegin, Easy_lexatom_t* LexemeEnd)
{
(void)me; (void)LexemeBegin; (void)LexemeEnd;
Easy_MAIN_counter_on_arbitrary_lexeme((struct Easy_tag*)me, LexemeBegin, (me->buffer._read_p));
}

#include "approach-2/lib/buffer/Buffer"
#include "approach-2/lib/token/TokenQueue"

#ifdef    CONTINUE
#   undef CONTINUE
#endif
#define   CONTINUE do { goto _215; } while(0)

#ifdef    FLUSH
#   undef FLUSH
#endif
#define   FLUSH   do { goto _214; } while(0)

void  
Easy_FIND_INCLUDE_NAME_analyzer_function(struct Easy_tag* me) 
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
#   define MAIN                 (&Easy_MAIN)
#   define FIND_INCLUDE_NAME    (&Easy_FIND_INCLUDE_NAME)
/*  'QUEX_GOTO_STATE' requires 'QUEX_LABEL_STATE_ROUTER' */
#   define QUEX_LABEL_STATE_ROUTER _217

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
_216:
    me->buffer._lexeme_start_p = me->buffer._read_p;
    QUEX_Easy_LEXEME_TERMINATING_ZERO_UNDO(&me->buffer);
_178:
    /* (451 from BEFORE_ENTRY) (451 from RELOAD_FORWARD)  */

    input = *(me->buffer._read_p);


    __quex_debug_init_state("FIND_INCLUDE_NAME:Core", 451);
switch( input ) {
case 0x0: goto _190;
case 0x9: goto _180;
case 0xA: goto _179;
case 0xD: 
case 0x20: goto _181;
case 0x27: 
case 0x2E: case 0x2F: 
case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47: 
case 0x48: case 0x49: case 0x4A: case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F: 
case 0x50: case 0x51: case 0x52: case 0x53: case 0x54: case 0x55: case 0x56: case 0x57: 
case 0x58: case 0x59: case 0x5A: 
case 0x5F: 
case 0x61: case 0x62: case 0x63: case 0x64: case 0x65: case 0x66: case 0x67: 
case 0x68: case 0x69: case 0x6A: case 0x6B: case 0x6C: case 0x6D: case 0x6E: case 0x6F: 
case 0x70: case 0x71: case 0x72: case 0x73: case 0x74: case 0x75: case 0x76: case 0x77: 
case 0x78: case 0x79: case 0x7A: goto _182;
default: goto _187;
}


    __quex_assert_no_passage();
_187:
    /* (DROP_OUT from 451)  */
    me->buffer._read_p = me->buffer._lexeme_start_p + 1;
goto _70;

    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_183:
    /* (DROP_OUT from 444)  */
goto _65;


    __quex_assert_no_passage();
_184:
    /* (DROP_OUT from 446)  */
goto _66;


    __quex_assert_no_passage();
_185:
    /* (DROP_OUT from 448)  */
goto _67;


    __quex_assert_no_passage();
_186:
    /* (DROP_OUT from 450)  */
goto _68;


    __quex_assert_no_passage();
_181:
    /* (448 from 451)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(448);
goto _185;


    __quex_assert_no_passage();
_182:
    /* (450 from 450) (450 from 451)  */

    ++(me->buffer._read_p);

_197:
    input = *(me->buffer._read_p);


    __quex_debug_state(450);
switch( input ) {
case 0x0: goto _189;
case 0x27: 
case 0x2E: case 0x2F: 
case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47: 
case 0x48: case 0x49: case 0x4A: case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F: 
case 0x50: case 0x51: case 0x52: case 0x53: case 0x54: case 0x55: case 0x56: case 0x57: 
case 0x58: case 0x59: case 0x5A: 
case 0x5F: 
case 0x61: case 0x62: case 0x63: case 0x64: case 0x65: case 0x66: case 0x67: 
case 0x68: case 0x69: case 0x6A: case 0x6B: case 0x6C: case 0x6D: case 0x6E: case 0x6F: 
case 0x70: case 0x71: case 0x72: case 0x73: case 0x74: case 0x75: case 0x76: case 0x77: 
case 0x78: case 0x79: case 0x7A: goto _182;
default: goto _186;
}


    __quex_assert_no_passage();
_188:
    /* (450 from RELOAD_FORWARD)  */
    goto _197;


    __quex_assert_no_passage();
_179:
    /* (444 from 451)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(444);
goto _183;


    __quex_assert_no_passage();
_180:
    /* (446 from 451)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(446);
goto _184;
_43:
    /* (322 from BEFORE_ENTRY)  */
    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

_201:
    input = *(me->buffer._read_p);


    __quex_debug_init_state("FIND_INCLUDE_NAME:Extra", 322);
switch( input ) {
case 0x0: goto _60;
case 0x9: goto _46;
case 0xA: goto _45;
case 0xD: 
case 0x20: goto _47;
default: goto _51;
}


    __quex_assert_no_passage();
_58:
    /* (322 from RELOAD_FORWARD)  */
    goto _201;


    __quex_assert_no_passage();
_51:
    /* (DROP_OUT from 322)  */
goto _64;

    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_48:
    /* (DROP_OUT from 316)  */
goto _61;


    __quex_assert_no_passage();
_49:
    /* (DROP_OUT from 318)  */
goto _62;


    __quex_assert_no_passage();
_50:
    /* (DROP_OUT from 320)  */
goto _63;


    __quex_assert_no_passage();
_47:
    /* (320 from 320) (320 from 322)  */

    ++(me->buffer._read_p);

_205:
    input = *(me->buffer._read_p);


    __quex_debug_state(320);
switch( input ) {
case 0x0: goto _57;
case 0xD: 
case 0x20: goto _47;
default: goto _50;
}


    __quex_assert_no_passage();
_56:
    /* (320 from RELOAD_FORWARD)  */
    goto _205;


    __quex_assert_no_passage();
_45:
    /* (316 from 322) (316 from 316)  */

    ++(me->buffer._read_p);

_208:
    input = *(me->buffer._read_p);


    __quex_debug_state(316);
if     ( input == 0xA )  goto _45;
else if( input == 0x0 )  goto _53;
else                     goto _48;


    __quex_assert_no_passage();
_52:
    /* (316 from RELOAD_FORWARD)  */
    goto _208;


    __quex_assert_no_passage();
_46:
    /* (318 from 322) (318 from 318)  */

    ++(me->buffer._read_p);

_211:
    input = *(me->buffer._read_p);


    __quex_debug_state(318);
if     ( input == 0x9 )  goto _46;
else if( input == 0x0 )  goto _55;
else                     goto _49;


    __quex_assert_no_passage();
_54:
    /* (318 from RELOAD_FORWARD)  */
    goto _211;

    /* (*) Terminal states _______________________________________________________
     *
     * States that implement actions of the 'winner patterns.                     */
_67:
    __quex_debug("* TERMINAL <skip>\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();

goto _43;

_68:
    __quex_debug("* TERMINAL ([_a-zA-Z]|(\"/\"|\".\"|\"'\"))+\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))); __quex_debug_counter();

QUEX_Easy_LEXEME_TERMINATING_ZERO_SET(&me->buffer);
{

#   line 78 "approach-2.qx"
 
        self.letter_count += strlen((char*)Lexeme); 
        self.enter_mode(&self, MAIN);

        my_print(&self, ">> including: ", (const char*)Lexeme, 0x0);
        self.include_push_file_name(&self, (const char*)Lexeme, 0x0);
    
#   line 1940 "approach-2/Easy.c"

}
FLUSH;
_61:
    __quex_debug("* TERMINAL <TERMINAL skip_character_set (multi step)>\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._line_number_at_end += ((size_t)((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))); __quex_debug_counter();

    me->counter._column_number_at_end = (1); __quex_debug_counter();
    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _43;

_62:
    __quex_debug("* TERMINAL <TERMINAL skip_character_set (multi step)>\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;

self.counter._column_number_at_end -= 1;
self.counter._column_number_at_end &= ~ ((size_t)0x3);
self.counter._column_number_at_end += 4 * ((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p)) + 1;


    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _43;

_63:
    __quex_debug("* TERMINAL <TERMINAL skip_character_set (multi step)>\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))); __quex_debug_counter();

    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _43;

_64:
    __quex_debug("* TERMINAL <TERMINAL skip_character_set exit>\n");
goto _44;

_65:
    __quex_debug("* TERMINAL <skip>\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._line_number_at_end += ((size_t)1); __quex_debug_counter();

    me->counter._column_number_at_end = (1); __quex_debug_counter();
goto _43;

_66:
    __quex_debug("* TERMINAL <skip>\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;

self.counter._column_number_at_end -= 1;
self.counter._column_number_at_end &= ~ ((size_t)0x3);
self.counter._column_number_at_end += 4 + 1;


goto _43;

_69:
    __quex_debug("* TERMINAL BAD_LEXATOM\n");
Easy_FIND_INCLUDE_NAME_counter_on_arbitrary_lexeme((struct Easy_tag*)me, LexemeBegin, (me->buffer._read_p));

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
_59:
    __quex_debug("* TERMINAL END_OF_STREAM\n");
Easy_FIND_INCLUDE_NAME_counter_on_arbitrary_lexeme((struct Easy_tag*)me, LexemeBegin, (me->buffer._read_p));

{

#   line 46 "approach-2.qx"

        if( self.include_pop(&self) == false ) {
           self.error_code_clear(&self);
           self.send(&self, QUEX_TKN_TERMINATION);
        }
        else { 
           my_print(&self, "<< return from include", 0x0, 0x0);
        }
    
#   line 2036 "approach-2/Easy.c"

}
    /* End of Stream FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_71:
    __quex_debug("* TERMINAL LOAD_FAILURE\n");
Easy_FIND_INCLUDE_NAME_counter_on_arbitrary_lexeme((struct Easy_tag*)me, LexemeBegin, (me->buffer._read_p));

{
self.error_code_set_if_first(&self, E_Error_OnLoadFailure);
self.send(&self, QUEX_TKN_TERMINATION);
return;

}
    /* Load failure FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_70:
    __quex_debug("* TERMINAL FAILURE\n");
Easy_FIND_INCLUDE_NAME_counter_on_arbitrary_lexeme((struct Easy_tag*)me, LexemeBegin, (me->buffer._read_p));

{
self.error_code_set_if_first(&self, E_Error_OnFailure);
self.send(&self, QUEX_TKN_TERMINATION);
return;

}
return;
_72:
    __quex_debug("* TERMINAL SKIP_RANGE_OPEN\n");
Easy_FIND_INCLUDE_NAME_counter_on_arbitrary_lexeme((struct Easy_tag*)me, LexemeBegin, (me->buffer._read_p));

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
    goto _67;
    goto _68;
    goto _61;
    goto _62;
    goto _63;
    goto _64;
    goto _65;
    goto _66;
    goto _69;
    goto _59;
    goto _71;
    goto _70;
    goto _72;
}
    __quex_assert_no_passage();
    goto _217; /* prevent unused label */
_217:
switch( target_state_index ) {
case 48: {
goto _48;}
case 49: {
goto _49;}
case 50: {
goto _50;}
case 52: {
goto _52;}
case 54: {
goto _54;}
case 56: {
goto _56;}
case 58: {
goto _58;}
case 59: {
goto _59;}
case 178: {
goto _178;}
case 186: {
goto _186;}
case 188: {
goto _188;}
default: {
goto _188;}
}


    __quex_assert_no_passage();
_60:
    /* (RELOAD_FORWARD from 322)  */
    target_state_index = 58; target_state_else_index = 59;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _51;

_213:
Easy_FIND_INCLUDE_NAME_counter_on_arbitrary_lexeme((struct Easy_tag*)me, LexemeBegin, (me->buffer._read_p));

    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

_212:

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
    case E_LoadResult_ENCODING_ERROR: goto _69;
    case E_LoadResult_OVERFLOW:       Easy_MF_error_code_set_if_first(me, E_Error_Buffer_Overflow_LexemeTooLong); FLUSH;
    default:                          __quex_assert(false);
    }


    __quex_assert_no_passage();
_53:
    /* (RELOAD_FORWARD from 316)  */
    target_state_index = 52; target_state_else_index = 48;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _48;

    goto _213;


    __quex_assert_no_passage();
_55:
    /* (RELOAD_FORWARD from 318)  */
    target_state_index = 54; target_state_else_index = 49;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _49;

    goto _213;


    __quex_assert_no_passage();
_57:
    /* (RELOAD_FORWARD from 320)  */
    target_state_index = 56; target_state_else_index = 50;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _50;

    goto _213;


    __quex_assert_no_passage();
_189:
    /* (RELOAD_FORWARD from 450)  */
    target_state_index = 188; target_state_else_index = 186;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _186;

    goto _212;


    __quex_assert_no_passage();
_190:
    /* (RELOAD_FORWARD from 451)  */
    target_state_index = 178; target_state_else_index = 59;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _187;

    goto _212;

_214:
/* FLUSH: return after executing 'on_after_match' code. */
    return;


_215:
/* CONTINUE -- after executing 'on_after_match' code. */

_44:
/* CONTINUE -- without executing 'on_after_match' (e.g. on FAILURE). */


    /* Mode change = another function takes over the analysis.
     * => After mode change the analyzer function needs to be quit!
     * ASSERT: 'CONTINUE' after mode change is not allowed.                   */
    __quex_assert(   me->DEBUG_analyzer_function_at_entry 
                  == me->current_analyzer_function);


    if( Easy_TokenQueue_is_full(&self._token_queue) ) {
        return;
    }


goto _216;

    __quex_assert_no_passage();

    /* Following labels are referenced in macros. It cannot be detected
     * whether the macros are applied in user code or not. To avoid compiler.
     * warnings of unused labels, they are referenced in unreachable code.   */
    goto _214; /* in FLUSH                 */
    goto _215; /* in CONTINUE              */
    goto _44; /* in CONTINUE and skippers */

    goto _217; /* in QUEX_GOTO_STATE       */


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
#   undef MAIN
#   undef FIND_INCLUDE_NAME
#   undef self
#   undef QUEX_LABEL_STATE_ROUTER
}


#include "approach-2/Easy-token_ids.h"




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

#   line 11 "approach-2.qx"

    self.letter_count  = 0;
    self.include_depth = 0;

#   line 2356 "approach-2/Easy.c"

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

#   line 20 "approach-2.qx"

    memento->my_letter_count_store = self.letter_count;
    self.letter_count = 0;
    self.include_depth += 1;
    /* Store the file handle, so that it can be closed later */

#   line 2417 "approach-2/Easy.c"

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

#   line 27 "approach-2.qx"

    self.letter_count = memento->my_letter_count_store;
    self.include_depth -= 1;
    /* Close the file handle */

#   line 2439 "approach-2/Easy.c"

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

   case QUEX_TKN_BRACKET_CLOSE: return "BRACKET_CLOSE";
   case QUEX_TKN_BRACKET_OPEN:  return "BRACKET_OPEN";
   case QUEX_TKN_IDENTIFIER:    return "IDENTIFIER";
   case QUEX_TKN_INCLUDE:       return "INCLUDE";
   case QUEX_TKN_NUMBER:        return "NUMBER";


   }
}





