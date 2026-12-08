
#include "LineNumberPragma/LineNumberPragma"
#include "LineNumberPragma/lib/implementations.i"



LineNumberPragma_Mode LineNumberPragma_BASE = {
    /* name               */ "BASE",

    /* on_indentation     */ LineNumberPragma_Mode_on_indentation_null_function,

    /* on_entry           */ LineNumberPragma_BASE_on_entry,
    /* on_exit            */ LineNumberPragma_BASE_on_exit,
#   if      defined(QUEX_OPTION_ASSERTS)
    /* has_base           */ LineNumberPragma_BASE_has_base,
    /* has_entry_from     */ LineNumberPragma_BASE_has_entry_from,
    /* has_exit_to        */ LineNumberPragma_BASE_has_exit_to,
#   endif
    {
    /* on_buffer_before_change */ LineNumberPragma_BASE_on_buffer_before_change,
    /* on_buffer_overflow      */ LineNumberPragma_BASE_on_buffer_overflow,
    /* aux                     */ (void*)0,
    },

    /* analyzer_function */ LineNumberPragma_BASE_analyzer_function
};
LineNumberPragma_Mode LineNumberPragma_DERIVED = {
    /* name               */ "DERIVED",

    /* on_indentation     */ LineNumberPragma_Mode_on_indentation_null_function,

    /* on_entry           */ LineNumberPragma_DERIVED_on_entry,
    /* on_exit            */ LineNumberPragma_DERIVED_on_exit,
#   if      defined(QUEX_OPTION_ASSERTS)
    /* has_base           */ LineNumberPragma_DERIVED_has_base,
    /* has_entry_from     */ LineNumberPragma_DERIVED_has_entry_from,
    /* has_exit_to        */ LineNumberPragma_DERIVED_has_exit_to,
#   endif
    {
    /* on_buffer_before_change */ LineNumberPragma_DERIVED_on_buffer_before_change,
    /* on_buffer_overflow      */ LineNumberPragma_DERIVED_on_buffer_overflow,
    /* aux                     */ (void*)0,
    },

    /* analyzer_function */ LineNumberPragma_DERIVED_analyzer_function
};

#   ifdef     self
#       undef self
#   endif
#   define self (*((LineNumberPragma*)me))
#define LexemeNull  (&LineNumberPragma_LexemeNull)
#define FLUSH       return

void
LineNumberPragma_BASE_on_entry(LineNumberPragma* me, const LineNumberPragma_Mode* FromMode) {
    (void)me;
    (void)FromMode;

#   line 49 "line-number-pragma.qx"
#   ifdef QUEX_OPTION_ASSERTS
    LineNumberPragma_BASE.has_entry_from(FromMode);
#   endif
 printf("((A)) 45"); 
#   line 65 "LineNumberPragma/LineNumberPragma.cpp"

}

void
LineNumberPragma_BASE_on_exit(LineNumberPragma* me, const LineNumberPragma_Mode* ToMode)  {
    (void)me;
    (void)ToMode;

#   line 50 "line-number-pragma.qx"
#   ifdef QUEX_OPTION_ASSERTS
    LineNumberPragma_BASE.has_exit_to(ToMode);
#   endif
 printf("((A)) 46"); 
#   line 79 "LineNumberPragma/LineNumberPragma.cpp"

}


void
LineNumberPragma_BASE_on_indentation(LineNumberPragma*    me, 
                LineNumberPragma_indentation_t  Indentation, 
                LineNumberPragma_lexatom_t*     Begin) 
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((LineNumberPragma*)me))


    /* Lexeme setup: 
     *
     * There is a temporary zero stored at the end of each lexeme, if the action 
     * references to the 'Lexeme'. 'LexemeNull' provides a reference to an empty
     * zero terminated string.                                                    */
#if defined(QUEX_OPTION_ASSERTS)
#   define Lexeme       LineNumberPragma_access_Lexeme((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeBegin  LineNumberPragma_access_LexemeBegin((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeL      LineNumberPragma_access_LexemeL((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeEnd    LineNumberPragma_access_LexemeEnd((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#else
#   define Lexeme       (me->buffer._lexeme_start_p)
#   define LexemeBegin  Lexeme
#   define LexemeL      ((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))
#   define LexemeEnd    me->buffer._read_p
#endif

#define LexemeNull      (&LineNumberPragma_LexemeNull)

#define LineNEnd   me->counter._line_number_at_end
#define LineN      me->counter._line_number_at_begin
#define ColumnNEnd me->counter._column_number_at_end
#define ColumnN    me->counter._column_number_at_begin

#   define BASE       (&LineNumberPragma_BASE)
#   define DERIVED    (&LineNumberPragma_DERIVED)


    (void)me;
    (void)Indentation;
    (void)Begin;

    LineNumberPragma_IndentationStack*  stack = &me->counter._indentation_stack;
    LineNumberPragma_indentation_t*        start = 0x0;
    ptrdiff_t                     N = (ptrdiff_t)-1;
    size_t                        IndentationStackSize;
    LineNumberPragma_indentation_t*        IndentationStack = &stack->front[0];
    LineNumberPragma_indentation_t         IndentationUpper;
    LineNumberPragma_indentation_t         IndentationLower;
    (void)start;

    __quex_assert((long)Indentation >= 0);

    if( Indentation > *(stack->back) ) {
        ++(stack->back);
        if( stack->back == stack->memory_end ) {
            LineNumberPragma_MF_error_code_set_if_first(me, E_Error_Indentation_StackOverflow);
            return;
        }
        *(stack->back) = Indentation;

#   line 51 "line-number-pragma.qx"
 printf("((A)) 47"); 
#   line 148 "LineNumberPragma/LineNumberPragma.cpp"

        return;
    }
    else if( Indentation == *(stack->back) ) {

#   line 52 "line-number-pragma.qx"
 printf("((A)) 48"); 
#   line 156 "LineNumberPragma/LineNumberPragma.cpp"

    }
    else  {
        start = stack->back;
        --(stack->back);
        while( Indentation < *(stack->back) ) {
            --(stack->back);
        }

        N = (ptrdiff_t)(start - stack->back);
        (void)N;
        if( Indentation == *(stack->back) ) { 
            /* 'Landing' must happen on indentation border. */

#   line 53 "line-number-pragma.qx"
 printf("((A)) 49"); 
#   line 173 "LineNumberPragma/LineNumberPragma.cpp"

        } else { 
            IndentationStackSize = ((size_t)(1 + start - stack->front));
            IndentationUpper     = stack->back[0];
            IndentationLower     = ((stack->back == stack->front) ? *(stack->front) : *(stack->back - 1));
            (void)IndentationLower;
            (void)IndentationUpper;
            (void)IndentationStack;
            (void)IndentationStackSize;

#   line 54 "line-number-pragma.qx"
self.error_code_set_if_first(E_Error_OnIndentationMisfit);
 printf("((A)) 50"); 
#   line 187 "LineNumberPragma/LineNumberPragma.cpp"

            return;
        }
    }

#   ifdef     self
#       undef self
#   endif


#   undef Lexeme
#   undef LexemeBegin
#   undef LexemeEnd
#   undef LexemeNull
#   undef LexemeL

#undef ColumnN
#undef ColumnNEnd
#undef LineN
#undef LineNEnd

#   undef BASE
#   undef DERIVED

}

void
LineNumberPragma_BASE_on_indentation_bad(LineNumberPragma* me) 
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((LineNumberPragma*)me))


    /* Lexeme setup: 
     *
     * There is a temporary zero stored at the end of each lexeme, if the action 
     * references to the 'Lexeme'. 'LexemeNull' provides a reference to an empty
     * zero terminated string.                                                    */
#if defined(QUEX_OPTION_ASSERTS)
#   define Lexeme       LineNumberPragma_access_Lexeme((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeBegin  LineNumberPragma_access_LexemeBegin((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeL      LineNumberPragma_access_LexemeL((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeEnd    LineNumberPragma_access_LexemeEnd((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#else
#   define Lexeme       (me->buffer._lexeme_start_p)
#   define LexemeBegin  Lexeme
#   define LexemeL      ((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))
#   define LexemeEnd    me->buffer._read_p
#endif

#define LexemeNull      (&LineNumberPragma_LexemeNull)

#define LineNEnd   me->counter._line_number_at_end
#define LineN      me->counter._line_number_at_begin
#define ColumnNEnd me->counter._column_number_at_end
#define ColumnN    me->counter._column_number_at_begin

#   define BASE       (&LineNumberPragma_BASE)
#   define DERIVED    (&LineNumberPragma_DERIVED)

#define BadCharacter  (me->buffer._read_p[-1])

(void)me;


#   line 55 "line-number-pragma.qx"
self.error_code_set_if_first(E_Error_OnIndentationBad);
 printf("((A)) 51"); 
#   line 258 "LineNumberPragma/LineNumberPragma.cpp"


#undef  BadCharacter
#   ifdef     self
#       undef self
#   endif


#   undef Lexeme
#   undef LexemeBegin
#   undef LexemeEnd
#   undef LexemeNull
#   undef LexemeL

#undef ColumnN
#undef ColumnNEnd
#undef LineN
#undef LineNEnd

#   undef BASE
#   undef DERIVED

}


#ifdef QUEX_OPTION_ASSERTS
bool
LineNumberPragma_BASE_has_base(const LineNumberPragma_Mode* Mode) {
    (void)Mode;
return false;
}

bool
LineNumberPragma_BASE_has_entry_from(const LineNumberPragma_Mode* Mode) {
    (void)Mode;
if( Mode == &LineNumberPragma_DERIVED ) {

    return true;

    }

    else {
    return false;
    }
}

bool
LineNumberPragma_BASE_has_exit_to(const LineNumberPragma_Mode* Mode) {
    (void)Mode;
if( Mode == &LineNumberPragma_DERIVED ) {

    return true;

    }

    else {
    return false;
    }
}
#endif    

void
LineNumberPragma_BASE_on_buffer_before_change(void* me /* 'aux' -> 'self' via 'me' */)
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((LineNumberPragma*)me))


    const LineNumberPragma_lexatom_t* BufferBegin = self.buffer.begin(&self.buffer);
    const LineNumberPragma_lexatom_t* BufferEnd   = self.buffer.end(&self.buffer);
    (void)me; (void)BufferBegin; (void)BufferEnd;

}

inline void
LineNumberPragma_Buffer_print_overflow_message(LineNumberPragma_Buffer* buffer); 

void
LineNumberPragma_BASE_on_buffer_overflow(void*  me /* 'aux' -> 'self' via 'me' */)
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((LineNumberPragma*)me))

    const LineNumberPragma_lexatom_t* LexemeBegin = self.buffer._lexeme_start_p;
    const LineNumberPragma_lexatom_t* LexemeEnd   = self.buffer._read_p;
    const size_t             BufferSize  = (size_t)(self.buffer.size(&self.buffer)); 


    /* Try to double the size of the buffer, by default.                      */
    if( ! LineNumberPragma_Buffer_nested_negotiate_extend(&self.buffer, 2.0) ) {
        LineNumberPragma_MF_error_code_set_if_first(&self, E_Error_Buffer_Overflow_LexemeTooLong);
        LineNumberPragma_Buffer_print_overflow_message(&self.buffer);
    }

    (void)me; (void)LexemeBegin; (void)LexemeEnd; (void)BufferSize;
}

void
LineNumberPragma_DERIVED_on_entry(LineNumberPragma* me, const LineNumberPragma_Mode* FromMode) {
    (void)me;
    (void)FromMode;

#   line 49 "line-number-pragma.qx"
#   ifdef QUEX_OPTION_ASSERTS
    LineNumberPragma_DERIVED.has_entry_from(FromMode);
#   endif
 printf("((A)) 45"); 
#   line 370 "LineNumberPragma/LineNumberPragma.cpp"

}

void
LineNumberPragma_DERIVED_on_exit(LineNumberPragma* me, const LineNumberPragma_Mode* ToMode)  {
    (void)me;
    (void)ToMode;

#   line 50 "line-number-pragma.qx"
#   ifdef QUEX_OPTION_ASSERTS
    LineNumberPragma_DERIVED.has_exit_to(ToMode);
#   endif
 printf("((A)) 46"); 
#   line 384 "LineNumberPragma/LineNumberPragma.cpp"

}


void
LineNumberPragma_DERIVED_on_indentation(LineNumberPragma*    me, 
                LineNumberPragma_indentation_t  Indentation, 
                LineNumberPragma_lexatom_t*     Begin) 
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((LineNumberPragma*)me))


    /* Lexeme setup: 
     *
     * There is a temporary zero stored at the end of each lexeme, if the action 
     * references to the 'Lexeme'. 'LexemeNull' provides a reference to an empty
     * zero terminated string.                                                    */
#if defined(QUEX_OPTION_ASSERTS)
#   define Lexeme       LineNumberPragma_access_Lexeme((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeBegin  LineNumberPragma_access_LexemeBegin((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeL      LineNumberPragma_access_LexemeL((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeEnd    LineNumberPragma_access_LexemeEnd((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#else
#   define Lexeme       (me->buffer._lexeme_start_p)
#   define LexemeBegin  Lexeme
#   define LexemeL      ((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))
#   define LexemeEnd    me->buffer._read_p
#endif

#define LexemeNull      (&LineNumberPragma_LexemeNull)

#define LineNEnd   me->counter._line_number_at_end
#define LineN      me->counter._line_number_at_begin
#define ColumnNEnd me->counter._column_number_at_end
#define ColumnN    me->counter._column_number_at_begin

#   define BASE       (&LineNumberPragma_BASE)
#   define DERIVED    (&LineNumberPragma_DERIVED)


    (void)me;
    (void)Indentation;
    (void)Begin;

    LineNumberPragma_IndentationStack*  stack = &me->counter._indentation_stack;
    LineNumberPragma_indentation_t*        start = 0x0;
    ptrdiff_t                     N = (ptrdiff_t)-1;
    size_t                        IndentationStackSize;
    LineNumberPragma_indentation_t*        IndentationStack = &stack->front[0];
    LineNumberPragma_indentation_t         IndentationUpper;
    LineNumberPragma_indentation_t         IndentationLower;
    (void)start;

    __quex_assert((long)Indentation >= 0);

    if( Indentation > *(stack->back) ) {
        ++(stack->back);
        if( stack->back == stack->memory_end ) {
            LineNumberPragma_MF_error_code_set_if_first(me, E_Error_Indentation_StackOverflow);
            return;
        }
        *(stack->back) = Indentation;

#   line 51 "line-number-pragma.qx"
 printf("((A)) 47"); 
#   line 453 "LineNumberPragma/LineNumberPragma.cpp"

        return;
    }
    else if( Indentation == *(stack->back) ) {

#   line 52 "line-number-pragma.qx"
 printf("((A)) 48"); 
#   line 461 "LineNumberPragma/LineNumberPragma.cpp"

    }
    else  {
        start = stack->back;
        --(stack->back);
        while( Indentation < *(stack->back) ) {
            --(stack->back);
        }

        N = (ptrdiff_t)(start - stack->back);
        (void)N;
        if( Indentation == *(stack->back) ) { 
            /* 'Landing' must happen on indentation border. */

#   line 53 "line-number-pragma.qx"
 printf("((A)) 49"); 
#   line 478 "LineNumberPragma/LineNumberPragma.cpp"

        } else { 
            IndentationStackSize = ((size_t)(1 + start - stack->front));
            IndentationUpper     = stack->back[0];
            IndentationLower     = ((stack->back == stack->front) ? *(stack->front) : *(stack->back - 1));
            (void)IndentationLower;
            (void)IndentationUpper;
            (void)IndentationStack;
            (void)IndentationStackSize;

#   line 54 "line-number-pragma.qx"
self.error_code_set_if_first(E_Error_OnIndentationMisfit);
 printf("((A)) 50"); 
#   line 492 "LineNumberPragma/LineNumberPragma.cpp"

            return;
        }
    }

#   ifdef     self
#       undef self
#   endif


#   undef Lexeme
#   undef LexemeBegin
#   undef LexemeEnd
#   undef LexemeNull
#   undef LexemeL

#undef ColumnN
#undef ColumnNEnd
#undef LineN
#undef LineNEnd

#   undef BASE
#   undef DERIVED

}

void
LineNumberPragma_DERIVED_on_indentation_bad(LineNumberPragma* me) 
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((LineNumberPragma*)me))


    /* Lexeme setup: 
     *
     * There is a temporary zero stored at the end of each lexeme, if the action 
     * references to the 'Lexeme'. 'LexemeNull' provides a reference to an empty
     * zero terminated string.                                                    */
#if defined(QUEX_OPTION_ASSERTS)
#   define Lexeme       LineNumberPragma_access_Lexeme((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeBegin  LineNumberPragma_access_LexemeBegin((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeL      LineNumberPragma_access_LexemeL((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeEnd    LineNumberPragma_access_LexemeEnd((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#else
#   define Lexeme       (me->buffer._lexeme_start_p)
#   define LexemeBegin  Lexeme
#   define LexemeL      ((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))
#   define LexemeEnd    me->buffer._read_p
#endif

#define LexemeNull      (&LineNumberPragma_LexemeNull)

#define LineNEnd   me->counter._line_number_at_end
#define LineN      me->counter._line_number_at_begin
#define ColumnNEnd me->counter._column_number_at_end
#define ColumnN    me->counter._column_number_at_begin

#   define BASE       (&LineNumberPragma_BASE)
#   define DERIVED    (&LineNumberPragma_DERIVED)

#define BadCharacter  (me->buffer._read_p[-1])

(void)me;


#   line 55 "line-number-pragma.qx"
self.error_code_set_if_first(E_Error_OnIndentationBad);
 printf("((A)) 51"); 
#   line 563 "LineNumberPragma/LineNumberPragma.cpp"


#undef  BadCharacter
#   ifdef     self
#       undef self
#   endif


#   undef Lexeme
#   undef LexemeBegin
#   undef LexemeEnd
#   undef LexemeNull
#   undef LexemeL

#undef ColumnN
#undef ColumnNEnd
#undef LineN
#undef LineNEnd

#   undef BASE
#   undef DERIVED

}


#ifdef QUEX_OPTION_ASSERTS
bool
LineNumberPragma_DERIVED_has_base(const LineNumberPragma_Mode* Mode) {
    (void)Mode;
if( Mode == &LineNumberPragma_BASE ) {

    return true;

    }

    else {
    return false;
    }
}

bool
LineNumberPragma_DERIVED_has_entry_from(const LineNumberPragma_Mode* Mode) {
    (void)Mode;
if( Mode == &LineNumberPragma_DERIVED ) {

    return true;

    }

    else if( Mode == &LineNumberPragma_BASE ) {

    return true;

    }

    else {
    return false;
    }
}

bool
LineNumberPragma_DERIVED_has_exit_to(const LineNumberPragma_Mode* Mode) {
    (void)Mode;
if( Mode == &LineNumberPragma_DERIVED ) {

    return true;

    }

    else if( Mode == &LineNumberPragma_BASE ) {

    return true;

    }

    else {
    return false;
    }
}
#endif    

void
LineNumberPragma_DERIVED_on_buffer_before_change(void* me /* 'aux' -> 'self' via 'me' */)
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((LineNumberPragma*)me))


    const LineNumberPragma_lexatom_t* BufferBegin = self.buffer.begin(&self.buffer);
    const LineNumberPragma_lexatom_t* BufferEnd   = self.buffer.end(&self.buffer);
    (void)me; (void)BufferBegin; (void)BufferEnd;

}

inline void
LineNumberPragma_Buffer_print_overflow_message(LineNumberPragma_Buffer* buffer); 

void
LineNumberPragma_DERIVED_on_buffer_overflow(void*  me /* 'aux' -> 'self' via 'me' */)
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((LineNumberPragma*)me))

    const LineNumberPragma_lexatom_t* LexemeBegin = self.buffer._lexeme_start_p;
    const LineNumberPragma_lexatom_t* LexemeEnd   = self.buffer._read_p;
    const size_t             BufferSize  = (size_t)(self.buffer.size(&self.buffer)); 


    /* Try to double the size of the buffer, by default.                      */
    if( ! LineNumberPragma_Buffer_nested_negotiate_extend(&self.buffer, 2.0) ) {
        LineNumberPragma_MF_error_code_set_if_first(&self, E_Error_Buffer_Overflow_LexemeTooLong);
        LineNumberPragma_Buffer_print_overflow_message(&self.buffer);
    }

    (void)me; (void)LexemeBegin; (void)LexemeEnd; (void)BufferSize;
}
#undef self
#undef LexemeNull
#undef FLUSH

static void
LineNumberPragma_BASE_counter_on_arbitrary_lexeme(LineNumberPragma* me, LineNumberPragma_lexatom_t* LexemeBegin, LineNumberPragma_lexatom_t* LexemeEnd)
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((LineNumberPragma*)me))
/*  'QUEX_GOTO_STATE' requires 'QUEX_LABEL_STATE_ROUTER' */
#   define QUEX_LABEL_STATE_ROUTER _122
    LineNumberPragma_lexatom_t    input                   = (LineNumberPragma_lexatom_t)(0x00);
    LineNumberPragma_goto_label_t target_state_index      = (LineNumberPragma_goto_label_t)-1;
    LineNumberPragma_goto_label_t target_state_else_index = (LineNumberPragma_goto_label_t)-1;
#ifdef QUEX_OPTION_DEBUG_SHOW_EXT
    LineNumberPragma_lexatom_t** position = (LineNumberPragma_lexatom_t**)0;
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
_105:
    /* (511 from BEFORE_ENTRY)  */
    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _112;


    __quex_debug_init_state("BASE:skip", 511);
switch( input ) {
case 0x0: goto _112;
case 0x9: goto _107;
case 0xA: goto _106;
default: goto _108;
}


    __quex_assert_no_passage();
_112:
    /* (DROP_OUT from 511)  */
goto _116;

    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_109:
    /* (DROP_OUT from 505)  */
goto _113;


    __quex_assert_no_passage();
_110:
    /* (DROP_OUT from 507)  */
goto _114;


    __quex_assert_no_passage();
_111:
    /* (DROP_OUT from 509)  */
goto _115;


    __quex_assert_no_passage();
_106:
    /* (505 from 511)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _109;


    __quex_debug_state(505);
goto _109;


    __quex_assert_no_passage();
_107:
    /* (507 from 511)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _110;


    __quex_debug_state(507);
goto _110;


    __quex_assert_no_passage();
_108:
    /* (509 from 511)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _111;


    __quex_debug_state(509);
goto _111;

    /* (*) Terminal states _______________________________________________________
     *
     * States that implement actions of the 'winner patterns.                     */
_113:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter (single step)>\n");
    me->counter._line_number_at_end += ((size_t)1); __quex_debug_counter();

    me->counter._column_number_at_end = (1); __quex_debug_counter();
    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _105;

_114:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter (single step)>\n");

self.counter._column_number_at_end -= 1;
self.counter._column_number_at_end &= ~ ((size_t)0x3);
self.counter._column_number_at_end += 4 + 1;


    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _105;

_115:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter (single step)>\n");
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();

    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _105;

_116:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter exit>\n");
goto _104;

if(0) {
    /* Avoid unreferenced labels. */
    goto _113;
    goto _114;
    goto _115;
    goto _116;
}
_124: /* COUNT TERMINAL: BAD_LEXATOM */
;
_123: /* COUNT TERMINAL: FAILURE     */
goto _104;
_104:
/* Assert: lexeme in codec's character boundaries. */

     __quex_assert(me->buffer._read_p == LexemeEnd);
    me->buffer._lexeme_start_p = LexemeBegin;
    return;
    __quex_assert_no_passage();
    goto _122; /* prevent unused label */
_122:

#undef self


#undef QUEX_LABEL_STATE_ROUTER


     goto _122; /* in QUEX_GOTO_STATE       */
     goto _124; /* to BAD_LEXATOM           */

    /* Avoid compiler warning: 'Unused labels' */

    goto _123;
    (void)target_state_index;
    (void)target_state_else_index;
}

#include "LineNumberPragma/lib/buffer/Buffer"
#include "LineNumberPragma/lib/token/TokenQueue"

#ifdef    CONTINUE
#   undef CONTINUE
#endif
#define   CONTINUE do { goto _203; } while(0)

#ifdef    FLUSH
#   undef FLUSH
#endif
#define   FLUSH   do { goto _202; } while(0)

void  
LineNumberPragma_BASE_analyzer_function(LineNumberPragma* me) 
{
    /* NOTE: Different modes correspond to different analyzer functions. The 
     *       analyzer functions are all located inside the main class as static
     *       functions. That means, they are something like 'globals'. They 
     *       receive a pointer to the lexical analyzer, since static members do
     *       not have access to the 'this' pointer.                          */
#   ifdef     self
#       undef self
#   endif
#   define self (*((LineNumberPragma*)me))
#   define BASE       (&LineNumberPragma_BASE)
#   define DERIVED    (&LineNumberPragma_DERIVED)
/*  'QUEX_GOTO_STATE' requires 'QUEX_LABEL_STATE_ROUTER' */
#   define QUEX_LABEL_STATE_ROUTER _205

    /* Lexeme setup: 
     *
     * There is a temporary zero stored at the end of each lexeme, if the action 
     * references to the 'Lexeme'. 'LexemeNull' provides a reference to an empty
     * zero terminated string.                                                    */
#if defined(QUEX_OPTION_ASSERTS)
#   define Lexeme       LineNumberPragma_access_Lexeme((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeBegin  LineNumberPragma_access_LexemeBegin((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeL      LineNumberPragma_access_LexemeL((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeEnd    LineNumberPragma_access_LexemeEnd((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#else
#   define Lexeme       (me->buffer._lexeme_start_p)
#   define LexemeBegin  Lexeme
#   define LexemeL      ((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))
#   define LexemeEnd    me->buffer._read_p
#endif

#define LexemeNull      (&LineNumberPragma_LexemeNull)
#define LineNEnd   me->counter._line_number_at_end
#define LineN      me->counter._line_number_at_begin
#define ColumnNEnd me->counter._column_number_at_end
#define ColumnN    me->counter._column_number_at_begin
    LineNumberPragma_lexatom_t    input                      = (LineNumberPragma_lexatom_t)(0x00);
    int                  pre_context_19_fulfilled_f = 0;
    LineNumberPragma_lexatom_t**  position                   = 0x0;
    const size_t         PositionRegisterN          = (size_t)0;
    LineNumberPragma_goto_label_t target_state_else_index    = (LineNumberPragma_goto_label_t)-1;
    LineNumberPragma_goto_label_t target_state_index         = (LineNumberPragma_goto_label_t)-1;
    E_LoadResult         load_result                = E_LoadResult_VOID;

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
_204:
    me->buffer._lexeme_start_p = me->buffer._read_p;
    QUEX_LineNumberPragma_LEXEME_TERMINATING_ZERO_UNDO(&me->buffer);

    /* (533 from BEFORE_ENTRY)  */
    --(me->buffer._read_p);

_132:
    input = *(me->buffer._read_p);


    __quex_debug_init_state("%s:Pre-Context:%s", 533);
if     ( input == 0x41 )  goto _127;
else if( input == 0x0 )   goto _130;
else                      goto _128;


    __quex_assert_no_passage();
_129:
    /* (533 from RELOAD_BACKWARD)  */
    goto _132;


    __quex_assert_no_passage();
_128:
    /* (DROP_OUT from 532) (DROP_OUT from 533)  */

goto _126;

    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_127:
    /* (532 from 533)  */
    pre_context_19_fulfilled_f = 1;
    __quex_debug("pre_context_19_fulfilled_f = true\n");

    --(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(532);
goto _128;
_126:
if( (me->buffer._backup_lexatom_index_of_lexeme_start_p) != ((QUEX_TYPE_STREAM_POSITION)-1) ) {

if( false == LineNumberPragma_Buffer_seek(&me->buffer, (me->buffer._backup_lexatom_index_of_lexeme_start_p)) ) {

self.error_code_set_if_first(E_Error_File_SeekFailed);

FLUSH;
}
me->buffer._lexeme_start_p = me->buffer._read_p;
(me->buffer._backup_lexatom_index_of_lexeme_start_p) = ((QUEX_TYPE_STREAM_POSITION)-1);
} else {
me->buffer._read_p = me->buffer._lexeme_start_p;
}
_136:
    /* (558 from BEFORE_ENTRY) (558 from RELOAD_FORWARD)  */

    input = *(me->buffer._read_p);


    __quex_debug_init_state("BASE:Core", 558);
switch( input ) {
case 0x0: goto _153;
case 0xA: goto _137;
case 0xD: goto _138;
case 0x2F: goto _139;
case 0x41: goto _141;
case 0x42: goto _143;
case 0x43: goto _141;
default: goto _145;
}


    __quex_assert_no_passage();
_145:
    /* (DROP_OUT from 548) (DROP_OUT from 550) (DROP_OUT from 558)  */

    me->buffer._read_p = me->buffer._lexeme_start_p + 1;
goto _49;
_158:
    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_144:
    /* (DROP_OUT from 547)  */
goto _26;


    __quex_assert_no_passage();
_146:
    /* (DROP_OUT from 551)  */
goto _45;


    __quex_assert_no_passage();
_147:
    /* (DROP_OUT from 553) (DROP_OUT from 559)  */
goto _46;


    __quex_assert_no_passage();
_148:
    /* (DROP_OUT from 555)  */
if( pre_context_19_fulfilled_f ) {
    me->buffer._read_p -= 1;
goto _47;
}

    me->buffer._read_p -= 1;
goto _46;
    goto _158;


    __quex_assert_no_passage();
_137:
    /* (547 from 548) (547 from 558)  */

    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(547);
goto _144;


    __quex_assert_no_passage();
_149:
    /* (548 from RELOAD_FORWARD)  */
_163:
    input = *(me->buffer._read_p);


    __quex_debug_state(548);
if     ( input == 0xA )  goto _137;
else if( input == 0x0 )  goto _150;
else                     goto _145;


    __quex_assert_no_passage();
_138:
    /* (548 from 558)  */
    ++(me->buffer._read_p);

    goto _163;


    __quex_assert_no_passage();
_151:
    /* (550 from RELOAD_FORWARD)  */
_165:
    input = *(me->buffer._read_p);


    __quex_debug_state(550);
if     ( input == 0x2A )  goto _140;
else if( input == 0x0 )   goto _152;
else                      goto _145;


    __quex_assert_no_passage();
_139:
    /* (550 from 558)  */
    ++(me->buffer._read_p);

    goto _165;


    __quex_assert_no_passage();
_140:
    /* (551 from 550)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(551);
goto _146;


    __quex_assert_no_passage();
_141:
    /* (553 from 558)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(553);
goto _147;


    __quex_assert_no_passage();
_142:
    /* (555 from 559)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(555);
goto _148;


    __quex_assert_no_passage();
_154:
    /* (559 from RELOAD_FORWARD)  */
_170:
    input = *(me->buffer._read_p);


    __quex_debug_state(559);
if     ( input == 0x43 )  goto _142;
else if( input == 0x0 )   goto _155;
else                      goto _147;


    __quex_assert_no_passage();
_143:
    /* (559 from 558)  */
    ++(me->buffer._read_p);

    goto _170;
_2:
    /* (159 from BEFORE_ENTRY)  */
    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

_172:
    input = *(me->buffer._read_p);


    __quex_debug_init_state("BASE:Extra", 159);
switch( input ) {
case 0x0: goto _13;
case 0x9: goto _5;
case 0x20: goto _6;
default: goto _8;
}


    __quex_assert_no_passage();
_11:
    /* (159 from RELOAD_FORWARD)  */
    goto _172;


    __quex_assert_no_passage();
_8:
    /* (DROP_OUT from 157) (DROP_OUT from 159)  */

goto _23;

    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_7:
    /* (DROP_OUT from 156)  */
goto _22;


    __quex_assert_no_passage();
_5:
    /* (156 from 159)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(156);
goto _7;


    __quex_assert_no_passage();
_6:
    /* (157 from 157) (157 from 159)  */

    ++(me->buffer._read_p);

_178:
    input = *(me->buffer._read_p);


    __quex_debug_state(157);
if     ( input == 0x20 )  goto _6;
else if( input == 0x0 )   goto _10;
else                      goto _8;


    __quex_assert_no_passage();
_9:
    /* (157 from RELOAD_FORWARD)  */
    goto _178;
_3:
    /* (163 from BEFORE_ENTRY) (163 from RELOAD_FORWARD)  */

    input = *(me->buffer._read_p);


    __quex_debug_init_state("BASE:Extra", 163);
switch( input ) {
case 0x0: goto _19;
case 0xA: goto _14;
case 0xD: goto _15;
default: goto _16;
}


    __quex_assert_no_passage();
_18:
    /* (DROP_OUT from 165)  */
    me->buffer._read_p -= 1;
goto _24;

    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_16:
    /* (DROP_OUT from 163)  */
goto _24;


    __quex_assert_no_passage();
_17:
    /* (DROP_OUT from 164)  */
goto _25;


    __quex_assert_no_passage();
_14:
    /* (164 from 163) (164 from 165)  */

    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(164);
goto _17;


    __quex_assert_no_passage();
_20:
    /* (165 from RELOAD_FORWARD)  */
_185:
    input = *(me->buffer._read_p);


    __quex_debug_state(165);
if     ( input == 0xA )  goto _14;
else if( input == 0x0 )  goto _21;
else                     goto _18;


    __quex_assert_no_passage();
_15:
    /* (165 from 163)  */
    ++(me->buffer._read_p);

    goto _185;
_27:
    /* (257 from BEFORE_ENTRY)  */
    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

_187:
    input = *(me->buffer._read_p);


    __quex_debug_init_state("BASE:Extra", 257);
if     ( input == 0x2A )  goto _31;
else if( input == 0x0 )   goto _33;
else                      goto _30;


    __quex_assert_no_passage();
_32:
    /* (257 from RELOAD_FORWARD)  */
    goto _187;


    __quex_assert_no_passage();
_30:
    /* (257 from 257)  */
    ++(me->buffer._read_p);

    goto _187;


    __quex_assert_no_passage();
_31:
    /* (DROP_OUT from 257)  */
goto _42;

    __quex_debug(" Drop-Out Catcher\n");
_28:
    /* (271 from BEFORE_ENTRY)  */
    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

_190:
    input = *(me->buffer._read_p);


    __quex_debug_init_state("BASE:Extra", 271);
if     ( input == 0x2A )  goto _35;
else if( input == 0x0 )   goto _39;
else                      goto _37;


    __quex_assert_no_passage();
_38:
    /* (271 from RELOAD_FORWARD)  */
    goto _190;


    __quex_assert_no_passage();
_37:
    /* (DROP_OUT from 271) (DROP_OUT from 272)  */

goto _44;

    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_36:
    /* (DROP_OUT from 267)  */
goto _43;


    __quex_assert_no_passage();
_40:
    /* (272 from RELOAD_FORWARD)  */
_194:
    input = *(me->buffer._read_p);


    __quex_debug_state(272);
if     ( input == 0x2F )  goto _34;
else if( input == 0x0 )   goto _41;
else                      goto _37;


    __quex_assert_no_passage();
_35:
    /* (272 from 271)  */
    ++(me->buffer._read_p);

    goto _194;


    __quex_assert_no_passage();
_34:
    /* (267 from 272)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(267);
goto _36;

    /* (*) Terminal states _______________________________________________________
     *
     * States that implement actions of the 'winner patterns.                     */
_46:
    __quex_debug("* TERMINAL [ABC]\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();


#   line 56 "line-number-pragma.qx"
 printf("((A)) 52"); 
#   line 1430 "LineNumberPragma/LineNumberPragma.cpp"
{

#   line 62 "line-number-pragma.qx"

        /**/
        printf("((A)) 59");
    
#   line 1438 "LineNumberPragma/LineNumberPragma.cpp"

}
FLUSH;
_47:
    __quex_debug("* TERMINAL A/B/C\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();


#   line 56 "line-number-pragma.qx"
 printf("((A)) 52"); 
#   line 1451 "LineNumberPragma/LineNumberPragma.cpp"
{

#   line 66 "line-number-pragma.qx"

        printf("((A)) 62");
    
#   line 1458 "LineNumberPragma/LineNumberPragma.cpp"

}
FLUSH;
_22:
    __quex_debug("* TERMINAL <bad indentation_character>\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;

self.counter._column_number_at_end -= 1;
self.counter._column_number_at_end &= ~ ((size_t)0x3);
self.counter._column_number_at_end += 4 * ((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p)) + 1;


    LineNumberPragma_BASE_on_indentation_bad(me);

    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

return;

_23:
    __quex_debug("* TERMINAL <whitespace>\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))); __quex_debug_counter();

    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _3;

_24:
    __quex_debug("* TERMINAL <accept_on_nothing>\n");
    LineNumberPragma_BASE_on_indentation(me, (LineNumberPragma_indentation_t)me->counter._column_number_at_end, LexemeNull);

    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _4;

_25:
    __quex_debug("* TERMINAL <newline>\n");
LineNumberPragma_BASE_counter_on_arbitrary_lexeme((LineNumberPragma*)me, LexemeBegin, (me->buffer._read_p));

goto _2;

_45:
    __quex_debug("* TERMINAL <skip range>\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)2); __quex_debug_counter();

goto _27;

_43:
    __quex_debug("* TERMINAL <closer>\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))); __quex_debug_counter();

goto _4;

_42:
    __quex_debug("* TERMINAL <not first repeated>\n");
LineNumberPragma_BASE_counter_on_arbitrary_lexeme((LineNumberPragma*)me, LexemeBegin, (me->buffer._read_p));

    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _28;

_44:
    __quex_debug("* TERMINAL <no delimiter match>\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))); __quex_debug_counter();

goto _27;

_48:
    __quex_debug("* TERMINAL BAD_LEXATOM\n");
LineNumberPragma_BASE_counter_on_arbitrary_lexeme((LineNumberPragma*)me, LexemeBegin, (me->buffer._read_p));

    LineNumberPragma_BASE_on_indentation(me, (LineNumberPragma_indentation_t)me->counter._column_number_at_end, LexemeNull);

#   line 56 "line-number-pragma.qx"
 printf("((A)) 52"); 
#   line 1542 "LineNumberPragma/LineNumberPragma.cpp"
{
#define BadLexatom ((me->buffer._read_p > me->buffer._memory._front && me->buffer._read_p <= me->buffer.input.end_p) ? (me->buffer._read_p[-1]) : (LineNumberPragma_lexatom_t)-1)
self.error_code_set_if_first(E_Error_OnBadLexatom);
self.send(QUEX_TKN_TERMINATION);
return;
#undef BadLexatom

}
    /* Bad lexatom detection FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_12:
    __quex_debug("* TERMINAL END_OF_STREAM\n");
LineNumberPragma_BASE_counter_on_arbitrary_lexeme((LineNumberPragma*)me, LexemeBegin, (me->buffer._read_p));

    LineNumberPragma_BASE_on_indentation(me, (LineNumberPragma_indentation_t)me->counter._column_number_at_end, LexemeNull);

#   line 56 "line-number-pragma.qx"
 printf("((A)) 52"); 
#   line 1563 "LineNumberPragma/LineNumberPragma.cpp"
{

#   line 60 "line-number-pragma.qx"
 printf("((A)) 56"); 
#   line 1568 "LineNumberPragma/LineNumberPragma.cpp"

}
    /* End of Stream FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_26:
    __quex_debug("* TERMINAL <indentation handler>\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._line_number_at_end += ((size_t)1); __quex_debug_counter();

    me->counter._column_number_at_end = (1); __quex_debug_counter();
goto _2;

_50:
    __quex_debug("* TERMINAL LOAD_FAILURE\n");
LineNumberPragma_BASE_counter_on_arbitrary_lexeme((LineNumberPragma*)me, LexemeBegin, (me->buffer._read_p));

    LineNumberPragma_BASE_on_indentation(me, (LineNumberPragma_indentation_t)me->counter._column_number_at_end, LexemeNull);

#   line 56 "line-number-pragma.qx"
 printf("((A)) 52"); 
#   line 1592 "LineNumberPragma/LineNumberPragma.cpp"
{
self.error_code_set_if_first(E_Error_OnLoadFailure);
self.send(QUEX_TKN_TERMINATION);
return;

}
    /* Load failure FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_49:
    __quex_debug("* TERMINAL FAILURE\n");
LineNumberPragma_BASE_counter_on_arbitrary_lexeme((LineNumberPragma*)me, LexemeBegin, (me->buffer._read_p));

{

#   line 58 "line-number-pragma.qx"
self.error_code_set_if_first(E_Error_OnFailure);
 printf("((A)) 54"); 
#   line 1612 "LineNumberPragma/LineNumberPragma.cpp"

}
return;
_29:
    __quex_debug("* TERMINAL SKIP_RANGE_OPEN\n");
LineNumberPragma_BASE_counter_on_arbitrary_lexeme((LineNumberPragma*)me, LexemeBegin, (me->buffer._read_p));

    LineNumberPragma_BASE_on_indentation(me, (LineNumberPragma_indentation_t)me->counter._column_number_at_end, LexemeNull);

#   line 56 "line-number-pragma.qx"
 printf("((A)) 52"); 
#   line 1624 "LineNumberPragma/LineNumberPragma.cpp"
{
#define Counter counter

#   line 59 "line-number-pragma.qx"
self.error_code_set_if_first(E_Error_OnSkipRangeOpen);
 printf("((A)) 55"); 
#   line 1631 "LineNumberPragma/LineNumberPragma.cpp"

}
    /* End of Stream appeared, while scanning for end of skip-range.
     */
return;
if(0) {
    /* Avoid unreferenced labels. */
    goto _46;
    goto _47;
    goto _22;
    goto _23;
    goto _24;
    goto _25;
    goto _45;
    goto _43;
    goto _42;
    goto _44;
    goto _48;
    goto _12;
    goto _26;
    goto _50;
    goto _49;
    goto _29;
}
    __quex_assert_no_passage();
    goto _205; /* prevent unused label */
_205:
switch( target_state_index ) {
case 3: {
goto _3;}
case 8: {
goto _8;}
case 9: {
goto _9;}
case 11: {
goto _11;}
case 12: {
goto _12;}
case 18: {
goto _18;}
case 20: {
goto _20;}
case 29: {
goto _29;}
case 32: {
goto _32;}
case 38: {
goto _38;}
case 40: {
goto _40;}
case 128: {
goto _128;}
case 129: {
goto _129;}
case 136: {
goto _136;}
case 145: {
goto _145;}
case 147: {
goto _147;}
case 149: {
goto _149;}
case 151: {
goto _151;}
case 154: {
goto _154;}
default: {
goto _154;}
}


    __quex_assert_no_passage();
_13:
    /* (RELOAD_FORWARD from 159)  */
    target_state_index = 11; target_state_else_index = 12;

_197:
if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _8;

_198:
LineNumberPragma_BASE_counter_on_arbitrary_lexeme((LineNumberPragma*)me, LexemeBegin, (me->buffer._read_p));

    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

_196:

    __quex_debug3("RELOAD_FORWARD: success->%i; failure->%i", 
                  (int)target_state_index, (int)target_state_else_index);
    __quex_assert(*(me->buffer._read_p) == QUEX_LineNumberPragma_SETTING_BUFFER_LEXATOM_BUFFER_BORDER);
    
    __quex_debug_reload_before();                 
    /* Callbacks: 'on_buffer_before_change()' and 'on_buffer_overflow()'
     * are called during load process upon occurrence.                        */
    load_result = LineNumberPragma_Buffer_load_forward(&me->buffer, (LineNumberPragma_lexatom_t**)position, PositionRegisterN);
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
    case E_LoadResult_ENCODING_ERROR: goto _48;
    case E_LoadResult_OVERFLOW:       LineNumberPragma_MF_error_code_set_if_first(me, E_Error_Buffer_Overflow_LexemeTooLong); FLUSH;
    default:                          __quex_assert(false);
    }


    __quex_assert_no_passage();
_10:
    /* (RELOAD_FORWARD from 157)  */
    target_state_index = 9; target_state_else_index = 8;

    goto _197;


    __quex_assert_no_passage();
_41:
    /* (RELOAD_FORWARD from 272)  */
    target_state_index = 40; target_state_else_index = 29;

    goto _199;


    __quex_assert_no_passage();
_152:
    /* (RELOAD_FORWARD from 550)  */
    target_state_index = 151; target_state_else_index = 145;

    goto _200;


    __quex_assert_no_passage();
_153:
    /* (RELOAD_FORWARD from 558)  */
    target_state_index = 136; target_state_else_index = 12;

    goto _200;


    __quex_assert_no_passage();
_19:
    /* (RELOAD_FORWARD from 163)  */
    target_state_index = 3; target_state_else_index = 12;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _16;

    goto _196;


    __quex_assert_no_passage();
_21:
    /* (RELOAD_FORWARD from 165)  */
    target_state_index = 20; target_state_else_index = 18;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _18;

    goto _196;


    __quex_assert_no_passage();
_33:
    /* (RELOAD_FORWARD from 257)  */
    target_state_index = 32; target_state_else_index = 29;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _30;

    goto _198;


    __quex_assert_no_passage();
_155:
    /* (RELOAD_FORWARD from 559)  */
    target_state_index = 154; target_state_else_index = 147;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _147;

    goto _196;


    __quex_assert_no_passage();
_39:
    /* (RELOAD_FORWARD from 271)  */
    target_state_index = 38; target_state_else_index = 29;

_199:
if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _37;

    goto _196;


    __quex_assert_no_passage();
_150:
    /* (RELOAD_FORWARD from 548)  */
    target_state_index = 149; target_state_else_index = 145;

_200:
if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _145;

    goto _196;


    __quex_assert_no_passage();
_130:
    /* (RELOAD_BACKWARD from 533)  */
    target_state_index = 129; target_state_else_index = 128;

if( me->buffer._read_p != (me->buffer._memory._front) ) goto _128;



    __quex_debug3("RELOAD_BACKWARD: success->%i; failure->%i", 
                  (int)target_state_index, (int)target_state_else_index);
    __quex_assert(input == QUEX_LineNumberPragma_SETTING_BUFFER_LEXATOM_BUFFER_BORDER);

    __quex_debug_reload_before();                 
    /* Callbacks: 'on_buffer_before_change()' and 'on_buffer_overflow()'
     * are called during load process upon occurrence.                        */
    load_result = LineNumberPragma_Buffer_load_backward(&me->buffer);
    __quex_debug_reload_after(load_result);

    switch( load_result ) {
    case E_LoadResult_DONE:           { target_state_index = target_state_index; goto QUEX_LABEL_STATE_ROUTER; }      
    case E_LoadResult_NO_MORE_DATA:   { target_state_index = target_state_else_index; goto QUEX_LABEL_STATE_ROUTER; } 
    case E_LoadResult_ENCODING_ERROR: goto _48;
    case E_LoadResult_FAILURE:        LineNumberPragma_MF_error_code_set_if_first(me, E_Error_OnLoadFailure); FLUSH; 
    default:                          __quex_assert(false);
    }

_202:
/* FLUSH: return after executing 'on_after_match' code. */

#   line 57 "line-number-pragma.qx"
 printf("((A)) 53"); 
#   line 1872 "LineNumberPragma/LineNumberPragma.cpp"
    return;


_203:
/* CONTINUE -- after executing 'on_after_match' code. */

#   line 57 "line-number-pragma.qx"
 printf("((A)) 53"); 
#   line 1881 "LineNumberPragma/LineNumberPragma.cpp"

_4:
/* CONTINUE -- without executing 'on_after_match' (e.g. on FAILURE). */


    /* Mode change = another function takes over the analysis.
     * => After mode change the analyzer function needs to be quit!
     * ASSERT: 'CONTINUE' after mode change is not allowed.                   */
    __quex_assert(   me->DEBUG_analyzer_function_at_entry 
                  == me->current_analyzer_function);


    if( LineNumberPragma_TokenQueue_is_full(&self._token_queue) ) {
        return;
    }

    pre_context_19_fulfilled_f = 0;

goto _204;

    __quex_assert_no_passage();

    /* Following labels are referenced in macros. It cannot be detected
     * whether the macros are applied in user code or not. To avoid compiler.
     * warnings of unused labels, they are referenced in unreachable code.   */
    goto _202; /* in FLUSH                 */
    goto _203; /* in CONTINUE              */
    goto _4; /* in CONTINUE and skippers */

    goto _205; /* in QUEX_GOTO_STATE       */


    /* Prevent compiler warning 'unused variable'.                           */
    (void)LineNumberPragma_LexemeNull;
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
#   undef BASE
#   undef DERIVED
#   undef self
#   undef QUEX_LABEL_STATE_ROUTER
}
static void
LineNumberPragma_DERIVED_counter_on_arbitrary_lexeme(LineNumberPragma* me, LineNumberPragma_lexatom_t* LexemeBegin, LineNumberPragma_lexatom_t* LexemeEnd)
{
(void)me; (void)LexemeBegin; (void)LexemeEnd;
LineNumberPragma_BASE_counter_on_arbitrary_lexeme((LineNumberPragma*)me, LexemeBegin, (me->buffer._read_p));
}

#include "LineNumberPragma/lib/buffer/Buffer"
#include "LineNumberPragma/lib/token/TokenQueue"

#ifdef    CONTINUE
#   undef CONTINUE
#endif
#define   CONTINUE do { goto _287; } while(0)

#ifdef    FLUSH
#   undef FLUSH
#endif
#define   FLUSH   do { goto _286; } while(0)

void  
LineNumberPragma_DERIVED_analyzer_function(LineNumberPragma* me) 
{
    /* NOTE: Different modes correspond to different analyzer functions. The 
     *       analyzer functions are all located inside the main class as static
     *       functions. That means, they are something like 'globals'. They 
     *       receive a pointer to the lexical analyzer, since static members do
     *       not have access to the 'this' pointer.                          */
#   ifdef     self
#       undef self
#   endif
#   define self (*((LineNumberPragma*)me))
#   define BASE       (&LineNumberPragma_BASE)
#   define DERIVED    (&LineNumberPragma_DERIVED)
/*  'QUEX_GOTO_STATE' requires 'QUEX_LABEL_STATE_ROUTER' */
#   define QUEX_LABEL_STATE_ROUTER _289

    /* Lexeme setup: 
     *
     * There is a temporary zero stored at the end of each lexeme, if the action 
     * references to the 'Lexeme'. 'LexemeNull' provides a reference to an empty
     * zero terminated string.                                                    */
#if defined(QUEX_OPTION_ASSERTS)
#   define Lexeme       LineNumberPragma_access_Lexeme((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeBegin  LineNumberPragma_access_LexemeBegin((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeL      LineNumberPragma_access_LexemeL((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeEnd    LineNumberPragma_access_LexemeEnd((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#else
#   define Lexeme       (me->buffer._lexeme_start_p)
#   define LexemeBegin  Lexeme
#   define LexemeL      ((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))
#   define LexemeEnd    me->buffer._read_p
#endif

#define LexemeNull      (&LineNumberPragma_LexemeNull)
#define LineNEnd   me->counter._line_number_at_end
#define LineN      me->counter._line_number_at_begin
#define ColumnNEnd me->counter._column_number_at_end
#define ColumnN    me->counter._column_number_at_begin
    LineNumberPragma_lexatom_t    input                      = (LineNumberPragma_lexatom_t)(0x00);
    int                  pre_context_19_fulfilled_f = 0;
    LineNumberPragma_lexatom_t**  position                   = 0x0;
    const size_t         PositionRegisterN          = (size_t)0;
    LineNumberPragma_goto_label_t target_state_else_index    = (LineNumberPragma_goto_label_t)-1;
    LineNumberPragma_goto_label_t target_state_index         = (LineNumberPragma_goto_label_t)-1;
    E_LoadResult         load_result                = E_LoadResult_VOID;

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
_288:
    me->buffer._lexeme_start_p = me->buffer._read_p;
    QUEX_LineNumberPragma_LEXEME_TERMINATING_ZERO_UNDO(&me->buffer);

    /* (571 from BEFORE_ENTRY)  */
    --(me->buffer._read_p);

_213:
    input = *(me->buffer._read_p);


    __quex_debug_init_state("%s:Pre-Context:%s", 571);
if     ( input == 0x41 )  goto _208;
else if( input == 0x0 )   goto _211;
else                      goto _209;


    __quex_assert_no_passage();
_210:
    /* (571 from RELOAD_BACKWARD)  */
    goto _213;


    __quex_assert_no_passage();
_209:
    /* (DROP_OUT from 570) (DROP_OUT from 571)  */

goto _207;

    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_208:
    /* (570 from 571)  */
    pre_context_19_fulfilled_f = 1;
    __quex_debug("pre_context_19_fulfilled_f = true\n");

    --(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(570);
goto _209;
_207:
if( (me->buffer._backup_lexatom_index_of_lexeme_start_p) != ((QUEX_TYPE_STREAM_POSITION)-1) ) {

if( false == LineNumberPragma_Buffer_seek(&me->buffer, (me->buffer._backup_lexatom_index_of_lexeme_start_p)) ) {

self.error_code_set_if_first(E_Error_File_SeekFailed);

FLUSH;
}
me->buffer._lexeme_start_p = me->buffer._read_p;
(me->buffer._backup_lexatom_index_of_lexeme_start_p) = ((QUEX_TYPE_STREAM_POSITION)-1);
} else {
me->buffer._read_p = me->buffer._lexeme_start_p;
}
_217:
    /* (600 from BEFORE_ENTRY) (600 from RELOAD_FORWARD)  */

    input = *(me->buffer._read_p);


    __quex_debug_init_state("DERIVED:Core", 600);
switch( input ) {
case 0x0: goto _236;
case 0xA: goto _218;
case 0xD: goto _219;
case 0x2F: goto _220;
case 0x3A: goto _224;
case 0x41: goto _222;
case 0x42: goto _225;
case 0x43: goto _222;
default: goto _227;
}


    __quex_assert_no_passage();
_227:
    /* (DROP_OUT from 588) (DROP_OUT from 590) (DROP_OUT from 600)  */

    me->buffer._read_p = me->buffer._lexeme_start_p + 1;
goto _102;
_241:
    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_226:
    /* (DROP_OUT from 587)  */
goto _78;


    __quex_assert_no_passage();
_228:
    /* (DROP_OUT from 591)  */
goto _97;


    __quex_assert_no_passage();
_229:
    /* (DROP_OUT from 593) (DROP_OUT from 601)  */
goto _98;


    __quex_assert_no_passage();
_231:
    /* (DROP_OUT from 598)  */
goto _100;


    __quex_assert_no_passage();
_230:
    /* (DROP_OUT from 595)  */
if( pre_context_19_fulfilled_f ) {
    me->buffer._read_p -= 1;
goto _99;
}

    me->buffer._read_p -= 1;
goto _98;
    goto _241;


    __quex_assert_no_passage();
_218:
    /* (587 from 600) (587 from 588)  */

    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(587);
goto _226;


    __quex_assert_no_passage();
_232:
    /* (588 from RELOAD_FORWARD)  */
_246:
    input = *(me->buffer._read_p);


    __quex_debug_state(588);
if     ( input == 0xA )  goto _218;
else if( input == 0x0 )  goto _233;
else                     goto _227;


    __quex_assert_no_passage();
_219:
    /* (588 from 600)  */
    ++(me->buffer._read_p);

    goto _246;


    __quex_assert_no_passage();
_234:
    /* (590 from RELOAD_FORWARD)  */
_248:
    input = *(me->buffer._read_p);


    __quex_debug_state(590);
if     ( input == 0x2A )  goto _221;
else if( input == 0x0 )   goto _235;
else                      goto _227;


    __quex_assert_no_passage();
_220:
    /* (590 from 600)  */
    ++(me->buffer._read_p);

    goto _248;


    __quex_assert_no_passage();
_221:
    /* (591 from 590)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(591);
goto _228;


    __quex_assert_no_passage();
_222:
    /* (593 from 600)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(593);
goto _229;


    __quex_assert_no_passage();
_223:
    /* (595 from 601)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(595);
goto _230;


    __quex_assert_no_passage();
_224:
    /* (598 from 600)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(598);
goto _231;


    __quex_assert_no_passage();
_237:
    /* (601 from RELOAD_FORWARD)  */
_254:
    input = *(me->buffer._read_p);


    __quex_debug_state(601);
if     ( input == 0x43 )  goto _223;
else if( input == 0x0 )   goto _238;
else                      goto _229;


    __quex_assert_no_passage();
_225:
    /* (601 from 600)  */
    ++(me->buffer._read_p);

    goto _254;
_54:
    /* (345 from BEFORE_ENTRY)  */
    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

_256:
    input = *(me->buffer._read_p);


    __quex_debug_init_state("DERIVED:Extra", 345);
switch( input ) {
case 0x0: goto _65;
case 0x9: goto _57;
case 0x20: goto _58;
default: goto _60;
}


    __quex_assert_no_passage();
_63:
    /* (345 from RELOAD_FORWARD)  */
    goto _256;


    __quex_assert_no_passage();
_60:
    /* (DROP_OUT from 343) (DROP_OUT from 345)  */

goto _75;

    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_59:
    /* (DROP_OUT from 342)  */
goto _74;


    __quex_assert_no_passage();
_57:
    /* (342 from 345)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(342);
goto _59;


    __quex_assert_no_passage();
_58:
    /* (343 from 345) (343 from 343)  */

    ++(me->buffer._read_p);

_262:
    input = *(me->buffer._read_p);


    __quex_debug_state(343);
if     ( input == 0x20 )  goto _58;
else if( input == 0x0 )   goto _62;
else                      goto _60;


    __quex_assert_no_passage();
_61:
    /* (343 from RELOAD_FORWARD)  */
    goto _262;
_55:
    /* (349 from BEFORE_ENTRY) (349 from RELOAD_FORWARD)  */

    input = *(me->buffer._read_p);


    __quex_debug_init_state("DERIVED:Extra", 349);
switch( input ) {
case 0x0: goto _71;
case 0xA: goto _66;
case 0xD: goto _67;
default: goto _68;
}


    __quex_assert_no_passage();
_70:
    /* (DROP_OUT from 351)  */
    me->buffer._read_p -= 1;
goto _76;

    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_68:
    /* (DROP_OUT from 349)  */
goto _76;


    __quex_assert_no_passage();
_69:
    /* (DROP_OUT from 350)  */
goto _77;


    __quex_assert_no_passage();
_66:
    /* (350 from 349) (350 from 351)  */

    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(350);
goto _69;


    __quex_assert_no_passage();
_72:
    /* (351 from RELOAD_FORWARD)  */
_269:
    input = *(me->buffer._read_p);


    __quex_debug_state(351);
if     ( input == 0xA )  goto _66;
else if( input == 0x0 )  goto _73;
else                     goto _70;


    __quex_assert_no_passage();
_67:
    /* (351 from 349)  */
    ++(me->buffer._read_p);

    goto _269;
_79:
    /* (443 from BEFORE_ENTRY)  */
    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

_271:
    input = *(me->buffer._read_p);


    __quex_debug_init_state("DERIVED:Extra", 443);
if     ( input == 0x2A )  goto _83;
else if( input == 0x0 )   goto _85;
else                      goto _82;


    __quex_assert_no_passage();
_84:
    /* (443 from RELOAD_FORWARD)  */
    goto _271;


    __quex_assert_no_passage();
_82:
    /* (443 from 443)  */
    ++(me->buffer._read_p);

    goto _271;


    __quex_assert_no_passage();
_83:
    /* (DROP_OUT from 443)  */
goto _94;

    __quex_debug(" Drop-Out Catcher\n");
_80:
    /* (457 from BEFORE_ENTRY)  */
    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

_274:
    input = *(me->buffer._read_p);


    __quex_debug_init_state("DERIVED:Extra", 457);
if     ( input == 0x2A )  goto _87;
else if( input == 0x0 )   goto _91;
else                      goto _89;


    __quex_assert_no_passage();
_90:
    /* (457 from RELOAD_FORWARD)  */
    goto _274;


    __quex_assert_no_passage();
_89:
    /* (DROP_OUT from 457) (DROP_OUT from 458)  */

goto _96;

    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_88:
    /* (DROP_OUT from 453)  */
goto _95;


    __quex_assert_no_passage();
_92:
    /* (458 from RELOAD_FORWARD)  */
_278:
    input = *(me->buffer._read_p);


    __quex_debug_state(458);
if     ( input == 0x2F )  goto _86;
else if( input == 0x0 )   goto _93;
else                      goto _89;


    __quex_assert_no_passage();
_87:
    /* (458 from 457)  */
    ++(me->buffer._read_p);

    goto _278;


    __quex_assert_no_passage();
_86:
    /* (453 from 458)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(453);
goto _88;

    /* (*) Terminal states _______________________________________________________
     *
     * States that implement actions of the 'winner patterns.                     */
_74:
    __quex_debug("* TERMINAL <bad indentation_character>\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;

self.counter._column_number_at_end -= 1;
self.counter._column_number_at_end &= ~ ((size_t)0x3);
self.counter._column_number_at_end += 4 * ((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p)) + 1;


    LineNumberPragma_DERIVED_on_indentation_bad(me);

    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

return;

_75:
    __quex_debug("* TERMINAL <whitespace>\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))); __quex_debug_counter();

    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _55;

_76:
    __quex_debug("* TERMINAL <accept_on_nothing>\n");
    LineNumberPragma_DERIVED_on_indentation(me, (LineNumberPragma_indentation_t)me->counter._column_number_at_end, LexemeNull);

    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _56;

_77:
    __quex_debug("* TERMINAL <newline>\n");
LineNumberPragma_DERIVED_counter_on_arbitrary_lexeme((LineNumberPragma*)me, LexemeBegin, (me->buffer._read_p));

goto _54;

_97:
    __quex_debug("* TERMINAL <skip range>\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)2); __quex_debug_counter();

goto _79;

_95:
    __quex_debug("* TERMINAL <closer>\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))); __quex_debug_counter();

goto _56;

_94:
    __quex_debug("* TERMINAL <not first repeated>\n");
LineNumberPragma_DERIVED_counter_on_arbitrary_lexeme((LineNumberPragma*)me, LexemeBegin, (me->buffer._read_p));

    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _80;

_96:
    __quex_debug("* TERMINAL <no delimiter match>\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))); __quex_debug_counter();

goto _79;

_98:
    __quex_debug("* TERMINAL [ABC]\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();


#   line 56 "line-number-pragma.qx"
 printf("((A)) 52"); 
#   line 2588 "LineNumberPragma/LineNumberPragma.cpp"
{

#   line 62 "line-number-pragma.qx"

        /**/
        printf("((A)) 59");
    
#   line 2596 "LineNumberPragma/LineNumberPragma.cpp"

}
FLUSH;
_99:
    __quex_debug("* TERMINAL A/B/C\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();


#   line 56 "line-number-pragma.qx"
 printf("((A)) 52"); 
#   line 2609 "LineNumberPragma/LineNumberPragma.cpp"
{

#   line 66 "line-number-pragma.qx"

        printf("((A)) 62");
    
#   line 2616 "LineNumberPragma/LineNumberPragma.cpp"

}
FLUSH;
_100:
    __quex_debug("* TERMINAL \":\"\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();


#   line 56 "line-number-pragma.qx"
 printf("((A)) 52"); 
#   line 2629 "LineNumberPragma/LineNumberPragma.cpp"
{

#   line 98 "line-number-pragma.qx"

        self.send(TKN_ABC);
        printf("((A)) 95");
        self_goto(BASE);
    
#   line 2638 "LineNumberPragma/LineNumberPragma.cpp"

}
FLUSH;
_101:
    __quex_debug("* TERMINAL BAD_LEXATOM\n");
LineNumberPragma_DERIVED_counter_on_arbitrary_lexeme((LineNumberPragma*)me, LexemeBegin, (me->buffer._read_p));

    LineNumberPragma_DERIVED_on_indentation(me, (LineNumberPragma_indentation_t)me->counter._column_number_at_end, LexemeNull);

#   line 56 "line-number-pragma.qx"
 printf("((A)) 52"); 
#   line 2650 "LineNumberPragma/LineNumberPragma.cpp"
{
#define BadLexatom ((me->buffer._read_p > me->buffer._memory._front && me->buffer._read_p <= me->buffer.input.end_p) ? (me->buffer._read_p[-1]) : (LineNumberPragma_lexatom_t)-1)
self.error_code_set_if_first(E_Error_OnBadLexatom);
self.send(QUEX_TKN_TERMINATION);
return;
#undef BadLexatom

}
    /* Bad lexatom detection FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_64:
    __quex_debug("* TERMINAL END_OF_STREAM\n");
LineNumberPragma_DERIVED_counter_on_arbitrary_lexeme((LineNumberPragma*)me, LexemeBegin, (me->buffer._read_p));

    LineNumberPragma_DERIVED_on_indentation(me, (LineNumberPragma_indentation_t)me->counter._column_number_at_end, LexemeNull);

#   line 56 "line-number-pragma.qx"
 printf("((A)) 52"); 
#   line 2671 "LineNumberPragma/LineNumberPragma.cpp"
{

#   line 60 "line-number-pragma.qx"
 printf("((A)) 56"); 
#   line 2676 "LineNumberPragma/LineNumberPragma.cpp"

}
    /* End of Stream FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_78:
    __quex_debug("* TERMINAL <indentation handler>\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._line_number_at_end += ((size_t)1); __quex_debug_counter();

    me->counter._column_number_at_end = (1); __quex_debug_counter();
goto _54;

_103:
    __quex_debug("* TERMINAL LOAD_FAILURE\n");
LineNumberPragma_DERIVED_counter_on_arbitrary_lexeme((LineNumberPragma*)me, LexemeBegin, (me->buffer._read_p));

    LineNumberPragma_DERIVED_on_indentation(me, (LineNumberPragma_indentation_t)me->counter._column_number_at_end, LexemeNull);

#   line 56 "line-number-pragma.qx"
 printf("((A)) 52"); 
#   line 2700 "LineNumberPragma/LineNumberPragma.cpp"
{
self.error_code_set_if_first(E_Error_OnLoadFailure);
self.send(QUEX_TKN_TERMINATION);
return;

}
    /* Load failure FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_102:
    __quex_debug("* TERMINAL FAILURE\n");
LineNumberPragma_DERIVED_counter_on_arbitrary_lexeme((LineNumberPragma*)me, LexemeBegin, (me->buffer._read_p));

{

#   line 58 "line-number-pragma.qx"
self.error_code_set_if_first(E_Error_OnFailure);
 printf("((A)) 54"); 
#   line 2720 "LineNumberPragma/LineNumberPragma.cpp"

}
return;
_81:
    __quex_debug("* TERMINAL SKIP_RANGE_OPEN\n");
LineNumberPragma_DERIVED_counter_on_arbitrary_lexeme((LineNumberPragma*)me, LexemeBegin, (me->buffer._read_p));

    LineNumberPragma_DERIVED_on_indentation(me, (LineNumberPragma_indentation_t)me->counter._column_number_at_end, LexemeNull);

#   line 56 "line-number-pragma.qx"
 printf("((A)) 52"); 
#   line 2732 "LineNumberPragma/LineNumberPragma.cpp"
{
#define Counter counter

#   line 59 "line-number-pragma.qx"
self.error_code_set_if_first(E_Error_OnSkipRangeOpen);
 printf("((A)) 55"); 
#   line 2739 "LineNumberPragma/LineNumberPragma.cpp"

}
    /* End of Stream appeared, while scanning for end of skip-range.
     */
return;
if(0) {
    /* Avoid unreferenced labels. */
    goto _74;
    goto _75;
    goto _76;
    goto _77;
    goto _97;
    goto _95;
    goto _94;
    goto _96;
    goto _98;
    goto _99;
    goto _100;
    goto _101;
    goto _64;
    goto _78;
    goto _103;
    goto _102;
    goto _81;
}
    __quex_assert_no_passage();
    goto _289; /* prevent unused label */
_289:
switch( target_state_index ) {
case 55: {
goto _55;}
case 60: {
goto _60;}
case 61: {
goto _61;}
case 63: {
goto _63;}
case 64: {
goto _64;}
case 70: {
goto _70;}
case 72: {
goto _72;}
case 81: {
goto _81;}
case 84: {
goto _84;}
case 90: {
goto _90;}
case 92: {
goto _92;}
case 209: {
goto _209;}
case 210: {
goto _210;}
case 217: {
goto _217;}
case 227: {
goto _227;}
case 229: {
goto _229;}
case 232: {
goto _232;}
case 234: {
goto _234;}
case 237: {
goto _237;}
default: {
goto _237;}
}


    __quex_assert_no_passage();
_65:
    /* (RELOAD_FORWARD from 345)  */
    target_state_index = 63; target_state_else_index = 64;

_281:
if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _60;

_282:
LineNumberPragma_DERIVED_counter_on_arbitrary_lexeme((LineNumberPragma*)me, LexemeBegin, (me->buffer._read_p));

    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

_280:

    __quex_debug3("RELOAD_FORWARD: success->%i; failure->%i", 
                  (int)target_state_index, (int)target_state_else_index);
    __quex_assert(*(me->buffer._read_p) == QUEX_LineNumberPragma_SETTING_BUFFER_LEXATOM_BUFFER_BORDER);
    
    __quex_debug_reload_before();                 
    /* Callbacks: 'on_buffer_before_change()' and 'on_buffer_overflow()'
     * are called during load process upon occurrence.                        */
    load_result = LineNumberPragma_Buffer_load_forward(&me->buffer, (LineNumberPragma_lexatom_t**)position, PositionRegisterN);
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
    case E_LoadResult_ENCODING_ERROR: goto _101;
    case E_LoadResult_OVERFLOW:       LineNumberPragma_MF_error_code_set_if_first(me, E_Error_Buffer_Overflow_LexemeTooLong); FLUSH;
    default:                          __quex_assert(false);
    }


    __quex_assert_no_passage();
_62:
    /* (RELOAD_FORWARD from 343)  */
    target_state_index = 61; target_state_else_index = 60;

    goto _281;


    __quex_assert_no_passage();
_93:
    /* (RELOAD_FORWARD from 458)  */
    target_state_index = 92; target_state_else_index = 81;

    goto _283;


    __quex_assert_no_passage();
_235:
    /* (RELOAD_FORWARD from 590)  */
    target_state_index = 234; target_state_else_index = 227;

    goto _284;


    __quex_assert_no_passage();
_236:
    /* (RELOAD_FORWARD from 600)  */
    target_state_index = 217; target_state_else_index = 64;

    goto _284;


    __quex_assert_no_passage();
_71:
    /* (RELOAD_FORWARD from 349)  */
    target_state_index = 55; target_state_else_index = 64;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _68;

    goto _280;


    __quex_assert_no_passage();
_73:
    /* (RELOAD_FORWARD from 351)  */
    target_state_index = 72; target_state_else_index = 70;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _70;

    goto _280;


    __quex_assert_no_passage();
_85:
    /* (RELOAD_FORWARD from 443)  */
    target_state_index = 84; target_state_else_index = 81;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _82;

    goto _282;


    __quex_assert_no_passage();
_238:
    /* (RELOAD_FORWARD from 601)  */
    target_state_index = 237; target_state_else_index = 229;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _229;

    goto _280;


    __quex_assert_no_passage();
_91:
    /* (RELOAD_FORWARD from 457)  */
    target_state_index = 90; target_state_else_index = 81;

_283:
if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _89;

    goto _280;


    __quex_assert_no_passage();
_233:
    /* (RELOAD_FORWARD from 588)  */
    target_state_index = 232; target_state_else_index = 227;

_284:
if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _227;

    goto _280;


    __quex_assert_no_passage();
_211:
    /* (RELOAD_BACKWARD from 571)  */
    target_state_index = 210; target_state_else_index = 209;

if( me->buffer._read_p != (me->buffer._memory._front) ) goto _209;



    __quex_debug3("RELOAD_BACKWARD: success->%i; failure->%i", 
                  (int)target_state_index, (int)target_state_else_index);
    __quex_assert(input == QUEX_LineNumberPragma_SETTING_BUFFER_LEXATOM_BUFFER_BORDER);

    __quex_debug_reload_before();                 
    /* Callbacks: 'on_buffer_before_change()' and 'on_buffer_overflow()'
     * are called during load process upon occurrence.                        */
    load_result = LineNumberPragma_Buffer_load_backward(&me->buffer);
    __quex_debug_reload_after(load_result);

    switch( load_result ) {
    case E_LoadResult_DONE:           { target_state_index = target_state_index; goto QUEX_LABEL_STATE_ROUTER; }      
    case E_LoadResult_NO_MORE_DATA:   { target_state_index = target_state_else_index; goto QUEX_LABEL_STATE_ROUTER; } 
    case E_LoadResult_ENCODING_ERROR: goto _101;
    case E_LoadResult_FAILURE:        LineNumberPragma_MF_error_code_set_if_first(me, E_Error_OnLoadFailure); FLUSH; 
    default:                          __quex_assert(false);
    }

_286:
/* FLUSH: return after executing 'on_after_match' code. */

#   line 57 "line-number-pragma.qx"
 printf("((A)) 53"); 
#   line 2981 "LineNumberPragma/LineNumberPragma.cpp"
    return;


_287:
/* CONTINUE -- after executing 'on_after_match' code. */

#   line 57 "line-number-pragma.qx"
 printf("((A)) 53"); 
#   line 2990 "LineNumberPragma/LineNumberPragma.cpp"

_56:
/* CONTINUE -- without executing 'on_after_match' (e.g. on FAILURE). */


    /* Mode change = another function takes over the analysis.
     * => After mode change the analyzer function needs to be quit!
     * ASSERT: 'CONTINUE' after mode change is not allowed.                   */
    __quex_assert(   me->DEBUG_analyzer_function_at_entry 
                  == me->current_analyzer_function);


    if( LineNumberPragma_TokenQueue_is_full(&self._token_queue) ) {
        return;
    }

    pre_context_19_fulfilled_f = 0;

goto _288;

    __quex_assert_no_passage();

    /* Following labels are referenced in macros. It cannot be detected
     * whether the macros are applied in user code or not. To avoid compiler.
     * warnings of unused labels, they are referenced in unreachable code.   */
    goto _286; /* in FLUSH                 */
    goto _287; /* in CONTINUE              */
    goto _56; /* in CONTINUE and skippers */

    goto _289; /* in QUEX_GOTO_STATE       */


    /* Prevent compiler warning 'unused variable'.                           */
    (void)LineNumberPragma_LexemeNull;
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
#   undef BASE
#   undef DERIVED
#   undef self
#   undef QUEX_LABEL_STATE_ROUTER
}


#include "LineNumberPragma/LineNumberPragma-token_ids"





bool
LineNumberPragma_user_constructor(LineNumberPragma* me)
{
    (void)me;

#define self  (*(LineNumberPragma*)me)
/* START: User's constructor extensions _______________________________________*/

#   line 15 "line-number-pragma.qx"
 printf("((A)) 3"); 
#   line 3062 "LineNumberPragma/LineNumberPragma.cpp"

/* END: _______________________________________________________________________*/
#undef self
    return true;
}

void
LineNumberPragma_user_destructor(LineNumberPragma* me)
{
    (void)me;

#define self  (*(LineNumberPragma*)me)
/* START: User's constructor extensions _______________________________________*/

/* END: _______________________________________________________________________*/
#undef self
}

bool
LineNumberPragma_user_reset(LineNumberPragma* me)
{
    (void)me;

#define self  (*(LineNumberPragma*)me)
/* START: User's 'reset' ______________________________________________________*/

#   line 16 "line-number-pragma.qx"
 printf("((A)) 4"); 
#   line 3091 "LineNumberPragma/LineNumberPragma.cpp"

/* END: _______________________________________________________________________*/
#undef self
    return true;
}

void
LineNumberPragma_user_print(LineNumberPragma* me)
{
    (void)me;

#define self  (*(LineNumberPragma*)me)
/* START: User's constructor extensions _______________________________________*/

/* END: _______________________________________________________________________*/
#undef self
}

bool
LineNumberPragma_user_memento_pack(LineNumberPragma* me, 
                             const char*         InputName, 
                             LineNumberPragma_Memento* memento) 
{
    (void)me; (void)memento; (void)InputName;

#define self  (*(LineNumberPragma*)me)
/* START: User's memento 'pack' _______________________________________________*/

#   line 18 "line-number-pragma.qx"
 printf("((A)) 6"); 
#   line 3122 "LineNumberPragma/LineNumberPragma.cpp"

/* END: _______________________________________________________________________*/
#undef self
    return true;
}

void
LineNumberPragma_user_memento_unpack(LineNumberPragma*  me, 
                               LineNumberPragma_Memento*  memento)
{
    (void)me; (void)memento;

#define self  (*(LineNumberPragma*)me)
/* START: User's memento 'unpack' _____________________________________________*/

#   line 19 "line-number-pragma.qx"
 printf("((A)) 7"); 
#   line 3140 "LineNumberPragma/LineNumberPragma.cpp"

/* END: _______________________________________________________________________*/
#undef self
}

const char*
LineNumberPragma_map_token_id_to_name(const LineNumberPragma_token_id_t TokenID)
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

   case QUEX_TKN_INDENT:         return "<INDENT>";
   case QUEX_TKN_DEDENT:         return "<DEDENT>";
   case QUEX_TKN_NODENT:         return "<NODENT>";

   case QUEX_TKN_ABC:           return "ABC";
   case QUEX_TKN_B:             return "B";


   }
}





