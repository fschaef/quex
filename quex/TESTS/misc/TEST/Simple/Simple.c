
#include "Simple/Simple.h"
#include "Simple/lib/implementations.i"



Simple_Mode Simple_PRE_X = {
    /* name               */ "PRE_X",

    /* on_entry           */ Simple_PRE_X_on_entry,
    /* on_exit            */ Simple_PRE_X_on_exit,
#   if      defined(QUEX_OPTION_ASSERTS)
    /* has_base           */ Simple_PRE_X_has_base,
    /* has_entry_from     */ Simple_PRE_X_has_entry_from,
    /* has_exit_to        */ Simple_PRE_X_has_exit_to,
#   endif
    {
    /* on_buffer_before_change */ Simple_PRE_X_on_buffer_before_change,
    /* on_buffer_overflow      */ Simple_PRE_X_on_buffer_overflow,
    /* aux                     */ (void*)0,
    },

    /* analyzer_function */ Simple_PRE_X_analyzer_function
};
Simple_Mode Simple_PRE_X_PC = {
    /* name               */ "PRE_X_PC",

    /* on_entry           */ Simple_PRE_X_PC_on_entry,
    /* on_exit            */ Simple_PRE_X_PC_on_exit,
#   if      defined(QUEX_OPTION_ASSERTS)
    /* has_base           */ Simple_PRE_X_PC_has_base,
    /* has_entry_from     */ Simple_PRE_X_PC_has_entry_from,
    /* has_exit_to        */ Simple_PRE_X_PC_has_exit_to,
#   endif
    {
    /* on_buffer_before_change */ Simple_PRE_X_PC_on_buffer_before_change,
    /* on_buffer_overflow      */ Simple_PRE_X_PC_on_buffer_overflow,
    /* aux                     */ (void*)0,
    },

    /* analyzer_function */ Simple_PRE_X_PC_analyzer_function
};
Simple_Mode Simple_PRE_X_DTC = {
    /* name               */ "PRE_X_DTC",

    /* on_entry           */ Simple_PRE_X_DTC_on_entry,
    /* on_exit            */ Simple_PRE_X_DTC_on_exit,
#   if      defined(QUEX_OPTION_ASSERTS)
    /* has_base           */ Simple_PRE_X_DTC_has_base,
    /* has_entry_from     */ Simple_PRE_X_DTC_has_entry_from,
    /* has_exit_to        */ Simple_PRE_X_DTC_has_exit_to,
#   endif
    {
    /* on_buffer_before_change */ Simple_PRE_X_DTC_on_buffer_before_change,
    /* on_buffer_overflow      */ Simple_PRE_X_DTC_on_buffer_overflow,
    /* aux                     */ (void*)0,
    },

    /* analyzer_function */ Simple_PRE_X_DTC_analyzer_function
};
Simple_Mode Simple_PRE_LONG_X = {
    /* name               */ "PRE_LONG_X",

    /* on_entry           */ Simple_PRE_LONG_X_on_entry,
    /* on_exit            */ Simple_PRE_LONG_X_on_exit,
#   if      defined(QUEX_OPTION_ASSERTS)
    /* has_base           */ Simple_PRE_LONG_X_has_base,
    /* has_entry_from     */ Simple_PRE_LONG_X_has_entry_from,
    /* has_exit_to        */ Simple_PRE_LONG_X_has_exit_to,
#   endif
    {
    /* on_buffer_before_change */ Simple_PRE_LONG_X_on_buffer_before_change,
    /* on_buffer_overflow      */ Simple_PRE_LONG_X_on_buffer_overflow,
    /* aux                     */ (void*)0,
    },

    /* analyzer_function */ Simple_PRE_LONG_X_analyzer_function
};
Simple_Mode Simple_PRE_LONG_X_PC = {
    /* name               */ "PRE_LONG_X_PC",

    /* on_entry           */ Simple_PRE_LONG_X_PC_on_entry,
    /* on_exit            */ Simple_PRE_LONG_X_PC_on_exit,
#   if      defined(QUEX_OPTION_ASSERTS)
    /* has_base           */ Simple_PRE_LONG_X_PC_has_base,
    /* has_entry_from     */ Simple_PRE_LONG_X_PC_has_entry_from,
    /* has_exit_to        */ Simple_PRE_LONG_X_PC_has_exit_to,
#   endif
    {
    /* on_buffer_before_change */ Simple_PRE_LONG_X_PC_on_buffer_before_change,
    /* on_buffer_overflow      */ Simple_PRE_LONG_X_PC_on_buffer_overflow,
    /* aux                     */ (void*)0,
    },

    /* analyzer_function */ Simple_PRE_LONG_X_PC_analyzer_function
};
Simple_Mode Simple_PRE_LONG_X_DTC = {
    /* name               */ "PRE_LONG_X_DTC",

    /* on_entry           */ Simple_PRE_LONG_X_DTC_on_entry,
    /* on_exit            */ Simple_PRE_LONG_X_DTC_on_exit,
#   if      defined(QUEX_OPTION_ASSERTS)
    /* has_base           */ Simple_PRE_LONG_X_DTC_has_base,
    /* has_entry_from     */ Simple_PRE_LONG_X_DTC_has_entry_from,
    /* has_exit_to        */ Simple_PRE_LONG_X_DTC_has_exit_to,
#   endif
    {
    /* on_buffer_before_change */ Simple_PRE_LONG_X_DTC_on_buffer_before_change,
    /* on_buffer_overflow      */ Simple_PRE_LONG_X_DTC_on_buffer_overflow,
    /* aux                     */ (void*)0,
    },

    /* analyzer_function */ Simple_PRE_LONG_X_DTC_analyzer_function
};

#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Simple_tag*)me))
#define LexemeNull  (&Simple_LexemeNull)
#define FLUSH       return

void
Simple_PRE_X_on_entry(struct Simple_tag* me, const Simple_Mode* FromMode) {
    (void)me;
    (void)FromMode;
#   ifdef QUEX_OPTION_ASSERTS
    Simple_PRE_X.has_entry_from(FromMode);
#   endif

}

void
Simple_PRE_X_on_exit(struct Simple_tag* me, const Simple_Mode* ToMode)  {
    (void)me;
    (void)ToMode;
#   ifdef QUEX_OPTION_ASSERTS
    Simple_PRE_X.has_exit_to(ToMode);
#   endif

}



#ifdef QUEX_OPTION_ASSERTS
bool
Simple_PRE_X_has_base(const Simple_Mode* Mode) {
    (void)Mode;
return false;
}

bool
Simple_PRE_X_has_entry_from(const Simple_Mode* Mode) {
    (void)Mode;
if( Mode == &Simple_PRE_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X ) {

    return true;

    }

    else {
    return false;
    }
}

bool
Simple_PRE_X_has_exit_to(const Simple_Mode* Mode) {
    (void)Mode;
if( Mode == &Simple_PRE_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_DTC ) {

    return true;

    }

    else {
    return false;
    }
}
#endif    

void
Simple_PRE_X_on_buffer_before_change(void* me /* 'aux' -> 'self' via 'me' */)
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Simple_tag*)me))


    const Simple_lexatom_t* BufferBegin = self.buffer.begin(&self.buffer);
    const Simple_lexatom_t* BufferEnd   = self.buffer.end(&self.buffer);
    (void)me; (void)BufferBegin; (void)BufferEnd;

}

 void
Simple_Buffer_print_overflow_message(Simple_Buffer* buffer); 

void
Simple_PRE_X_on_buffer_overflow(void*  me /* 'aux' -> 'self' via 'me' */)
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Simple_tag*)me))

    const Simple_lexatom_t* LexemeBegin = self.buffer._lexeme_start_p;
    const Simple_lexatom_t* LexemeEnd   = self.buffer._read_p;
    const size_t             BufferSize  = (size_t)(self.buffer.size(&self.buffer)); 


#   line 22 "challenge-with-tiny-buffer-sizes.qx"

#   line 304 "Simple/Simple.c"

    (void)me; (void)LexemeBegin; (void)LexemeEnd; (void)BufferSize;
}

void
Simple_PRE_X_PC_on_entry(struct Simple_tag* me, const Simple_Mode* FromMode) {
    (void)me;
    (void)FromMode;
#   ifdef QUEX_OPTION_ASSERTS
    Simple_PRE_X_PC.has_entry_from(FromMode);
#   endif

}

void
Simple_PRE_X_PC_on_exit(struct Simple_tag* me, const Simple_Mode* ToMode)  {
    (void)me;
    (void)ToMode;
#   ifdef QUEX_OPTION_ASSERTS
    Simple_PRE_X_PC.has_exit_to(ToMode);
#   endif

}



#ifdef QUEX_OPTION_ASSERTS
bool
Simple_PRE_X_PC_has_base(const Simple_Mode* Mode) {
    (void)Mode;
return false;
}

bool
Simple_PRE_X_PC_has_entry_from(const Simple_Mode* Mode) {
    (void)Mode;
if( Mode == &Simple_PRE_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X ) {

    return true;

    }

    else {
    return false;
    }
}

bool
Simple_PRE_X_PC_has_exit_to(const Simple_Mode* Mode) {
    (void)Mode;
if( Mode == &Simple_PRE_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_DTC ) {

    return true;

    }

    else {
    return false;
    }
}
#endif    

void
Simple_PRE_X_PC_on_buffer_before_change(void* me /* 'aux' -> 'self' via 'me' */)
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Simple_tag*)me))


    const Simple_lexatom_t* BufferBegin = self.buffer.begin(&self.buffer);
    const Simple_lexatom_t* BufferEnd   = self.buffer.end(&self.buffer);
    (void)me; (void)BufferBegin; (void)BufferEnd;

}

 void
Simple_Buffer_print_overflow_message(Simple_Buffer* buffer); 

void
Simple_PRE_X_PC_on_buffer_overflow(void*  me /* 'aux' -> 'self' via 'me' */)
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Simple_tag*)me))

    const Simple_lexatom_t* LexemeBegin = self.buffer._lexeme_start_p;
    const Simple_lexatom_t* LexemeEnd   = self.buffer._read_p;
    const size_t             BufferSize  = (size_t)(self.buffer.size(&self.buffer)); 


#   line 22 "challenge-with-tiny-buffer-sizes.qx"

#   line 490 "Simple/Simple.c"

    (void)me; (void)LexemeBegin; (void)LexemeEnd; (void)BufferSize;
}

void
Simple_PRE_X_DTC_on_entry(struct Simple_tag* me, const Simple_Mode* FromMode) {
    (void)me;
    (void)FromMode;
#   ifdef QUEX_OPTION_ASSERTS
    Simple_PRE_X_DTC.has_entry_from(FromMode);
#   endif

}

void
Simple_PRE_X_DTC_on_exit(struct Simple_tag* me, const Simple_Mode* ToMode)  {
    (void)me;
    (void)ToMode;
#   ifdef QUEX_OPTION_ASSERTS
    Simple_PRE_X_DTC.has_exit_to(ToMode);
#   endif

}



#ifdef QUEX_OPTION_ASSERTS
bool
Simple_PRE_X_DTC_has_base(const Simple_Mode* Mode) {
    (void)Mode;
return false;
}

bool
Simple_PRE_X_DTC_has_entry_from(const Simple_Mode* Mode) {
    (void)Mode;
if( Mode == &Simple_PRE_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X ) {

    return true;

    }

    else {
    return false;
    }
}

bool
Simple_PRE_X_DTC_has_exit_to(const Simple_Mode* Mode) {
    (void)Mode;
if( Mode == &Simple_PRE_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_DTC ) {

    return true;

    }

    else {
    return false;
    }
}
#endif    

void
Simple_PRE_X_DTC_on_buffer_before_change(void* me /* 'aux' -> 'self' via 'me' */)
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Simple_tag*)me))


    const Simple_lexatom_t* BufferBegin = self.buffer.begin(&self.buffer);
    const Simple_lexatom_t* BufferEnd   = self.buffer.end(&self.buffer);
    (void)me; (void)BufferBegin; (void)BufferEnd;

}

 void
Simple_Buffer_print_overflow_message(Simple_Buffer* buffer); 

void
Simple_PRE_X_DTC_on_buffer_overflow(void*  me /* 'aux' -> 'self' via 'me' */)
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Simple_tag*)me))

    const Simple_lexatom_t* LexemeBegin = self.buffer._lexeme_start_p;
    const Simple_lexatom_t* LexemeEnd   = self.buffer._read_p;
    const size_t             BufferSize  = (size_t)(self.buffer.size(&self.buffer)); 


#   line 22 "challenge-with-tiny-buffer-sizes.qx"

#   line 676 "Simple/Simple.c"

    (void)me; (void)LexemeBegin; (void)LexemeEnd; (void)BufferSize;
}

void
Simple_PRE_LONG_X_on_entry(struct Simple_tag* me, const Simple_Mode* FromMode) {
    (void)me;
    (void)FromMode;
#   ifdef QUEX_OPTION_ASSERTS
    Simple_PRE_LONG_X.has_entry_from(FromMode);
#   endif

}

void
Simple_PRE_LONG_X_on_exit(struct Simple_tag* me, const Simple_Mode* ToMode)  {
    (void)me;
    (void)ToMode;
#   ifdef QUEX_OPTION_ASSERTS
    Simple_PRE_LONG_X.has_exit_to(ToMode);
#   endif

}



#ifdef QUEX_OPTION_ASSERTS
bool
Simple_PRE_LONG_X_has_base(const Simple_Mode* Mode) {
    (void)Mode;
return false;
}

bool
Simple_PRE_LONG_X_has_entry_from(const Simple_Mode* Mode) {
    (void)Mode;
if( Mode == &Simple_PRE_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X ) {

    return true;

    }

    else {
    return false;
    }
}

bool
Simple_PRE_LONG_X_has_exit_to(const Simple_Mode* Mode) {
    (void)Mode;
if( Mode == &Simple_PRE_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_DTC ) {

    return true;

    }

    else {
    return false;
    }
}
#endif    

void
Simple_PRE_LONG_X_on_buffer_before_change(void* me /* 'aux' -> 'self' via 'me' */)
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Simple_tag*)me))


    const Simple_lexatom_t* BufferBegin = self.buffer.begin(&self.buffer);
    const Simple_lexatom_t* BufferEnd   = self.buffer.end(&self.buffer);
    (void)me; (void)BufferBegin; (void)BufferEnd;

}

 void
Simple_Buffer_print_overflow_message(Simple_Buffer* buffer); 

void
Simple_PRE_LONG_X_on_buffer_overflow(void*  me /* 'aux' -> 'self' via 'me' */)
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Simple_tag*)me))

    const Simple_lexatom_t* LexemeBegin = self.buffer._lexeme_start_p;
    const Simple_lexatom_t* LexemeEnd   = self.buffer._read_p;
    const size_t             BufferSize  = (size_t)(self.buffer.size(&self.buffer)); 


#   line 22 "challenge-with-tiny-buffer-sizes.qx"

#   line 862 "Simple/Simple.c"

    (void)me; (void)LexemeBegin; (void)LexemeEnd; (void)BufferSize;
}

void
Simple_PRE_LONG_X_PC_on_entry(struct Simple_tag* me, const Simple_Mode* FromMode) {
    (void)me;
    (void)FromMode;
#   ifdef QUEX_OPTION_ASSERTS
    Simple_PRE_LONG_X_PC.has_entry_from(FromMode);
#   endif

}

void
Simple_PRE_LONG_X_PC_on_exit(struct Simple_tag* me, const Simple_Mode* ToMode)  {
    (void)me;
    (void)ToMode;
#   ifdef QUEX_OPTION_ASSERTS
    Simple_PRE_LONG_X_PC.has_exit_to(ToMode);
#   endif

}



#ifdef QUEX_OPTION_ASSERTS
bool
Simple_PRE_LONG_X_PC_has_base(const Simple_Mode* Mode) {
    (void)Mode;
return false;
}

bool
Simple_PRE_LONG_X_PC_has_entry_from(const Simple_Mode* Mode) {
    (void)Mode;
if( Mode == &Simple_PRE_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X ) {

    return true;

    }

    else {
    return false;
    }
}

bool
Simple_PRE_LONG_X_PC_has_exit_to(const Simple_Mode* Mode) {
    (void)Mode;
if( Mode == &Simple_PRE_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_DTC ) {

    return true;

    }

    else {
    return false;
    }
}
#endif    

void
Simple_PRE_LONG_X_PC_on_buffer_before_change(void* me /* 'aux' -> 'self' via 'me' */)
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Simple_tag*)me))


    const Simple_lexatom_t* BufferBegin = self.buffer.begin(&self.buffer);
    const Simple_lexatom_t* BufferEnd   = self.buffer.end(&self.buffer);
    (void)me; (void)BufferBegin; (void)BufferEnd;

}

 void
Simple_Buffer_print_overflow_message(Simple_Buffer* buffer); 

void
Simple_PRE_LONG_X_PC_on_buffer_overflow(void*  me /* 'aux' -> 'self' via 'me' */)
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Simple_tag*)me))

    const Simple_lexatom_t* LexemeBegin = self.buffer._lexeme_start_p;
    const Simple_lexatom_t* LexemeEnd   = self.buffer._read_p;
    const size_t             BufferSize  = (size_t)(self.buffer.size(&self.buffer)); 


#   line 22 "challenge-with-tiny-buffer-sizes.qx"

#   line 1048 "Simple/Simple.c"

    (void)me; (void)LexemeBegin; (void)LexemeEnd; (void)BufferSize;
}

void
Simple_PRE_LONG_X_DTC_on_entry(struct Simple_tag* me, const Simple_Mode* FromMode) {
    (void)me;
    (void)FromMode;
#   ifdef QUEX_OPTION_ASSERTS
    Simple_PRE_LONG_X_DTC.has_entry_from(FromMode);
#   endif

}

void
Simple_PRE_LONG_X_DTC_on_exit(struct Simple_tag* me, const Simple_Mode* ToMode)  {
    (void)me;
    (void)ToMode;
#   ifdef QUEX_OPTION_ASSERTS
    Simple_PRE_LONG_X_DTC.has_exit_to(ToMode);
#   endif

}



#ifdef QUEX_OPTION_ASSERTS
bool
Simple_PRE_LONG_X_DTC_has_base(const Simple_Mode* Mode) {
    (void)Mode;
return false;
}

bool
Simple_PRE_LONG_X_DTC_has_entry_from(const Simple_Mode* Mode) {
    (void)Mode;
if( Mode == &Simple_PRE_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X ) {

    return true;

    }

    else {
    return false;
    }
}

bool
Simple_PRE_LONG_X_DTC_has_exit_to(const Simple_Mode* Mode) {
    (void)Mode;
if( Mode == &Simple_PRE_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_PC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_X_DTC ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X ) {

    return true;

    }

    else if( Mode == &Simple_PRE_LONG_X_PC ) {

    return true;

    }

    else {
    return false;
    }
}
#endif    

void
Simple_PRE_LONG_X_DTC_on_buffer_before_change(void* me /* 'aux' -> 'self' via 'me' */)
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Simple_tag*)me))


    const Simple_lexatom_t* BufferBegin = self.buffer.begin(&self.buffer);
    const Simple_lexatom_t* BufferEnd   = self.buffer.end(&self.buffer);
    (void)me; (void)BufferBegin; (void)BufferEnd;

}

 void
Simple_Buffer_print_overflow_message(Simple_Buffer* buffer); 

void
Simple_PRE_LONG_X_DTC_on_buffer_overflow(void*  me /* 'aux' -> 'self' via 'me' */)
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Simple_tag*)me))

    const Simple_lexatom_t* LexemeBegin = self.buffer._lexeme_start_p;
    const Simple_lexatom_t* LexemeEnd   = self.buffer._read_p;
    const size_t             BufferSize  = (size_t)(self.buffer.size(&self.buffer)); 


#   line 22 "challenge-with-tiny-buffer-sizes.qx"

#   line 1234 "Simple/Simple.c"

    (void)me; (void)LexemeBegin; (void)LexemeEnd; (void)BufferSize;
}
#undef self
#undef LexemeNull
#undef FLUSH

static void
Simple_PRE_X_counter_on_arbitrary_lexeme(struct Simple_tag* me, Simple_lexatom_t* LexemeBegin, Simple_lexatom_t* LexemeEnd)
{
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Simple_tag*)me))
/*  'QUEX_GOTO_STATE' requires 'QUEX_LABEL_STATE_ROUTER' */
#   define QUEX_LABEL_STATE_ROUTER _75
    Simple_lexatom_t    input                   = (Simple_lexatom_t)(0x00);
    Simple_goto_label_t target_state_index      = (Simple_goto_label_t)-1;
    Simple_goto_label_t target_state_else_index = (Simple_goto_label_t)-1;
#ifdef QUEX_OPTION_DEBUG_SHOW_EXT
    Simple_lexatom_t** position = (Simple_lexatom_t**)0;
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
_58:
    /* (816 from BEFORE_ENTRY)  */
    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _65;


    __quex_debug_init_state("PRE_X:skip", 816);
switch( input ) {
case 0x0: goto _65;
case 0x9: goto _60;
case 0xA: goto _59;
default: goto _61;
}


    __quex_assert_no_passage();
_65:
    /* (DROP_OUT from 816)  */
goto _69;

    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_62:
    /* (DROP_OUT from 810)  */
goto _66;


    __quex_assert_no_passage();
_63:
    /* (DROP_OUT from 812)  */
goto _67;


    __quex_assert_no_passage();
_64:
    /* (DROP_OUT from 814)  */
goto _68;


    __quex_assert_no_passage();
_59:
    /* (810 from 816)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _62;


    __quex_debug_state(810);
goto _62;


    __quex_assert_no_passage();
_60:
    /* (812 from 816)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _63;


    __quex_debug_state(812);
goto _63;


    __quex_assert_no_passage();
_61:
    /* (814 from 816)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);

if( me->buffer._read_p == LexemeEnd ) goto _64;


    __quex_debug_state(814);
goto _64;

    /* (*) Terminal states _______________________________________________________
     *
     * States that implement actions of the 'winner patterns.                     */
_66:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter (single step)>\n");
    me->counter._line_number_at_end += ((size_t)1); __quex_debug_counter();

    me->counter._column_number_at_end = (1); __quex_debug_counter();
    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _58;

_67:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter (single step)>\n");

self.counter._column_number_at_end -= 1;
self.counter._column_number_at_end &= ~ ((size_t)0x3);
self.counter._column_number_at_end += 4 + 1;


    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _58;

_68:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter (single step)>\n");
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();

    (me->buffer._lexeme_start_p) = (me->buffer._read_p);

goto _58;

_69:
    __quex_debug("* TERMINAL <TERMINAL column_line_counter exit>\n");
goto _57;

if(0) {
    /* Avoid unreferenced labels. */
    goto _66;
    goto _67;
    goto _68;
    goto _69;
}
_77: /* COUNT TERMINAL: BAD_LEXATOM */
;
_76: /* COUNT TERMINAL: FAILURE     */
goto _57;
_57:
/* Assert: lexeme in codec's character boundaries. */

     __quex_assert(me->buffer._read_p == LexemeEnd);
    me->buffer._lexeme_start_p = LexemeBegin;
    return;
    __quex_assert_no_passage();
    goto _75; /* prevent unused label */
_75:

#undef self


#undef QUEX_LABEL_STATE_ROUTER


     goto _75; /* in QUEX_GOTO_STATE       */
     goto _77; /* to BAD_LEXATOM           */

    /* Avoid compiler warning: 'Unused labels' */

    goto _76;
    (void)target_state_index;
    (void)target_state_else_index;
}

#include "Simple/lib/buffer/Buffer"
#include "Simple/lib/token/TokenQueue"

#ifdef    CONTINUE
#   undef CONTINUE
#endif
#define   CONTINUE do { goto _113; } while(0)

#ifdef    FLUSH
#   undef FLUSH
#endif
#define   FLUSH   do { goto _112; } while(0)

void  
Simple_PRE_X_analyzer_function(struct Simple_tag* me) 
{
    /* NOTE: Different modes correspond to different analyzer functions. The 
     *       analyzer functions are all located inside the main class as static
     *       functions. That means, they are something like 'globals'. They 
     *       receive a pointer to the lexical analyzer, since static members do
     *       not have access to the 'this' pointer.                          */
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Simple_tag*)me))
#   define PRE_X             (&Simple_PRE_X)
#   define PRE_X_PC          (&Simple_PRE_X_PC)
#   define PRE_X_DTC         (&Simple_PRE_X_DTC)
#   define PRE_LONG_X        (&Simple_PRE_LONG_X)
#   define PRE_LONG_X_PC     (&Simple_PRE_LONG_X_PC)
#   define PRE_LONG_X_DTC    (&Simple_PRE_LONG_X_DTC)
/*  'QUEX_GOTO_STATE' requires 'QUEX_LABEL_STATE_ROUTER' */
#   define QUEX_LABEL_STATE_ROUTER _116

    /* Lexeme setup: 
     *
     * There is a temporary zero stored at the end of each lexeme, if the action 
     * references to the 'Lexeme'. 'LexemeNull' provides a reference to an empty
     * zero terminated string.                                                    */
#if defined(QUEX_OPTION_ASSERTS)
#   define Lexeme       Simple_access_Lexeme((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeBegin  Simple_access_LexemeBegin((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeL      Simple_access_LexemeL((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeEnd    Simple_access_LexemeEnd((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#else
#   define Lexeme       (me->buffer._lexeme_start_p)
#   define LexemeBegin  Lexeme
#   define LexemeL      ((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))
#   define LexemeEnd    me->buffer._read_p
#endif

#define LexemeNull      (&Simple_LexemeNull)
#define LineNEnd   me->counter._line_number_at_end
#define LineN      me->counter._line_number_at_begin
#define ColumnNEnd me->counter._column_number_at_end
#define ColumnN    me->counter._column_number_at_begin
    Simple_lexatom_t    input                     = (Simple_lexatom_t)(0x00);
    int                  pre_context_5_fulfilled_f = 0;
    Simple_lexatom_t**  position                  = 0x0;
    const size_t         PositionRegisterN         = (size_t)0;
    Simple_goto_label_t target_state_else_index   = (Simple_goto_label_t)-1;
    Simple_goto_label_t target_state_index        = (Simple_goto_label_t)-1;
    E_LoadResult         load_result               = E_LoadResult_VOID;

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
_115:
    me->buffer._lexeme_start_p = me->buffer._read_p;
    QUEX_Simple_LEXEME_TERMINATING_ZERO_UNDO(&me->buffer);

    /* (838 from BEFORE_ENTRY)  */
    --(me->buffer._read_p);

_87:
    input = *(me->buffer._read_p);


    __quex_debug_init_state("%s:Pre-Context:%s", 838);
if     ( input == 0x20 )  goto _80;
else if( input == 0x0 )   goto _83;
else                      goto _81;


    __quex_assert_no_passage();
_82:
    /* (838 from RELOAD_BACKWARD)  */
    goto _87;


    __quex_assert_no_passage();
_81:
    /* (DROP_OUT from 838) (DROP_OUT from 839)  */

goto _79;

    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_80:
    /* (839 from 838) (839 from 839)  */

    pre_context_5_fulfilled_f = 1;
    __quex_debug("pre_context_5_fulfilled_f = true\n");

    --(me->buffer._read_p);

_92:
    input = *(me->buffer._read_p);


    __quex_debug_state(839);
if     ( input == 0x20 )  goto _80;
else if( input == 0x0 )   goto _85;
else                      goto _81;


    __quex_assert_no_passage();
_84:
    /* (839 from RELOAD_BACKWARD)  */
    goto _92;
_79:
if( (me->buffer._backup_lexatom_index_of_lexeme_start_p) != ((QUEX_TYPE_STREAM_POSITION)-1) ) {

if( false == Simple_Buffer_seek(&me->buffer, (me->buffer._backup_lexatom_index_of_lexeme_start_p)) ) {

self.error_code_set_if_first(&self, E_Error_File_SeekFailed);

FLUSH;
}
me->buffer._lexeme_start_p = me->buffer._read_p;
(me->buffer._backup_lexatom_index_of_lexeme_start_p) = ((QUEX_TYPE_STREAM_POSITION)-1);
} else {
me->buffer._read_p = me->buffer._lexeme_start_p;
}
_93:
    /* (854 from BEFORE_ENTRY) (854 from RELOAD_FORWARD)  */

    input = *(me->buffer._read_p);


    __quex_debug_init_state("PRE_X:Core", 854);
switch( input ) {
case 0x0: goto _99;
case 0x20: goto _94;
case 0x78: goto _95;
default: goto _97;
}


    __quex_assert_no_passage();
_98:
    /* (DROP_OUT from 855)  */
if( pre_context_5_fulfilled_f ) {
goto _5;
}

goto _6;
_104:
    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_96:
    /* (DROP_OUT from 852)  */
goto _7;


    __quex_assert_no_passage();
_97:
    /* (DROP_OUT from 854)  */
    me->buffer._read_p = me->buffer._lexeme_start_p + 1;
goto _9;
    goto _104;


    __quex_assert_no_passage();
_94:
    /* (852 from 854)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(852);
goto _96;


    __quex_assert_no_passage();
_95:
    /* (855 from 854) (855 from 855)  */

    ++(me->buffer._read_p);

_108:
    input = *(me->buffer._read_p);


    __quex_debug_state(855);
if     ( input == 0x78 )  goto _95;
else if( input == 0x0 )   goto _101;
else                      goto _98;


    __quex_assert_no_passage();
_100:
    /* (855 from RELOAD_FORWARD)  */
    goto _108;

    /* (*) Terminal states _______________________________________________________
     *
     * States that implement actions of the 'winner patterns.                     */
_5:
    __quex_debug("* TERMINAL [ ]+/x+/\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))); __quex_debug_counter();

{

#   line 27 "challenge-with-tiny-buffer-sizes.qx"
self.send_text(&self, QUEX_TKN_WHITESPACE_XP, me->buffer._lexeme_start_p, me->buffer._read_p);
return;

#   line 1666 "Simple/Simple.c"

}
FLUSH;
_6:
    __quex_debug("* TERMINAL x+\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))); __quex_debug_counter();

{

#   line 28 "challenge-with-tiny-buffer-sizes.qx"
self.send_text(&self, QUEX_TKN_XP, me->buffer._lexeme_start_p, me->buffer._read_p);
return;

#   line 1682 "Simple/Simple.c"

}
FLUSH;
_7:
    __quex_debug("* TERMINAL [ ]\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();

{

#   line 29 "challenge-with-tiny-buffer-sizes.qx"
self.send_text(&self, QUEX_TKN_WHITESPACE, me->buffer._lexeme_start_p, me->buffer._read_p);
return;

#   line 1698 "Simple/Simple.c"

}
FLUSH;
_8:
    __quex_debug("* TERMINAL BAD_LEXATOM\n");
Simple_PRE_X_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

{
#define BadLexatom ((me->buffer._read_p > me->buffer._memory._front && me->buffer._read_p <= me->buffer.input.end_p) ? (me->buffer._read_p[-1]) : (Simple_lexatom_t)-1)
self.error_code_set_if_first(&self, E_Error_OnBadLexatom);
self.send(&self, QUEX_TKN_TERMINATION);
return;
#undef BadLexatom

}
    /* Bad lexatom detection FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_12:
    __quex_debug("* TERMINAL END_OF_STREAM\n");
Simple_PRE_X_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

{

#   line 23 "challenge-with-tiny-buffer-sizes.qx"
self.send_text(&self, QUEX_TKN_TERMINATION, LexemeNull, LexemeNull);
return;

#   line 1728 "Simple/Simple.c"

}
    /* End of Stream FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_10:
    __quex_debug("* TERMINAL LOAD_FAILURE\n");
Simple_PRE_X_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

{
self.error_code_set_if_first(&self, E_Error_OnLoadFailure);
self.send(&self, QUEX_TKN_TERMINATION);
return;

}
    /* Load failure FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_9:
    __quex_debug("* TERMINAL FAILURE\n");
Simple_PRE_X_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

{
self.error_code_set_if_first(&self, E_Error_OnFailure);
self.send(&self, QUEX_TKN_TERMINATION);
return;

}
return;
_11:
    __quex_debug("* TERMINAL SKIP_RANGE_OPEN\n");
Simple_PRE_X_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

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
    goto _12;
    goto _10;
    goto _9;
    goto _11;
}
    __quex_assert_no_passage();
    goto _116; /* prevent unused label */
_116:
switch( target_state_index ) {
case 12: {
goto _12;}
case 81: {
goto _81;}
case 82: {
goto _82;}
case 84: {
goto _84;}
case 93: {
goto _93;}
case 98: {
goto _98;}
case 100: {
goto _100;}
default: {
goto _100;}
}


    __quex_assert_no_passage();
_101:
    /* (RELOAD_FORWARD from 855)  */
    target_state_index = 100; target_state_else_index = 98;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _98;

_109:

    __quex_debug3("RELOAD_FORWARD: success->%i; failure->%i", 
                  (int)target_state_index, (int)target_state_else_index);
    __quex_assert(*(me->buffer._read_p) == QUEX_Simple_SETTING_BUFFER_LEXATOM_BUFFER_BORDER);
    
    __quex_debug_reload_before();                 
    /* Callbacks: 'on_buffer_before_change()' and 'on_buffer_overflow()'
     * are called during load process upon occurrence.                        */
    load_result = Simple_Buffer_load_forward(&me->buffer, (Simple_lexatom_t**)position, PositionRegisterN);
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
    case E_LoadResult_ENCODING_ERROR: goto _8;
    case E_LoadResult_OVERFLOW:       Simple_MF_error_code_set_if_first(me, E_Error_Buffer_Overflow_LexemeTooLong); FLUSH;
    default:                          __quex_assert(false);
    }


    __quex_assert_no_passage();
_99:
    /* (RELOAD_FORWARD from 854)  */
    target_state_index = 93; target_state_else_index = 12;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _97;

    goto _109;


    __quex_assert_no_passage();
_85:
    /* (RELOAD_BACKWARD from 839)  */
    target_state_index = 84; target_state_else_index = 81;

_111:
if( me->buffer._read_p != (me->buffer._memory._front) ) goto _81;



    __quex_debug3("RELOAD_BACKWARD: success->%i; failure->%i", 
                  (int)target_state_index, (int)target_state_else_index);
    __quex_assert(input == QUEX_Simple_SETTING_BUFFER_LEXATOM_BUFFER_BORDER);

    __quex_debug_reload_before();                 
    /* Callbacks: 'on_buffer_before_change()' and 'on_buffer_overflow()'
     * are called during load process upon occurrence.                        */
    load_result = Simple_Buffer_load_backward(&me->buffer);
    __quex_debug_reload_after(load_result);

    switch( load_result ) {
    case E_LoadResult_DONE:           { target_state_index = target_state_index; goto QUEX_LABEL_STATE_ROUTER; }      
    case E_LoadResult_NO_MORE_DATA:   { target_state_index = target_state_else_index; goto QUEX_LABEL_STATE_ROUTER; } 
    case E_LoadResult_ENCODING_ERROR: goto _8;
    case E_LoadResult_FAILURE:        Simple_MF_error_code_set_if_first(me, E_Error_OnLoadFailure); FLUSH; 
    default:                          __quex_assert(false);
    }


    __quex_assert_no_passage();
_83:
    /* (RELOAD_BACKWARD from 838)  */
    target_state_index = 82; target_state_else_index = 81;

    goto _111;

_112:
/* FLUSH: return after executing 'on_after_match' code. */
    return;


_113:
/* CONTINUE -- after executing 'on_after_match' code. */

_114:
/* CONTINUE -- without executing 'on_after_match' (e.g. on FAILURE). */


    /* Mode change = another function takes over the analysis.
     * => After mode change the analyzer function needs to be quit!
     * ASSERT: 'CONTINUE' after mode change is not allowed.                   */
    __quex_assert(   me->DEBUG_analyzer_function_at_entry 
                  == me->current_analyzer_function);


    if( Simple_TokenQueue_is_full(&self._token_queue) ) {
        return;
    }

    pre_context_5_fulfilled_f = 0;

goto _115;

    __quex_assert_no_passage();

    /* Following labels are referenced in macros. It cannot be detected
     * whether the macros are applied in user code or not. To avoid compiler.
     * warnings of unused labels, they are referenced in unreachable code.   */
    goto _112; /* in FLUSH                 */
    goto _113; /* in CONTINUE              */
    goto _114; /* in CONTINUE and skippers */

    goto _116; /* in QUEX_GOTO_STATE       */


    /* Prevent compiler warning 'unused variable'.                           */
    (void)Simple_LexemeNull;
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
#   undef PRE_X
#   undef PRE_X_PC
#   undef PRE_X_DTC
#   undef PRE_LONG_X
#   undef PRE_LONG_X_PC
#   undef PRE_LONG_X_DTC
#   undef self
#   undef QUEX_LABEL_STATE_ROUTER
}
static void
Simple_PRE_X_PC_counter_on_arbitrary_lexeme(struct Simple_tag* me, Simple_lexatom_t* LexemeBegin, Simple_lexatom_t* LexemeEnd)
{
(void)me; (void)LexemeBegin; (void)LexemeEnd;
Simple_PRE_X_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));
}

#include "Simple/lib/buffer/Buffer"
#include "Simple/lib/token/TokenQueue"

#ifdef    CONTINUE
#   undef CONTINUE
#endif
#define   CONTINUE do { goto _165; } while(0)

#ifdef    FLUSH
#   undef FLUSH
#endif
#define   FLUSH   do { goto _164; } while(0)

void  
Simple_PRE_X_PC_analyzer_function(struct Simple_tag* me) 
{
    /* NOTE: Different modes correspond to different analyzer functions. The 
     *       analyzer functions are all located inside the main class as static
     *       functions. That means, they are something like 'globals'. They 
     *       receive a pointer to the lexical analyzer, since static members do
     *       not have access to the 'this' pointer.                          */
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Simple_tag*)me))
#   define PRE_X             (&Simple_PRE_X)
#   define PRE_X_PC          (&Simple_PRE_X_PC)
#   define PRE_X_DTC         (&Simple_PRE_X_DTC)
#   define PRE_LONG_X        (&Simple_PRE_LONG_X)
#   define PRE_LONG_X_PC     (&Simple_PRE_LONG_X_PC)
#   define PRE_LONG_X_DTC    (&Simple_PRE_LONG_X_DTC)
/*  'QUEX_GOTO_STATE' requires 'QUEX_LABEL_STATE_ROUTER' */
#   define QUEX_LABEL_STATE_ROUTER _168

    /* Lexeme setup: 
     *
     * There is a temporary zero stored at the end of each lexeme, if the action 
     * references to the 'Lexeme'. 'LexemeNull' provides a reference to an empty
     * zero terminated string.                                                    */
#if defined(QUEX_OPTION_ASSERTS)
#   define Lexeme       Simple_access_Lexeme((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeBegin  Simple_access_LexemeBegin((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeL      Simple_access_LexemeL((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeEnd    Simple_access_LexemeEnd((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#else
#   define Lexeme       (me->buffer._lexeme_start_p)
#   define LexemeBegin  Lexeme
#   define LexemeL      ((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))
#   define LexemeEnd    me->buffer._read_p
#endif

#define LexemeNull      (&Simple_LexemeNull)
#define LineNEnd   me->counter._line_number_at_end
#define LineN      me->counter._line_number_at_begin
#define ColumnNEnd me->counter._column_number_at_end
#define ColumnN    me->counter._column_number_at_begin
    Simple_lexatom_t    input                      = (Simple_lexatom_t)(0x00);
    int                  pre_context_25_fulfilled_f = 0;
    Simple_lexatom_t**  position                   = 0x0;
    const size_t         PositionRegisterN          = (size_t)0;
    Simple_goto_label_t target_state_else_index    = (Simple_goto_label_t)-1;
    Simple_goto_label_t target_state_index         = (Simple_goto_label_t)-1;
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
_167:
    me->buffer._lexeme_start_p = me->buffer._read_p;
    QUEX_Simple_LEXEME_TERMINATING_ZERO_UNDO(&me->buffer);

    /* (867 from BEFORE_ENTRY)  */
    --(me->buffer._read_p);

_126:
    input = *(me->buffer._read_p);


    __quex_debug_init_state("%s:Pre-Context:%s", 867);
if     ( input == 0x20 )  goto _119;
else if( input == 0x0 )   goto _122;
else                      goto _120;


    __quex_assert_no_passage();
_121:
    /* (867 from RELOAD_BACKWARD)  */
    goto _126;


    __quex_assert_no_passage();
_120:
    /* (DROP_OUT from 867) (DROP_OUT from 868)  */

goto _118;

    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_119:
    /* (868 from 867) (868 from 868)  */

    pre_context_25_fulfilled_f = 1;
    __quex_debug("pre_context_25_fulfilled_f = true\n");

    --(me->buffer._read_p);

_131:
    input = *(me->buffer._read_p);


    __quex_debug_state(868);
if     ( input == 0x20 )  goto _119;
else if( input == 0x0 )   goto _124;
else                      goto _120;


    __quex_assert_no_passage();
_123:
    /* (868 from RELOAD_BACKWARD)  */
    goto _131;
_118:
if( (me->buffer._backup_lexatom_index_of_lexeme_start_p) != ((QUEX_TYPE_STREAM_POSITION)-1) ) {

if( false == Simple_Buffer_seek(&me->buffer, (me->buffer._backup_lexatom_index_of_lexeme_start_p)) ) {

self.error_code_set_if_first(&self, E_Error_File_SeekFailed);

FLUSH;
}
me->buffer._lexeme_start_p = me->buffer._read_p;
(me->buffer._backup_lexatom_index_of_lexeme_start_p) = ((QUEX_TYPE_STREAM_POSITION)-1);
} else {
me->buffer._read_p = me->buffer._lexeme_start_p;
}
_132:
    /* (885 from BEFORE_ENTRY) (885 from RELOAD_FORWARD)  */

    input = *(me->buffer._read_p);


    __quex_debug_init_state("PRE_X_PC:Core", 885);
switch( input ) {
case 0x0: goto _143;
case 0x20: goto _134;
case 0x78: goto _135;
case 0x79: goto _133;
default: goto _139;
}


    __quex_assert_no_passage();
_140:
    /* (DROP_OUT from 887)  */
if( pre_context_25_fulfilled_f ) {
    me->buffer._read_p -= 1;
goto _13;
}

_151:
goto _14;
_150:
    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_137:
    /* (DROP_OUT from 881) (DROP_OUT from 886)  */
    goto _151;


    __quex_assert_no_passage();
_138:
    /* (DROP_OUT from 883)  */
goto _15;


    __quex_assert_no_passage();
_139:
    /* (DROP_OUT from 885)  */
    me->buffer._read_p = me->buffer._lexeme_start_p + 1;
goto _17;
    goto _150;


    __quex_assert_no_passage();
_133:
    /* (881 from 881) (881 from 885) (881 from 886) (881 from 887)  */

    ++(me->buffer._read_p);

_154:
    input = *(me->buffer._read_p);


    __quex_debug_state(881);
if     ( input >= 0x7A )  goto _137;
else if( input >= 0x78 )  goto _133;
else if( input >= 0x1 )   goto _137;
else                      goto _142;


    __quex_assert_no_passage();
_141:
    /* (881 from RELOAD_FORWARD)  */
    goto _154;


    __quex_assert_no_passage();
_134:
    /* (883 from 885)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(883);
goto _138;


    __quex_assert_no_passage();
_144:
    /* (886 from RELOAD_FORWARD)  */
_157:
    input = *(me->buffer._read_p);


    __quex_debug_state(886);
switch( input ) {
case 0x0: goto _145;
case 0x78: goto _133;
case 0x79: goto _136;
default: goto _137;
}


    __quex_assert_no_passage();
_135:
    /* (886 from 885)  */
    ++(me->buffer._read_p);

    goto _157;


    __quex_assert_no_passage();
_146:
    /* (887 from RELOAD_FORWARD)  */
_159:
    input = *(me->buffer._read_p);


    __quex_debug_state(887);
if     ( input >= 0x7A )  goto _140;
else if( input >= 0x78 )  goto _133;
else if( input >= 0x1 )   goto _140;
else                      goto _147;


    __quex_assert_no_passage();
_136:
    /* (887 from 886)  */
    ++(me->buffer._read_p);

    goto _159;

    /* (*) Terminal states _______________________________________________________
     *
     * States that implement actions of the 'winner patterns.                     */
_13:
    __quex_debug("* TERMINAL [ ]+/x/y\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();

{

#   line 33 "challenge-with-tiny-buffer-sizes.qx"
self.send_text(&self, QUEX_TKN_WHITESPACE_X_PCY, me->buffer._lexeme_start_p, me->buffer._read_p);
return;

#   line 2255 "Simple/Simple.c"

}
FLUSH;
_14:
    __quex_debug("* TERMINAL [xy]+\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))); __quex_debug_counter();

{

#   line 34 "challenge-with-tiny-buffer-sizes.qx"
self.send_text(&self, QUEX_TKN_XYP, me->buffer._lexeme_start_p, me->buffer._read_p);
return;

#   line 2271 "Simple/Simple.c"

}
FLUSH;
_15:
    __quex_debug("* TERMINAL [ ]\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();

{

#   line 35 "challenge-with-tiny-buffer-sizes.qx"
self.send_text(&self, QUEX_TKN_WHITESPACE, me->buffer._lexeme_start_p, me->buffer._read_p);
return;

#   line 2287 "Simple/Simple.c"

}
FLUSH;
_16:
    __quex_debug("* TERMINAL BAD_LEXATOM\n");
Simple_PRE_X_PC_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

{
#define BadLexatom ((me->buffer._read_p > me->buffer._memory._front && me->buffer._read_p <= me->buffer.input.end_p) ? (me->buffer._read_p[-1]) : (Simple_lexatom_t)-1)
self.error_code_set_if_first(&self, E_Error_OnBadLexatom);
self.send(&self, QUEX_TKN_TERMINATION);
return;
#undef BadLexatom

}
    /* Bad lexatom detection FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_20:
    __quex_debug("* TERMINAL END_OF_STREAM\n");
Simple_PRE_X_PC_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

{

#   line 23 "challenge-with-tiny-buffer-sizes.qx"
self.send_text(&self, QUEX_TKN_TERMINATION, LexemeNull, LexemeNull);
return;

#   line 2317 "Simple/Simple.c"

}
    /* End of Stream FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_18:
    __quex_debug("* TERMINAL LOAD_FAILURE\n");
Simple_PRE_X_PC_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

{
self.error_code_set_if_first(&self, E_Error_OnLoadFailure);
self.send(&self, QUEX_TKN_TERMINATION);
return;

}
    /* Load failure FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_17:
    __quex_debug("* TERMINAL FAILURE\n");
Simple_PRE_X_PC_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

{
self.error_code_set_if_first(&self, E_Error_OnFailure);
self.send(&self, QUEX_TKN_TERMINATION);
return;

}
return;
_19:
    __quex_debug("* TERMINAL SKIP_RANGE_OPEN\n");
Simple_PRE_X_PC_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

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
    goto _13;
    goto _14;
    goto _15;
    goto _16;
    goto _20;
    goto _18;
    goto _17;
    goto _19;
}
    __quex_assert_no_passage();
    goto _168; /* prevent unused label */
_168:
switch( target_state_index ) {
case 20: {
goto _20;}
case 120: {
goto _120;}
case 121: {
goto _121;}
case 123: {
goto _123;}
case 132: {
goto _132;}
case 137: {
goto _137;}
case 140: {
goto _140;}
case 141: {
goto _141;}
case 144: {
goto _144;}
case 146: {
goto _146;}
default: {
goto _146;}
}


    __quex_assert_no_passage();
_145:
    /* (RELOAD_FORWARD from 886)  */
    target_state_index = 144; target_state_else_index = 137;

_161:
if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _137;

_160:

    __quex_debug3("RELOAD_FORWARD: success->%i; failure->%i", 
                  (int)target_state_index, (int)target_state_else_index);
    __quex_assert(*(me->buffer._read_p) == QUEX_Simple_SETTING_BUFFER_LEXATOM_BUFFER_BORDER);
    
    __quex_debug_reload_before();                 
    /* Callbacks: 'on_buffer_before_change()' and 'on_buffer_overflow()'
     * are called during load process upon occurrence.                        */
    load_result = Simple_Buffer_load_forward(&me->buffer, (Simple_lexatom_t**)position, PositionRegisterN);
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
    case E_LoadResult_ENCODING_ERROR: goto _16;
    case E_LoadResult_OVERFLOW:       Simple_MF_error_code_set_if_first(me, E_Error_Buffer_Overflow_LexemeTooLong); FLUSH;
    default:                          __quex_assert(false);
    }


    __quex_assert_no_passage();
_142:
    /* (RELOAD_FORWARD from 881)  */
    target_state_index = 141; target_state_else_index = 137;

    goto _161;


    __quex_assert_no_passage();
_143:
    /* (RELOAD_FORWARD from 885)  */
    target_state_index = 132; target_state_else_index = 20;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _139;

    goto _160;


    __quex_assert_no_passage();
_147:
    /* (RELOAD_FORWARD from 887)  */
    target_state_index = 146; target_state_else_index = 140;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _140;

    goto _160;


    __quex_assert_no_passage();
_124:
    /* (RELOAD_BACKWARD from 868)  */
    target_state_index = 123; target_state_else_index = 120;

_163:
if( me->buffer._read_p != (me->buffer._memory._front) ) goto _120;



    __quex_debug3("RELOAD_BACKWARD: success->%i; failure->%i", 
                  (int)target_state_index, (int)target_state_else_index);
    __quex_assert(input == QUEX_Simple_SETTING_BUFFER_LEXATOM_BUFFER_BORDER);

    __quex_debug_reload_before();                 
    /* Callbacks: 'on_buffer_before_change()' and 'on_buffer_overflow()'
     * are called during load process upon occurrence.                        */
    load_result = Simple_Buffer_load_backward(&me->buffer);
    __quex_debug_reload_after(load_result);

    switch( load_result ) {
    case E_LoadResult_DONE:           { target_state_index = target_state_index; goto QUEX_LABEL_STATE_ROUTER; }      
    case E_LoadResult_NO_MORE_DATA:   { target_state_index = target_state_else_index; goto QUEX_LABEL_STATE_ROUTER; } 
    case E_LoadResult_ENCODING_ERROR: goto _16;
    case E_LoadResult_FAILURE:        Simple_MF_error_code_set_if_first(me, E_Error_OnLoadFailure); FLUSH; 
    default:                          __quex_assert(false);
    }


    __quex_assert_no_passage();
_122:
    /* (RELOAD_BACKWARD from 867)  */
    target_state_index = 121; target_state_else_index = 120;

    goto _163;

_164:
/* FLUSH: return after executing 'on_after_match' code. */
    return;


_165:
/* CONTINUE -- after executing 'on_after_match' code. */

_166:
/* CONTINUE -- without executing 'on_after_match' (e.g. on FAILURE). */


    /* Mode change = another function takes over the analysis.
     * => After mode change the analyzer function needs to be quit!
     * ASSERT: 'CONTINUE' after mode change is not allowed.                   */
    __quex_assert(   me->DEBUG_analyzer_function_at_entry 
                  == me->current_analyzer_function);


    if( Simple_TokenQueue_is_full(&self._token_queue) ) {
        return;
    }

    pre_context_25_fulfilled_f = 0;

goto _167;

    __quex_assert_no_passage();

    /* Following labels are referenced in macros. It cannot be detected
     * whether the macros are applied in user code or not. To avoid compiler.
     * warnings of unused labels, they are referenced in unreachable code.   */
    goto _164; /* in FLUSH                 */
    goto _165; /* in CONTINUE              */
    goto _166; /* in CONTINUE and skippers */

    goto _168; /* in QUEX_GOTO_STATE       */


    /* Prevent compiler warning 'unused variable'.                           */
    (void)Simple_LexemeNull;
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
#   undef PRE_X
#   undef PRE_X_PC
#   undef PRE_X_DTC
#   undef PRE_LONG_X
#   undef PRE_LONG_X_PC
#   undef PRE_LONG_X_DTC
#   undef self
#   undef QUEX_LABEL_STATE_ROUTER
}
static void
Simple_PRE_X_DTC_counter_on_arbitrary_lexeme(struct Simple_tag* me, Simple_lexatom_t* LexemeBegin, Simple_lexatom_t* LexemeEnd)
{
(void)me; (void)LexemeBegin; (void)LexemeEnd;
Simple_PRE_X_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));
}

#include "Simple/lib/buffer/Buffer"
#include "Simple/lib/token/TokenQueue"

#ifdef    CONTINUE
#   undef CONTINUE
#endif
#define   CONTINUE do { goto _217; } while(0)

#ifdef    FLUSH
#   undef FLUSH
#endif
#define   FLUSH   do { goto _216; } while(0)

void  
Simple_PRE_X_DTC_analyzer_function(struct Simple_tag* me) 
{
    /* NOTE: Different modes correspond to different analyzer functions. The 
     *       analyzer functions are all located inside the main class as static
     *       functions. That means, they are something like 'globals'. They 
     *       receive a pointer to the lexical analyzer, since static members do
     *       not have access to the 'this' pointer.                          */
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Simple_tag*)me))
#   define PRE_X             (&Simple_PRE_X)
#   define PRE_X_PC          (&Simple_PRE_X_PC)
#   define PRE_X_DTC         (&Simple_PRE_X_DTC)
#   define PRE_LONG_X        (&Simple_PRE_LONG_X)
#   define PRE_LONG_X_PC     (&Simple_PRE_LONG_X_PC)
#   define PRE_LONG_X_DTC    (&Simple_PRE_LONG_X_DTC)
/*  'QUEX_GOTO_STATE' requires 'QUEX_LABEL_STATE_ROUTER' */
#   define QUEX_LABEL_STATE_ROUTER _220

    /* Lexeme setup: 
     *
     * There is a temporary zero stored at the end of each lexeme, if the action 
     * references to the 'Lexeme'. 'LexemeNull' provides a reference to an empty
     * zero terminated string.                                                    */
#if defined(QUEX_OPTION_ASSERTS)
#   define Lexeme       Simple_access_Lexeme((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeBegin  Simple_access_LexemeBegin((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeL      Simple_access_LexemeL((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeEnd    Simple_access_LexemeEnd((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#else
#   define Lexeme       (me->buffer._lexeme_start_p)
#   define LexemeBegin  Lexeme
#   define LexemeL      ((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))
#   define LexemeEnd    me->buffer._read_p
#endif

#define LexemeNull      (&Simple_LexemeNull)
#define LineNEnd   me->counter._line_number_at_end
#define LineN      me->counter._line_number_at_begin
#define ColumnNEnd me->counter._column_number_at_end
#define ColumnN    me->counter._column_number_at_begin
    Simple_lexatom_t    input                      = (Simple_lexatom_t)(0x00);
    int                  pre_context_43_fulfilled_f = 0;
    Simple_lexatom_t**  position                   = 0x0;
    const size_t         PositionRegisterN          = (size_t)0;
    Simple_goto_label_t target_state_else_index    = (Simple_goto_label_t)-1;
    Simple_goto_label_t target_state_index         = (Simple_goto_label_t)-1;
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
_219:
    me->buffer._lexeme_start_p = me->buffer._read_p;
    QUEX_Simple_LEXEME_TERMINATING_ZERO_UNDO(&me->buffer);

    /* (899 from BEFORE_ENTRY)  */
    --(me->buffer._read_p);

_178:
    input = *(me->buffer._read_p);


    __quex_debug_init_state("%s:Pre-Context:%s", 899);
if     ( input == 0x20 )  goto _171;
else if( input == 0x0 )   goto _174;
else                      goto _172;


    __quex_assert_no_passage();
_173:
    /* (899 from RELOAD_BACKWARD)  */
    goto _178;


    __quex_assert_no_passage();
_172:
    /* (DROP_OUT from 899) (DROP_OUT from 900)  */

goto _170;

    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_171:
    /* (900 from 899) (900 from 900)  */

    pre_context_43_fulfilled_f = 1;
    __quex_debug("pre_context_43_fulfilled_f = true\n");

    --(me->buffer._read_p);

_183:
    input = *(me->buffer._read_p);


    __quex_debug_state(900);
if     ( input == 0x20 )  goto _171;
else if( input == 0x0 )   goto _176;
else                      goto _172;


    __quex_assert_no_passage();
_175:
    /* (900 from RELOAD_BACKWARD)  */
    goto _183;
_170:
if( (me->buffer._backup_lexatom_index_of_lexeme_start_p) != ((QUEX_TYPE_STREAM_POSITION)-1) ) {

if( false == Simple_Buffer_seek(&me->buffer, (me->buffer._backup_lexatom_index_of_lexeme_start_p)) ) {

self.error_code_set_if_first(&self, E_Error_File_SeekFailed);

FLUSH;
}
me->buffer._lexeme_start_p = me->buffer._read_p;
(me->buffer._backup_lexatom_index_of_lexeme_start_p) = ((QUEX_TYPE_STREAM_POSITION)-1);
} else {
me->buffer._read_p = me->buffer._lexeme_start_p;
}
_190:
    /* (926 from BEFORE_ENTRY) (926 from RELOAD_FORWARD)  */

    input = *(me->buffer._read_p);


    __quex_debug_init_state("PRE_X_DTC:Core", 926);
switch( input ) {
case 0x0: goto _198;
case 0x20: goto _191;
case 0x78: goto _192;
default: goto _195;
}


    __quex_assert_no_passage();
_197:
    /* (DROP_OUT from 928)  */
if( pre_context_43_fulfilled_f ) {
goto _23;
}

_206:
goto _24;
_205:
    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_194:
    /* (DROP_OUT from 924)  */
goto _25;


    __quex_assert_no_passage();
_196:
    /* (DROP_OUT from 927)  */
    goto _206;


    __quex_assert_no_passage();
_195:
    /* (DROP_OUT from 926)  */
    me->buffer._read_p = me->buffer._lexeme_start_p + 1;
goto _27;
    goto _205;


    __quex_assert_no_passage();
_193:
    /* (928 from 928) (928 from 927)  */

    ++(me->buffer._read_p);

_209:
    input = *(me->buffer._read_p);


    __quex_debug_state(928);
if     ( input == 0x78 )  goto _193;
else if( input == 0x0 )   goto _202;
else                      goto _197;


    __quex_assert_no_passage();
_201:
    /* (928 from RELOAD_FORWARD)  */
    goto _209;


    __quex_assert_no_passage();
_191:
    /* (924 from 926)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(924);
goto _194;


    __quex_assert_no_passage();
_199:
    /* (927 from RELOAD_FORWARD)  */
_212:
    input = *(me->buffer._read_p);


    __quex_debug_state(927);
if     ( input == 0x78 )  goto _193;
else if( input == 0x0 )   goto _200;
else                      goto _196;


    __quex_assert_no_passage();
_192:
    /* (927 from 926)  */
    ++(me->buffer._read_p);

    goto _212;
_21:
    /* (909 from BEFORE_ENTRY)  */
    --(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_init_state("PRE_X_DTC:Backward-Input-Position-Detection", 909);
if( input == 0x78 )  goto _184;
else                 goto _186;


    __quex_assert_no_passage();
_186:
    /* (DROP_OUT from 909)  */
__quex_assert_no_passage();

    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_185:
    /* (DROP_OUT from 906)  */
__quex_debug("pattern 49: backward input position detected\n");

    ++(me->buffer._read_p);

goto _22;


    __quex_assert_no_passage();
_184:
    /* (906 from 909)  */
    --(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(906);
goto _185;

    /* (*) Terminal states _______________________________________________________
     *
     * States that implement actions of the 'winner patterns.                     */
_23:
    __quex_debug("* TERMINAL [ ]+/x+/x\n");
    goto _21;
_22:
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))); __quex_debug_counter();

{

#   line 39 "challenge-with-tiny-buffer-sizes.qx"
self.send_text(&self, QUEX_TKN_WHITESPACE_XP, me->buffer._lexeme_start_p, me->buffer._read_p);
return;

#   line 2883 "Simple/Simple.c"

}
FLUSH;
_24:
    __quex_debug("* TERMINAL x+\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))); __quex_debug_counter();

{

#   line 40 "challenge-with-tiny-buffer-sizes.qx"
self.send_text(&self, QUEX_TKN_XP, me->buffer._lexeme_start_p, me->buffer._read_p);
return;

#   line 2899 "Simple/Simple.c"

}
FLUSH;
_25:
    __quex_debug("* TERMINAL [ ]\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();

{

#   line 41 "challenge-with-tiny-buffer-sizes.qx"
self.send_text(&self, QUEX_TKN_WHITESPACE, me->buffer._lexeme_start_p, me->buffer._read_p);
return;

#   line 2915 "Simple/Simple.c"

}
FLUSH;
_26:
    __quex_debug("* TERMINAL BAD_LEXATOM\n");
Simple_PRE_X_DTC_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

{
#define BadLexatom ((me->buffer._read_p > me->buffer._memory._front && me->buffer._read_p <= me->buffer.input.end_p) ? (me->buffer._read_p[-1]) : (Simple_lexatom_t)-1)
self.error_code_set_if_first(&self, E_Error_OnBadLexatom);
self.send(&self, QUEX_TKN_TERMINATION);
return;
#undef BadLexatom

}
    /* Bad lexatom detection FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_30:
    __quex_debug("* TERMINAL END_OF_STREAM\n");
Simple_PRE_X_DTC_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

{

#   line 23 "challenge-with-tiny-buffer-sizes.qx"
self.send_text(&self, QUEX_TKN_TERMINATION, LexemeNull, LexemeNull);
return;

#   line 2945 "Simple/Simple.c"

}
    /* End of Stream FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_28:
    __quex_debug("* TERMINAL LOAD_FAILURE\n");
Simple_PRE_X_DTC_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

{
self.error_code_set_if_first(&self, E_Error_OnLoadFailure);
self.send(&self, QUEX_TKN_TERMINATION);
return;

}
    /* Load failure FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_27:
    __quex_debug("* TERMINAL FAILURE\n");
Simple_PRE_X_DTC_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

{
self.error_code_set_if_first(&self, E_Error_OnFailure);
self.send(&self, QUEX_TKN_TERMINATION);
return;

}
return;
_29:
    __quex_debug("* TERMINAL SKIP_RANGE_OPEN\n");
Simple_PRE_X_DTC_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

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
    goto _23;
    goto _24;
    goto _25;
    goto _26;
    goto _30;
    goto _28;
    goto _27;
    goto _29;
}
    __quex_assert_no_passage();
    goto _220; /* prevent unused label */
_220:
switch( target_state_index ) {
case 30: {
goto _30;}
case 172: {
goto _172;}
case 173: {
goto _173;}
case 175: {
goto _175;}
case 190: {
goto _190;}
case 196: {
goto _196;}
case 197: {
goto _197;}
case 199: {
goto _199;}
case 201: {
goto _201;}
default: {
goto _201;}
}


    __quex_assert_no_passage();
_202:
    /* (RELOAD_FORWARD from 928)  */
    target_state_index = 201; target_state_else_index = 197;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _197;

_213:

    __quex_debug3("RELOAD_FORWARD: success->%i; failure->%i", 
                  (int)target_state_index, (int)target_state_else_index);
    __quex_assert(*(me->buffer._read_p) == QUEX_Simple_SETTING_BUFFER_LEXATOM_BUFFER_BORDER);
    
    __quex_debug_reload_before();                 
    /* Callbacks: 'on_buffer_before_change()' and 'on_buffer_overflow()'
     * are called during load process upon occurrence.                        */
    load_result = Simple_Buffer_load_forward(&me->buffer, (Simple_lexatom_t**)position, PositionRegisterN);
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
    case E_LoadResult_ENCODING_ERROR: goto _26;
    case E_LoadResult_OVERFLOW:       Simple_MF_error_code_set_if_first(me, E_Error_Buffer_Overflow_LexemeTooLong); FLUSH;
    default:                          __quex_assert(false);
    }


    __quex_assert_no_passage();
_198:
    /* (RELOAD_FORWARD from 926)  */
    target_state_index = 190; target_state_else_index = 30;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _195;

    goto _213;


    __quex_assert_no_passage();
_200:
    /* (RELOAD_FORWARD from 927)  */
    target_state_index = 199; target_state_else_index = 196;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _196;

    goto _213;


    __quex_assert_no_passage();
_176:
    /* (RELOAD_BACKWARD from 900)  */
    target_state_index = 175; target_state_else_index = 172;

_215:
if( me->buffer._read_p != (me->buffer._memory._front) ) goto _172;



    __quex_debug3("RELOAD_BACKWARD: success->%i; failure->%i", 
                  (int)target_state_index, (int)target_state_else_index);
    __quex_assert(input == QUEX_Simple_SETTING_BUFFER_LEXATOM_BUFFER_BORDER);

    __quex_debug_reload_before();                 
    /* Callbacks: 'on_buffer_before_change()' and 'on_buffer_overflow()'
     * are called during load process upon occurrence.                        */
    load_result = Simple_Buffer_load_backward(&me->buffer);
    __quex_debug_reload_after(load_result);

    switch( load_result ) {
    case E_LoadResult_DONE:           { target_state_index = target_state_index; goto QUEX_LABEL_STATE_ROUTER; }      
    case E_LoadResult_NO_MORE_DATA:   { target_state_index = target_state_else_index; goto QUEX_LABEL_STATE_ROUTER; } 
    case E_LoadResult_ENCODING_ERROR: goto _26;
    case E_LoadResult_FAILURE:        Simple_MF_error_code_set_if_first(me, E_Error_OnLoadFailure); FLUSH; 
    default:                          __quex_assert(false);
    }


    __quex_assert_no_passage();
_174:
    /* (RELOAD_BACKWARD from 899)  */
    target_state_index = 173; target_state_else_index = 172;

    goto _215;

_216:
/* FLUSH: return after executing 'on_after_match' code. */
    return;


_217:
/* CONTINUE -- after executing 'on_after_match' code. */

_218:
/* CONTINUE -- without executing 'on_after_match' (e.g. on FAILURE). */


    /* Mode change = another function takes over the analysis.
     * => After mode change the analyzer function needs to be quit!
     * ASSERT: 'CONTINUE' after mode change is not allowed.                   */
    __quex_assert(   me->DEBUG_analyzer_function_at_entry 
                  == me->current_analyzer_function);


    if( Simple_TokenQueue_is_full(&self._token_queue) ) {
        return;
    }

    pre_context_43_fulfilled_f = 0;

goto _219;

    __quex_assert_no_passage();

    /* Following labels are referenced in macros. It cannot be detected
     * whether the macros are applied in user code or not. To avoid compiler.
     * warnings of unused labels, they are referenced in unreachable code.   */
    goto _216; /* in FLUSH                 */
    goto _217; /* in CONTINUE              */
    goto _218; /* in CONTINUE and skippers */

    goto _220; /* in QUEX_GOTO_STATE       */


    /* Prevent compiler warning 'unused variable'.                           */
    (void)Simple_LexemeNull;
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
#   undef PRE_X
#   undef PRE_X_PC
#   undef PRE_X_DTC
#   undef PRE_LONG_X
#   undef PRE_LONG_X_PC
#   undef PRE_LONG_X_DTC
#   undef self
#   undef QUEX_LABEL_STATE_ROUTER
}
static void
Simple_PRE_LONG_X_counter_on_arbitrary_lexeme(struct Simple_tag* me, Simple_lexatom_t* LexemeBegin, Simple_lexatom_t* LexemeEnd)
{
(void)me; (void)LexemeBegin; (void)LexemeEnd;
Simple_PRE_X_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));
}

#include "Simple/lib/buffer/Buffer"
#include "Simple/lib/token/TokenQueue"

#ifdef    CONTINUE
#   undef CONTINUE
#endif
#define   CONTINUE do { goto _312; } while(0)

#ifdef    FLUSH
#   undef FLUSH
#endif
#define   FLUSH   do { goto _311; } while(0)

void  
Simple_PRE_LONG_X_analyzer_function(struct Simple_tag* me) 
{
    /* NOTE: Different modes correspond to different analyzer functions. The 
     *       analyzer functions are all located inside the main class as static
     *       functions. That means, they are something like 'globals'. They 
     *       receive a pointer to the lexical analyzer, since static members do
     *       not have access to the 'this' pointer.                          */
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Simple_tag*)me))
#   define PRE_X             (&Simple_PRE_X)
#   define PRE_X_PC          (&Simple_PRE_X_PC)
#   define PRE_X_DTC         (&Simple_PRE_X_DTC)
#   define PRE_LONG_X        (&Simple_PRE_LONG_X)
#   define PRE_LONG_X_PC     (&Simple_PRE_LONG_X_PC)
#   define PRE_LONG_X_DTC    (&Simple_PRE_LONG_X_DTC)
/*  'QUEX_GOTO_STATE' requires 'QUEX_LABEL_STATE_ROUTER' */
#   define QUEX_LABEL_STATE_ROUTER _315

    /* Lexeme setup: 
     *
     * There is a temporary zero stored at the end of each lexeme, if the action 
     * references to the 'Lexeme'. 'LexemeNull' provides a reference to an empty
     * zero terminated string.                                                    */
#if defined(QUEX_OPTION_ASSERTS)
#   define Lexeme       Simple_access_Lexeme((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeBegin  Simple_access_LexemeBegin((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeL      Simple_access_LexemeL((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeEnd    Simple_access_LexemeEnd((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#else
#   define Lexeme       (me->buffer._lexeme_start_p)
#   define LexemeBegin  Lexeme
#   define LexemeL      ((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))
#   define LexemeEnd    me->buffer._read_p
#endif

#define LexemeNull      (&Simple_LexemeNull)
#define LineNEnd   me->counter._line_number_at_end
#define LineN      me->counter._line_number_at_begin
#define ColumnNEnd me->counter._column_number_at_end
#define ColumnN    me->counter._column_number_at_begin
    Simple_lexatom_t    input                      = (Simple_lexatom_t)(0x00);
    int                  pre_context_73_fulfilled_f = 0;
    Simple_lexatom_t**  position                   = 0x0;
    const size_t         PositionRegisterN          = (size_t)0;
    Simple_goto_label_t target_state_else_index    = (Simple_goto_label_t)-1;
    Simple_goto_label_t target_state_index         = (Simple_goto_label_t)-1;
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
_314:
    me->buffer._lexeme_start_p = me->buffer._read_p;
    QUEX_Simple_LEXEME_TERMINATING_ZERO_UNDO(&me->buffer);

    /* (976 from BEFORE_ENTRY)  */
    --(me->buffer._read_p);

_264:
    input = *(me->buffer._read_p);


    __quex_debug_init_state("%s:Pre-Context:%s", 976);
if     ( input == 0x6B )  goto _235;
else if( input == 0x0 )   goto _262;
else                      goto _236;


    __quex_assert_no_passage();
_261:
    /* (976 from RELOAD_BACKWARD)  */
    goto _264;


    __quex_assert_no_passage();
_236:
    /* (DROP_OUT from 963) (DROP_OUT from 964) (DROP_OUT from 965) (DROP_OUT from 966) (DROP_OUT from 967) (DROP_OUT from 968) (DROP_OUT from 969) (DROP_OUT from 970) (DROP_OUT from 971) (DROP_OUT from 972) (DROP_OUT from 973) (DROP_OUT from 974) (DROP_OUT from 975) (DROP_OUT from 976)  */

goto _222;

    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_223:
    /* (963 from 964)  */
    pre_context_73_fulfilled_f = 1;
    __quex_debug("pre_context_73_fulfilled_f = true\n");

    --(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(963);
goto _236;


    __quex_assert_no_passage();
_237:
    /* (964 from RELOAD_BACKWARD)  */
_269:
    input = *(me->buffer._read_p);


    __quex_debug_state(964);
if     ( input == 0x6C )  goto _223;
else if( input == 0x0 )   goto _238;
else                      goto _236;


    __quex_assert_no_passage();
_224:
    /* (964 from 965)  */
    --(me->buffer._read_p);

    goto _269;


    __quex_assert_no_passage();
_239:
    /* (965 from RELOAD_BACKWARD)  */
_271:
    input = *(me->buffer._read_p);


    __quex_debug_state(965);
if     ( input == 0x6F )  goto _224;
else if( input == 0x0 )   goto _240;
else                      goto _236;


    __quex_assert_no_passage();
_225:
    /* (965 from 966)  */
    --(me->buffer._read_p);

    goto _271;


    __quex_assert_no_passage();
_241:
    /* (966 from RELOAD_BACKWARD)  */
_273:
    input = *(me->buffer._read_p);


    __quex_debug_state(966);
if     ( input == 0x6E )  goto _225;
else if( input == 0x0 )   goto _242;
else                      goto _236;


    __quex_assert_no_passage();
_226:
    /* (966 from 967)  */
    --(me->buffer._read_p);

    goto _273;


    __quex_assert_no_passage();
_243:
    /* (967 from RELOAD_BACKWARD)  */
_275:
    input = *(me->buffer._read_p);


    __quex_debug_state(967);
if     ( input == 0x67 )  goto _226;
else if( input == 0x0 )   goto _244;
else                      goto _236;


    __quex_assert_no_passage();
_227:
    /* (967 from 968)  */
    --(me->buffer._read_p);

    goto _275;


    __quex_assert_no_passage();
_245:
    /* (968 from RELOAD_BACKWARD)  */
_277:
    input = *(me->buffer._read_p);


    __quex_debug_state(968);
if     ( input == 0x2D )  goto _227;
else if( input == 0x0 )   goto _246;
else                      goto _236;


    __quex_assert_no_passage();
_228:
    /* (968 from 969)  */
    --(me->buffer._read_p);

    goto _277;


    __quex_assert_no_passage();
_247:
    /* (969 from RELOAD_BACKWARD)  */
_279:
    input = *(me->buffer._read_p);


    __quex_debug_state(969);
if     ( input == 0x77 )  goto _228;
else if( input == 0x0 )   goto _248;
else                      goto _236;


    __quex_assert_no_passage();
_229:
    /* (969 from 970)  */
    --(me->buffer._read_p);

    goto _279;


    __quex_assert_no_passage();
_249:
    /* (970 from RELOAD_BACKWARD)  */
_281:
    input = *(me->buffer._read_p);


    __quex_debug_state(970);
if     ( input == 0x61 )  goto _229;
else if( input == 0x0 )   goto _250;
else                      goto _236;


    __quex_assert_no_passage();
_230:
    /* (970 from 971)  */
    --(me->buffer._read_p);

    goto _281;


    __quex_assert_no_passage();
_251:
    /* (971 from RELOAD_BACKWARD)  */
_283:
    input = *(me->buffer._read_p);


    __quex_debug_state(971);
if     ( input == 0x79 )  goto _230;
else if( input == 0x0 )   goto _252;
else                      goto _236;


    __quex_assert_no_passage();
_231:
    /* (971 from 972)  */
    --(me->buffer._read_p);

    goto _283;


    __quex_assert_no_passage();
_253:
    /* (972 from RELOAD_BACKWARD)  */
_285:
    input = *(me->buffer._read_p);


    __quex_debug_state(972);
if     ( input == 0x2D )  goto _231;
else if( input == 0x0 )   goto _254;
else                      goto _236;


    __quex_assert_no_passage();
_232:
    /* (972 from 973)  */
    --(me->buffer._read_p);

    goto _285;


    __quex_assert_no_passage();
_255:
    /* (973 from RELOAD_BACKWARD)  */
_287:
    input = *(me->buffer._read_p);


    __quex_debug_state(973);
if     ( input == 0x62 )  goto _232;
else if( input == 0x0 )   goto _256;
else                      goto _236;


    __quex_assert_no_passage();
_233:
    /* (973 from 974)  */
    --(me->buffer._read_p);

    goto _287;


    __quex_assert_no_passage();
_257:
    /* (974 from RELOAD_BACKWARD)  */
_289:
    input = *(me->buffer._read_p);


    __quex_debug_state(974);
if     ( input == 0x61 )  goto _233;
else if( input == 0x0 )   goto _258;
else                      goto _236;


    __quex_assert_no_passage();
_234:
    /* (974 from 975)  */
    --(me->buffer._read_p);

    goto _289;


    __quex_assert_no_passage();
_259:
    /* (975 from RELOAD_BACKWARD)  */
_291:
    input = *(me->buffer._read_p);


    __quex_debug_state(975);
if     ( input == 0x63 )  goto _234;
else if( input == 0x0 )   goto _260;
else                      goto _236;


    __quex_assert_no_passage();
_235:
    /* (975 from 976)  */
    --(me->buffer._read_p);

    goto _291;
_222:
if( (me->buffer._backup_lexatom_index_of_lexeme_start_p) != ((QUEX_TYPE_STREAM_POSITION)-1) ) {

if( false == Simple_Buffer_seek(&me->buffer, (me->buffer._backup_lexatom_index_of_lexeme_start_p)) ) {

self.error_code_set_if_first(&self, E_Error_File_SeekFailed);

FLUSH;
}
me->buffer._lexeme_start_p = me->buffer._read_p;
(me->buffer._backup_lexatom_index_of_lexeme_start_p) = ((QUEX_TYPE_STREAM_POSITION)-1);
} else {
me->buffer._read_p = me->buffer._lexeme_start_p;
}
_292:
    /* (991 from BEFORE_ENTRY) (991 from RELOAD_FORWARD)  */

    input = *(me->buffer._read_p);


    __quex_debug_init_state("PRE_LONG_X:Core", 991);
switch( input ) {
case 0x0: goto _298;
case 0x2D: 
case 0x61: case 0x62: case 0x63: 
case 0x67: 
case 0x6B: case 0x6C: 
case 0x6E: case 0x6F: 
case 0x77: goto _293;
case 0x78: goto _294;
case 0x79: goto _293;
default: goto _296;
}


    __quex_assert_no_passage();
_297:
    /* (DROP_OUT from 992)  */
if( pre_context_73_fulfilled_f ) {
goto _31;
}

goto _32;
_303:
    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_295:
    /* (DROP_OUT from 989)  */
goto _33;


    __quex_assert_no_passage();
_296:
    /* (DROP_OUT from 991)  */
    me->buffer._read_p = me->buffer._lexeme_start_p + 1;
goto _35;
    goto _303;


    __quex_assert_no_passage();
_294:
    /* (992 from 992) (992 from 991)  */

    ++(me->buffer._read_p);

_306:
    input = *(me->buffer._read_p);


    __quex_debug_state(992);
if     ( input == 0x78 )  goto _294;
else if( input == 0x0 )   goto _300;
else                      goto _297;


    __quex_assert_no_passage();
_299:
    /* (992 from RELOAD_FORWARD)  */
    goto _306;


    __quex_assert_no_passage();
_293:
    /* (989 from 991)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(989);
goto _295;

    /* (*) Terminal states _______________________________________________________
     *
     * States that implement actions of the 'winner patterns.                     */
_31:
    __quex_debug("* TERMINAL long-way-back/x+/\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))); __quex_debug_counter();

{

#   line 45 "challenge-with-tiny-buffer-sizes.qx"
self.send_text(&self, QUEX_TKN_LONG_WAY_BACK_XP, me->buffer._lexeme_start_p, me->buffer._read_p);
return;

#   line 3678 "Simple/Simple.c"

}
FLUSH;
_32:
    __quex_debug("* TERMINAL x+\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))); __quex_debug_counter();

{

#   line 46 "challenge-with-tiny-buffer-sizes.qx"
self.send_text(&self, QUEX_TKN_XP, me->buffer._lexeme_start_p, me->buffer._read_p);
return;

#   line 3694 "Simple/Simple.c"

}
FLUSH;
_33:
    __quex_debug("* TERMINAL [longwayback\\-]\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();

{

#   line 47 "challenge-with-tiny-buffer-sizes.qx"
self.send_text(&self, QUEX_TKN_LETTER, me->buffer._lexeme_start_p, me->buffer._read_p);
return;

#   line 3710 "Simple/Simple.c"

}
FLUSH;
_34:
    __quex_debug("* TERMINAL BAD_LEXATOM\n");
Simple_PRE_LONG_X_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

{
#define BadLexatom ((me->buffer._read_p > me->buffer._memory._front && me->buffer._read_p <= me->buffer.input.end_p) ? (me->buffer._read_p[-1]) : (Simple_lexatom_t)-1)
self.error_code_set_if_first(&self, E_Error_OnBadLexatom);
self.send(&self, QUEX_TKN_TERMINATION);
return;
#undef BadLexatom

}
    /* Bad lexatom detection FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_38:
    __quex_debug("* TERMINAL END_OF_STREAM\n");
Simple_PRE_LONG_X_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

{

#   line 23 "challenge-with-tiny-buffer-sizes.qx"
self.send_text(&self, QUEX_TKN_TERMINATION, LexemeNull, LexemeNull);
return;

#   line 3740 "Simple/Simple.c"

}
    /* End of Stream FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_36:
    __quex_debug("* TERMINAL LOAD_FAILURE\n");
Simple_PRE_LONG_X_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

{
self.error_code_set_if_first(&self, E_Error_OnLoadFailure);
self.send(&self, QUEX_TKN_TERMINATION);
return;

}
    /* Load failure FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_35:
    __quex_debug("* TERMINAL FAILURE\n");
Simple_PRE_LONG_X_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

{
self.error_code_set_if_first(&self, E_Error_OnFailure);
self.send(&self, QUEX_TKN_TERMINATION);
return;

}
return;
_37:
    __quex_debug("* TERMINAL SKIP_RANGE_OPEN\n");
Simple_PRE_LONG_X_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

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
    goto _31;
    goto _32;
    goto _33;
    goto _34;
    goto _38;
    goto _36;
    goto _35;
    goto _37;
}
    __quex_assert_no_passage();
    goto _315; /* prevent unused label */
_315:
switch( target_state_index ) {
case 38: {
goto _38;}
case 236: {
goto _236;}
case 237: {
goto _237;}
case 239: {
goto _239;}
case 241: {
goto _241;}
case 243: {
goto _243;}
case 245: {
goto _245;}
case 247: {
goto _247;}
case 249: {
goto _249;}
case 251: {
goto _251;}
case 253: {
goto _253;}
case 255: {
goto _255;}
case 257: {
goto _257;}
case 259: {
goto _259;}
case 261: {
goto _261;}
case 292: {
goto _292;}
case 297: {
goto _297;}
case 299: {
goto _299;}
default: {
goto _299;}
}


    __quex_assert_no_passage();
_300:
    /* (RELOAD_FORWARD from 992)  */
    target_state_index = 299; target_state_else_index = 297;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _297;

_308:

    __quex_debug3("RELOAD_FORWARD: success->%i; failure->%i", 
                  (int)target_state_index, (int)target_state_else_index);
    __quex_assert(*(me->buffer._read_p) == QUEX_Simple_SETTING_BUFFER_LEXATOM_BUFFER_BORDER);
    
    __quex_debug_reload_before();                 
    /* Callbacks: 'on_buffer_before_change()' and 'on_buffer_overflow()'
     * are called during load process upon occurrence.                        */
    load_result = Simple_Buffer_load_forward(&me->buffer, (Simple_lexatom_t**)position, PositionRegisterN);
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
    case E_LoadResult_ENCODING_ERROR: goto _34;
    case E_LoadResult_OVERFLOW:       Simple_MF_error_code_set_if_first(me, E_Error_Buffer_Overflow_LexemeTooLong); FLUSH;
    default:                          __quex_assert(false);
    }


    __quex_assert_no_passage();
_298:
    /* (RELOAD_FORWARD from 991)  */
    target_state_index = 292; target_state_else_index = 38;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _296;

    goto _308;


    __quex_assert_no_passage();
_262:
    /* (RELOAD_BACKWARD from 976)  */
    target_state_index = 261; target_state_else_index = 236;

_310:
if( me->buffer._read_p != (me->buffer._memory._front) ) goto _236;



    __quex_debug3("RELOAD_BACKWARD: success->%i; failure->%i", 
                  (int)target_state_index, (int)target_state_else_index);
    __quex_assert(input == QUEX_Simple_SETTING_BUFFER_LEXATOM_BUFFER_BORDER);

    __quex_debug_reload_before();                 
    /* Callbacks: 'on_buffer_before_change()' and 'on_buffer_overflow()'
     * are called during load process upon occurrence.                        */
    load_result = Simple_Buffer_load_backward(&me->buffer);
    __quex_debug_reload_after(load_result);

    switch( load_result ) {
    case E_LoadResult_DONE:           { target_state_index = target_state_index; goto QUEX_LABEL_STATE_ROUTER; }      
    case E_LoadResult_NO_MORE_DATA:   { target_state_index = target_state_else_index; goto QUEX_LABEL_STATE_ROUTER; } 
    case E_LoadResult_ENCODING_ERROR: goto _34;
    case E_LoadResult_FAILURE:        Simple_MF_error_code_set_if_first(me, E_Error_OnLoadFailure); FLUSH; 
    default:                          __quex_assert(false);
    }


    __quex_assert_no_passage();
_238:
    /* (RELOAD_BACKWARD from 964)  */
    target_state_index = 237; target_state_else_index = 236;

    goto _310;


    __quex_assert_no_passage();
_240:
    /* (RELOAD_BACKWARD from 965)  */
    target_state_index = 239; target_state_else_index = 236;

    goto _310;


    __quex_assert_no_passage();
_242:
    /* (RELOAD_BACKWARD from 966)  */
    target_state_index = 241; target_state_else_index = 236;

    goto _310;


    __quex_assert_no_passage();
_244:
    /* (RELOAD_BACKWARD from 967)  */
    target_state_index = 243; target_state_else_index = 236;

    goto _310;


    __quex_assert_no_passage();
_246:
    /* (RELOAD_BACKWARD from 968)  */
    target_state_index = 245; target_state_else_index = 236;

    goto _310;


    __quex_assert_no_passage();
_248:
    /* (RELOAD_BACKWARD from 969)  */
    target_state_index = 247; target_state_else_index = 236;

    goto _310;


    __quex_assert_no_passage();
_250:
    /* (RELOAD_BACKWARD from 970)  */
    target_state_index = 249; target_state_else_index = 236;

    goto _310;


    __quex_assert_no_passage();
_252:
    /* (RELOAD_BACKWARD from 971)  */
    target_state_index = 251; target_state_else_index = 236;

    goto _310;


    __quex_assert_no_passage();
_254:
    /* (RELOAD_BACKWARD from 972)  */
    target_state_index = 253; target_state_else_index = 236;

    goto _310;


    __quex_assert_no_passage();
_256:
    /* (RELOAD_BACKWARD from 973)  */
    target_state_index = 255; target_state_else_index = 236;

    goto _310;


    __quex_assert_no_passage();
_258:
    /* (RELOAD_BACKWARD from 974)  */
    target_state_index = 257; target_state_else_index = 236;

    goto _310;


    __quex_assert_no_passage();
_260:
    /* (RELOAD_BACKWARD from 975)  */
    target_state_index = 259; target_state_else_index = 236;

    goto _310;

_311:
/* FLUSH: return after executing 'on_after_match' code. */
    return;


_312:
/* CONTINUE -- after executing 'on_after_match' code. */

_313:
/* CONTINUE -- without executing 'on_after_match' (e.g. on FAILURE). */


    /* Mode change = another function takes over the analysis.
     * => After mode change the analyzer function needs to be quit!
     * ASSERT: 'CONTINUE' after mode change is not allowed.                   */
    __quex_assert(   me->DEBUG_analyzer_function_at_entry 
                  == me->current_analyzer_function);


    if( Simple_TokenQueue_is_full(&self._token_queue) ) {
        return;
    }

    pre_context_73_fulfilled_f = 0;

goto _314;

    __quex_assert_no_passage();

    /* Following labels are referenced in macros. It cannot be detected
     * whether the macros are applied in user code or not. To avoid compiler.
     * warnings of unused labels, they are referenced in unreachable code.   */
    goto _311; /* in FLUSH                 */
    goto _312; /* in CONTINUE              */
    goto _313; /* in CONTINUE and skippers */

    goto _315; /* in QUEX_GOTO_STATE       */


    /* Prevent compiler warning 'unused variable'.                           */
    (void)Simple_LexemeNull;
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
#   undef PRE_X
#   undef PRE_X_PC
#   undef PRE_X_DTC
#   undef PRE_LONG_X
#   undef PRE_LONG_X_PC
#   undef PRE_LONG_X_DTC
#   undef self
#   undef QUEX_LABEL_STATE_ROUTER
}
static void
Simple_PRE_LONG_X_PC_counter_on_arbitrary_lexeme(struct Simple_tag* me, Simple_lexatom_t* LexemeBegin, Simple_lexatom_t* LexemeEnd)
{
(void)me; (void)LexemeBegin; (void)LexemeEnd;
Simple_PRE_X_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));
}

#include "Simple/lib/buffer/Buffer"
#include "Simple/lib/token/TokenQueue"

#ifdef    CONTINUE
#   undef CONTINUE
#endif
#define   CONTINUE do { goto _426; } while(0)

#ifdef    FLUSH
#   undef FLUSH
#endif
#define   FLUSH   do { goto _425; } while(0)

void  
Simple_PRE_LONG_X_PC_analyzer_function(struct Simple_tag* me) 
{
    /* NOTE: Different modes correspond to different analyzer functions. The 
     *       analyzer functions are all located inside the main class as static
     *       functions. That means, they are something like 'globals'. They 
     *       receive a pointer to the lexical analyzer, since static members do
     *       not have access to the 'this' pointer.                          */
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Simple_tag*)me))
#   define PRE_X             (&Simple_PRE_X)
#   define PRE_X_PC          (&Simple_PRE_X_PC)
#   define PRE_X_DTC         (&Simple_PRE_X_DTC)
#   define PRE_LONG_X        (&Simple_PRE_LONG_X)
#   define PRE_LONG_X_PC     (&Simple_PRE_LONG_X_PC)
#   define PRE_LONG_X_DTC    (&Simple_PRE_LONG_X_DTC)
/*  'QUEX_GOTO_STATE' requires 'QUEX_LABEL_STATE_ROUTER' */
#   define QUEX_LABEL_STATE_ROUTER _429

    /* Lexeme setup: 
     *
     * There is a temporary zero stored at the end of each lexeme, if the action 
     * references to the 'Lexeme'. 'LexemeNull' provides a reference to an empty
     * zero terminated string.                                                    */
#if defined(QUEX_OPTION_ASSERTS)
#   define Lexeme       Simple_access_Lexeme((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeBegin  Simple_access_LexemeBegin((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeL      Simple_access_LexemeL((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeEnd    Simple_access_LexemeEnd((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#else
#   define Lexeme       (me->buffer._lexeme_start_p)
#   define LexemeBegin  Lexeme
#   define LexemeL      ((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))
#   define LexemeEnd    me->buffer._read_p
#endif

#define LexemeNull      (&Simple_LexemeNull)
#define LineNEnd   me->counter._line_number_at_end
#define LineN      me->counter._line_number_at_begin
#define ColumnNEnd me->counter._column_number_at_end
#define ColumnN    me->counter._column_number_at_begin
    Simple_lexatom_t    input                       = (Simple_lexatom_t)(0x00);
    int                  pre_context_101_fulfilled_f = 0;
    Simple_lexatom_t**  position                    = 0x0;
    const size_t         PositionRegisterN           = (size_t)0;
    Simple_goto_label_t target_state_else_index     = (Simple_goto_label_t)-1;
    Simple_goto_label_t target_state_index          = (Simple_goto_label_t)-1;
    E_LoadResult         load_result                 = E_LoadResult_VOID;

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
_428:
    me->buffer._lexeme_start_p = me->buffer._read_p;
    QUEX_Simple_LEXEME_TERMINATING_ZERO_UNDO(&me->buffer);

    /* (1040 from BEFORE_ENTRY)  */
    --(me->buffer._read_p);

_359:
    input = *(me->buffer._read_p);


    __quex_debug_init_state("%s:Pre-Context:%s", 1040);
if     ( input == 0x6B )  goto _330;
else if( input == 0x0 )   goto _357;
else                      goto _331;


    __quex_assert_no_passage();
_356:
    /* (1040 from RELOAD_BACKWARD)  */
    goto _359;


    __quex_assert_no_passage();
_331:
    /* (DROP_OUT from 1027) (DROP_OUT from 1028) (DROP_OUT from 1029) (DROP_OUT from 1030) (DROP_OUT from 1031) (DROP_OUT from 1032) (DROP_OUT from 1033) (DROP_OUT from 1034) (DROP_OUT from 1035) (DROP_OUT from 1036) (DROP_OUT from 1037) (DROP_OUT from 1038) (DROP_OUT from 1039) (DROP_OUT from 1040)  */

goto _317;

    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_318:
    /* (1027 from 1028)  */
    pre_context_101_fulfilled_f = 1;
    __quex_debug("pre_context_101_fulfilled_f = true\n");

    --(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(1027);
goto _331;


    __quex_assert_no_passage();
_332:
    /* (1028 from RELOAD_BACKWARD)  */
_364:
    input = *(me->buffer._read_p);


    __quex_debug_state(1028);
if     ( input == 0x6C )  goto _318;
else if( input == 0x0 )   goto _333;
else                      goto _331;


    __quex_assert_no_passage();
_319:
    /* (1028 from 1029)  */
    --(me->buffer._read_p);

    goto _364;


    __quex_assert_no_passage();
_334:
    /* (1029 from RELOAD_BACKWARD)  */
_366:
    input = *(me->buffer._read_p);


    __quex_debug_state(1029);
if     ( input == 0x6F )  goto _319;
else if( input == 0x0 )   goto _335;
else                      goto _331;


    __quex_assert_no_passage();
_320:
    /* (1029 from 1030)  */
    --(me->buffer._read_p);

    goto _366;


    __quex_assert_no_passage();
_336:
    /* (1030 from RELOAD_BACKWARD)  */
_368:
    input = *(me->buffer._read_p);


    __quex_debug_state(1030);
if     ( input == 0x6E )  goto _320;
else if( input == 0x0 )   goto _337;
else                      goto _331;


    __quex_assert_no_passage();
_321:
    /* (1030 from 1031)  */
    --(me->buffer._read_p);

    goto _368;


    __quex_assert_no_passage();
_338:
    /* (1031 from RELOAD_BACKWARD)  */
_370:
    input = *(me->buffer._read_p);


    __quex_debug_state(1031);
if     ( input == 0x67 )  goto _321;
else if( input == 0x0 )   goto _339;
else                      goto _331;


    __quex_assert_no_passage();
_322:
    /* (1031 from 1032)  */
    --(me->buffer._read_p);

    goto _370;


    __quex_assert_no_passage();
_340:
    /* (1032 from RELOAD_BACKWARD)  */
_372:
    input = *(me->buffer._read_p);


    __quex_debug_state(1032);
if     ( input == 0x2D )  goto _322;
else if( input == 0x0 )   goto _341;
else                      goto _331;


    __quex_assert_no_passage();
_323:
    /* (1032 from 1033)  */
    --(me->buffer._read_p);

    goto _372;


    __quex_assert_no_passage();
_342:
    /* (1033 from RELOAD_BACKWARD)  */
_374:
    input = *(me->buffer._read_p);


    __quex_debug_state(1033);
if     ( input == 0x77 )  goto _323;
else if( input == 0x0 )   goto _343;
else                      goto _331;


    __quex_assert_no_passage();
_324:
    /* (1033 from 1034)  */
    --(me->buffer._read_p);

    goto _374;


    __quex_assert_no_passage();
_344:
    /* (1034 from RELOAD_BACKWARD)  */
_376:
    input = *(me->buffer._read_p);


    __quex_debug_state(1034);
if     ( input == 0x61 )  goto _324;
else if( input == 0x0 )   goto _345;
else                      goto _331;


    __quex_assert_no_passage();
_325:
    /* (1034 from 1035)  */
    --(me->buffer._read_p);

    goto _376;


    __quex_assert_no_passage();
_346:
    /* (1035 from RELOAD_BACKWARD)  */
_378:
    input = *(me->buffer._read_p);


    __quex_debug_state(1035);
if     ( input == 0x79 )  goto _325;
else if( input == 0x0 )   goto _347;
else                      goto _331;


    __quex_assert_no_passage();
_326:
    /* (1035 from 1036)  */
    --(me->buffer._read_p);

    goto _378;


    __quex_assert_no_passage();
_348:
    /* (1036 from RELOAD_BACKWARD)  */
_380:
    input = *(me->buffer._read_p);


    __quex_debug_state(1036);
if     ( input == 0x2D )  goto _326;
else if( input == 0x0 )   goto _349;
else                      goto _331;


    __quex_assert_no_passage();
_327:
    /* (1036 from 1037)  */
    --(me->buffer._read_p);

    goto _380;


    __quex_assert_no_passage();
_350:
    /* (1037 from RELOAD_BACKWARD)  */
_382:
    input = *(me->buffer._read_p);


    __quex_debug_state(1037);
if     ( input == 0x62 )  goto _327;
else if( input == 0x0 )   goto _351;
else                      goto _331;


    __quex_assert_no_passage();
_328:
    /* (1037 from 1038)  */
    --(me->buffer._read_p);

    goto _382;


    __quex_assert_no_passage();
_352:
    /* (1038 from RELOAD_BACKWARD)  */
_384:
    input = *(me->buffer._read_p);


    __quex_debug_state(1038);
if     ( input == 0x61 )  goto _328;
else if( input == 0x0 )   goto _353;
else                      goto _331;


    __quex_assert_no_passage();
_329:
    /* (1038 from 1039)  */
    --(me->buffer._read_p);

    goto _384;


    __quex_assert_no_passage();
_354:
    /* (1039 from RELOAD_BACKWARD)  */
_386:
    input = *(me->buffer._read_p);


    __quex_debug_state(1039);
if     ( input == 0x63 )  goto _329;
else if( input == 0x0 )   goto _355;
else                      goto _331;


    __quex_assert_no_passage();
_330:
    /* (1039 from 1040)  */
    --(me->buffer._read_p);

    goto _386;
_317:
if( (me->buffer._backup_lexatom_index_of_lexeme_start_p) != ((QUEX_TYPE_STREAM_POSITION)-1) ) {

if( false == Simple_Buffer_seek(&me->buffer, (me->buffer._backup_lexatom_index_of_lexeme_start_p)) ) {

self.error_code_set_if_first(&self, E_Error_File_SeekFailed);

FLUSH;
}
me->buffer._lexeme_start_p = me->buffer._read_p;
(me->buffer._backup_lexatom_index_of_lexeme_start_p) = ((QUEX_TYPE_STREAM_POSITION)-1);
} else {
me->buffer._read_p = me->buffer._lexeme_start_p;
}
_387:
    /* (1057 from BEFORE_ENTRY) (1057 from RELOAD_FORWARD)  */

    input = *(me->buffer._read_p);


    __quex_debug_init_state("PRE_LONG_X_PC:Core", 1057);
switch( input ) {
case 0x0: goto _399;
case 0x2D: 
case 0x61: case 0x62: case 0x63: 
case 0x67: 
case 0x6B: case 0x6C: 
case 0x6E: case 0x6F: 
case 0x77: goto _389;
case 0x78: goto _390;
case 0x79: goto _391;
default: goto _395;
}


    __quex_assert_no_passage();
_396:
    /* (DROP_OUT from 1060)  */
if( pre_context_101_fulfilled_f ) {
    me->buffer._read_p -= 1;
goto _39;
}

_409:
goto _40;
_408:
    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_393:
    /* (DROP_OUT from 1053) (DROP_OUT from 1058) (DROP_OUT from 1059)  */
    goto _409;


    __quex_assert_no_passage();
_394:
    /* (DROP_OUT from 1055)  */
goto _41;


    __quex_assert_no_passage();
_395:
    /* (DROP_OUT from 1057)  */
    me->buffer._read_p = me->buffer._lexeme_start_p + 1;
goto _43;
    goto _408;


    __quex_assert_no_passage();
_390:
    /* (1058 from 1057) (1058 from 1058)  */

    ++(me->buffer._read_p);

_412:
    input = *(me->buffer._read_p);


    __quex_debug_state(1058);
switch( input ) {
case 0x0: goto _401;
case 0x78: goto _390;
case 0x79: goto _392;
default: goto _393;
}


    __quex_assert_no_passage();
_400:
    /* (1058 from RELOAD_FORWARD)  */
    goto _412;


    __quex_assert_no_passage();
_402:
    /* (1059 from RELOAD_FORWARD)  */
_414:
    input = *(me->buffer._read_p);


    __quex_debug_state(1059);
if     ( input >= 0x7A )  goto _393;
else if( input >= 0x78 )  goto _388;
else if( input >= 0x1 )   goto _393;
else                      goto _403;


    __quex_assert_no_passage();
_391:
    /* (1059 from 1057)  */
    ++(me->buffer._read_p);

    goto _414;


    __quex_assert_no_passage();
_404:
    /* (1060 from RELOAD_FORWARD)  */
_416:
    input = *(me->buffer._read_p);


    __quex_debug_state(1060);
if     ( input >= 0x7A )  goto _396;
else if( input >= 0x78 )  goto _388;
else if( input >= 0x1 )   goto _396;
else                      goto _405;


    __quex_assert_no_passage();
_392:
    /* (1060 from 1058)  */
    ++(me->buffer._read_p);

    goto _416;


    __quex_assert_no_passage();
_388:
    /* (1053 from 1059) (1053 from 1060) (1053 from 1053)  */

    ++(me->buffer._read_p);

_419:
    input = *(me->buffer._read_p);


    __quex_debug_state(1053);
if     ( input >= 0x7A )  goto _393;
else if( input >= 0x78 )  goto _388;
else if( input >= 0x1 )   goto _393;
else                      goto _398;


    __quex_assert_no_passage();
_397:
    /* (1053 from RELOAD_FORWARD)  */
    goto _419;


    __quex_assert_no_passage();
_389:
    /* (1055 from 1057)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(1055);
goto _394;

    /* (*) Terminal states _______________________________________________________
     *
     * States that implement actions of the 'winner patterns.                     */
_39:
    __quex_debug("* TERMINAL long-way-back/x+/y\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))); __quex_debug_counter();

{

#   line 51 "challenge-with-tiny-buffer-sizes.qx"
self.send_text(&self, QUEX_TKN_LONG_WAY_BACK_XP, me->buffer._lexeme_start_p, me->buffer._read_p);
return;

#   line 4647 "Simple/Simple.c"

}
FLUSH;
_40:
    __quex_debug("* TERMINAL [xy]+\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))); __quex_debug_counter();

{

#   line 52 "challenge-with-tiny-buffer-sizes.qx"
self.send_text(&self, QUEX_TKN_XYP, me->buffer._lexeme_start_p, me->buffer._read_p);
return;

#   line 4663 "Simple/Simple.c"

}
FLUSH;
_41:
    __quex_debug("* TERMINAL [longwayback\\-]\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();

{

#   line 53 "challenge-with-tiny-buffer-sizes.qx"
self.send_text(&self, QUEX_TKN_LETTER, me->buffer._lexeme_start_p, me->buffer._read_p);
return;

#   line 4679 "Simple/Simple.c"

}
FLUSH;
_42:
    __quex_debug("* TERMINAL BAD_LEXATOM\n");
Simple_PRE_LONG_X_PC_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

{
#define BadLexatom ((me->buffer._read_p > me->buffer._memory._front && me->buffer._read_p <= me->buffer.input.end_p) ? (me->buffer._read_p[-1]) : (Simple_lexatom_t)-1)
self.error_code_set_if_first(&self, E_Error_OnBadLexatom);
self.send(&self, QUEX_TKN_TERMINATION);
return;
#undef BadLexatom

}
    /* Bad lexatom detection FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_46:
    __quex_debug("* TERMINAL END_OF_STREAM\n");
Simple_PRE_LONG_X_PC_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

{

#   line 23 "challenge-with-tiny-buffer-sizes.qx"
self.send_text(&self, QUEX_TKN_TERMINATION, LexemeNull, LexemeNull);
return;

#   line 4709 "Simple/Simple.c"

}
    /* End of Stream FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_44:
    __quex_debug("* TERMINAL LOAD_FAILURE\n");
Simple_PRE_LONG_X_PC_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

{
self.error_code_set_if_first(&self, E_Error_OnLoadFailure);
self.send(&self, QUEX_TKN_TERMINATION);
return;

}
    /* Load failure FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_43:
    __quex_debug("* TERMINAL FAILURE\n");
Simple_PRE_LONG_X_PC_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

{
self.error_code_set_if_first(&self, E_Error_OnFailure);
self.send(&self, QUEX_TKN_TERMINATION);
return;

}
return;
_45:
    __quex_debug("* TERMINAL SKIP_RANGE_OPEN\n");
Simple_PRE_LONG_X_PC_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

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
    goto _39;
    goto _40;
    goto _41;
    goto _42;
    goto _46;
    goto _44;
    goto _43;
    goto _45;
}
    __quex_assert_no_passage();
    goto _429; /* prevent unused label */
_429:
switch( target_state_index ) {
case 46: {
goto _46;}
case 331: {
goto _331;}
case 332: {
goto _332;}
case 334: {
goto _334;}
case 336: {
goto _336;}
case 338: {
goto _338;}
case 340: {
goto _340;}
case 342: {
goto _342;}
case 344: {
goto _344;}
case 346: {
goto _346;}
case 348: {
goto _348;}
case 350: {
goto _350;}
case 352: {
goto _352;}
case 354: {
goto _354;}
case 356: {
goto _356;}
case 387: {
goto _387;}
case 393: {
goto _393;}
case 396: {
goto _396;}
case 397: {
goto _397;}
case 400: {
goto _400;}
case 402: {
goto _402;}
case 404: {
goto _404;}
default: {
goto _404;}
}


    __quex_assert_no_passage();
_403:
    /* (RELOAD_FORWARD from 1059)  */
    target_state_index = 402; target_state_else_index = 393;

_422:
if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _393;

_421:

    __quex_debug3("RELOAD_FORWARD: success->%i; failure->%i", 
                  (int)target_state_index, (int)target_state_else_index);
    __quex_assert(*(me->buffer._read_p) == QUEX_Simple_SETTING_BUFFER_LEXATOM_BUFFER_BORDER);
    
    __quex_debug_reload_before();                 
    /* Callbacks: 'on_buffer_before_change()' and 'on_buffer_overflow()'
     * are called during load process upon occurrence.                        */
    load_result = Simple_Buffer_load_forward(&me->buffer, (Simple_lexatom_t**)position, PositionRegisterN);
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
    case E_LoadResult_ENCODING_ERROR: goto _42;
    case E_LoadResult_OVERFLOW:       Simple_MF_error_code_set_if_first(me, E_Error_Buffer_Overflow_LexemeTooLong); FLUSH;
    default:                          __quex_assert(false);
    }


    __quex_assert_no_passage();
_398:
    /* (RELOAD_FORWARD from 1053)  */
    target_state_index = 397; target_state_else_index = 393;

    goto _422;


    __quex_assert_no_passage();
_401:
    /* (RELOAD_FORWARD from 1058)  */
    target_state_index = 400; target_state_else_index = 393;

    goto _422;


    __quex_assert_no_passage();
_399:
    /* (RELOAD_FORWARD from 1057)  */
    target_state_index = 387; target_state_else_index = 46;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _395;

    goto _421;


    __quex_assert_no_passage();
_405:
    /* (RELOAD_FORWARD from 1060)  */
    target_state_index = 404; target_state_else_index = 396;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _396;

    goto _421;


    __quex_assert_no_passage();
_357:
    /* (RELOAD_BACKWARD from 1040)  */
    target_state_index = 356; target_state_else_index = 331;

_424:
if( me->buffer._read_p != (me->buffer._memory._front) ) goto _331;



    __quex_debug3("RELOAD_BACKWARD: success->%i; failure->%i", 
                  (int)target_state_index, (int)target_state_else_index);
    __quex_assert(input == QUEX_Simple_SETTING_BUFFER_LEXATOM_BUFFER_BORDER);

    __quex_debug_reload_before();                 
    /* Callbacks: 'on_buffer_before_change()' and 'on_buffer_overflow()'
     * are called during load process upon occurrence.                        */
    load_result = Simple_Buffer_load_backward(&me->buffer);
    __quex_debug_reload_after(load_result);

    switch( load_result ) {
    case E_LoadResult_DONE:           { target_state_index = target_state_index; goto QUEX_LABEL_STATE_ROUTER; }      
    case E_LoadResult_NO_MORE_DATA:   { target_state_index = target_state_else_index; goto QUEX_LABEL_STATE_ROUTER; } 
    case E_LoadResult_ENCODING_ERROR: goto _42;
    case E_LoadResult_FAILURE:        Simple_MF_error_code_set_if_first(me, E_Error_OnLoadFailure); FLUSH; 
    default:                          __quex_assert(false);
    }


    __quex_assert_no_passage();
_333:
    /* (RELOAD_BACKWARD from 1028)  */
    target_state_index = 332; target_state_else_index = 331;

    goto _424;


    __quex_assert_no_passage();
_335:
    /* (RELOAD_BACKWARD from 1029)  */
    target_state_index = 334; target_state_else_index = 331;

    goto _424;


    __quex_assert_no_passage();
_337:
    /* (RELOAD_BACKWARD from 1030)  */
    target_state_index = 336; target_state_else_index = 331;

    goto _424;


    __quex_assert_no_passage();
_339:
    /* (RELOAD_BACKWARD from 1031)  */
    target_state_index = 338; target_state_else_index = 331;

    goto _424;


    __quex_assert_no_passage();
_341:
    /* (RELOAD_BACKWARD from 1032)  */
    target_state_index = 340; target_state_else_index = 331;

    goto _424;


    __quex_assert_no_passage();
_343:
    /* (RELOAD_BACKWARD from 1033)  */
    target_state_index = 342; target_state_else_index = 331;

    goto _424;


    __quex_assert_no_passage();
_345:
    /* (RELOAD_BACKWARD from 1034)  */
    target_state_index = 344; target_state_else_index = 331;

    goto _424;


    __quex_assert_no_passage();
_347:
    /* (RELOAD_BACKWARD from 1035)  */
    target_state_index = 346; target_state_else_index = 331;

    goto _424;


    __quex_assert_no_passage();
_349:
    /* (RELOAD_BACKWARD from 1036)  */
    target_state_index = 348; target_state_else_index = 331;

    goto _424;


    __quex_assert_no_passage();
_351:
    /* (RELOAD_BACKWARD from 1037)  */
    target_state_index = 350; target_state_else_index = 331;

    goto _424;


    __quex_assert_no_passage();
_353:
    /* (RELOAD_BACKWARD from 1038)  */
    target_state_index = 352; target_state_else_index = 331;

    goto _424;


    __quex_assert_no_passage();
_355:
    /* (RELOAD_BACKWARD from 1039)  */
    target_state_index = 354; target_state_else_index = 331;

    goto _424;

_425:
/* FLUSH: return after executing 'on_after_match' code. */
    return;


_426:
/* CONTINUE -- after executing 'on_after_match' code. */

_427:
/* CONTINUE -- without executing 'on_after_match' (e.g. on FAILURE). */


    /* Mode change = another function takes over the analysis.
     * => After mode change the analyzer function needs to be quit!
     * ASSERT: 'CONTINUE' after mode change is not allowed.                   */
    __quex_assert(   me->DEBUG_analyzer_function_at_entry 
                  == me->current_analyzer_function);


    if( Simple_TokenQueue_is_full(&self._token_queue) ) {
        return;
    }

    pre_context_101_fulfilled_f = 0;

goto _428;

    __quex_assert_no_passage();

    /* Following labels are referenced in macros. It cannot be detected
     * whether the macros are applied in user code or not. To avoid compiler.
     * warnings of unused labels, they are referenced in unreachable code.   */
    goto _425; /* in FLUSH                 */
    goto _426; /* in CONTINUE              */
    goto _427; /* in CONTINUE and skippers */

    goto _429; /* in QUEX_GOTO_STATE       */


    /* Prevent compiler warning 'unused variable'.                           */
    (void)Simple_LexemeNull;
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
#   undef PRE_X
#   undef PRE_X_PC
#   undef PRE_X_DTC
#   undef PRE_LONG_X
#   undef PRE_LONG_X_PC
#   undef PRE_LONG_X_DTC
#   undef self
#   undef QUEX_LABEL_STATE_ROUTER
}
static void
Simple_PRE_LONG_X_DTC_counter_on_arbitrary_lexeme(struct Simple_tag* me, Simple_lexatom_t* LexemeBegin, Simple_lexatom_t* LexemeEnd)
{
(void)me; (void)LexemeBegin; (void)LexemeEnd;
Simple_PRE_X_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));
}

#include "Simple/lib/buffer/Buffer"
#include "Simple/lib/token/TokenQueue"

#ifdef    CONTINUE
#   undef CONTINUE
#endif
#define   CONTINUE do { goto _534; } while(0)

#ifdef    FLUSH
#   undef FLUSH
#endif
#define   FLUSH   do { goto _533; } while(0)

void  
Simple_PRE_LONG_X_DTC_analyzer_function(struct Simple_tag* me) 
{
    /* NOTE: Different modes correspond to different analyzer functions. The 
     *       analyzer functions are all located inside the main class as static
     *       functions. That means, they are something like 'globals'. They 
     *       receive a pointer to the lexical analyzer, since static members do
     *       not have access to the 'this' pointer.                          */
#   ifdef     self
#       undef self
#   endif
#   define self (*((struct Simple_tag*)me))
#   define PRE_X             (&Simple_PRE_X)
#   define PRE_X_PC          (&Simple_PRE_X_PC)
#   define PRE_X_DTC         (&Simple_PRE_X_DTC)
#   define PRE_LONG_X        (&Simple_PRE_LONG_X)
#   define PRE_LONG_X_PC     (&Simple_PRE_LONG_X_PC)
#   define PRE_LONG_X_DTC    (&Simple_PRE_LONG_X_DTC)
/*  'QUEX_GOTO_STATE' requires 'QUEX_LABEL_STATE_ROUTER' */
#   define QUEX_LABEL_STATE_ROUTER _537

    /* Lexeme setup: 
     *
     * There is a temporary zero stored at the end of each lexeme, if the action 
     * references to the 'Lexeme'. 'LexemeNull' provides a reference to an empty
     * zero terminated string.                                                    */
#if defined(QUEX_OPTION_ASSERTS)
#   define Lexeme       Simple_access_Lexeme((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeBegin  Simple_access_LexemeBegin((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeL      Simple_access_LexemeL((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#   define LexemeEnd    Simple_access_LexemeEnd((const char*)__FILE__, (size_t)__LINE__, &me->buffer)
#else
#   define Lexeme       (me->buffer._lexeme_start_p)
#   define LexemeBegin  Lexeme
#   define LexemeL      ((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))
#   define LexemeEnd    me->buffer._read_p
#endif

#define LexemeNull      (&Simple_LexemeNull)
#define LineNEnd   me->counter._line_number_at_end
#define LineN      me->counter._line_number_at_begin
#define ColumnNEnd me->counter._column_number_at_end
#define ColumnN    me->counter._column_number_at_begin
    Simple_lexatom_t    input                       = (Simple_lexatom_t)(0x00);
    int                  pre_context_131_fulfilled_f = 0;
    Simple_lexatom_t**  position                    = 0x0;
    const size_t         PositionRegisterN           = (size_t)0;
    Simple_goto_label_t target_state_else_index     = (Simple_goto_label_t)-1;
    Simple_goto_label_t target_state_index          = (Simple_goto_label_t)-1;
    E_LoadResult         load_result                 = E_LoadResult_VOID;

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
_536:
    me->buffer._lexeme_start_p = me->buffer._read_p;
    QUEX_Simple_LEXEME_TERMINATING_ZERO_UNDO(&me->buffer);

    /* (1108 from BEFORE_ENTRY)  */
    --(me->buffer._read_p);

_473:
    input = *(me->buffer._read_p);


    __quex_debug_init_state("%s:Pre-Context:%s", 1108);
if     ( input == 0x6B )  goto _444;
else if( input == 0x0 )   goto _471;
else                      goto _445;


    __quex_assert_no_passage();
_470:
    /* (1108 from RELOAD_BACKWARD)  */
    goto _473;


    __quex_assert_no_passage();
_445:
    /* (DROP_OUT from 1095) (DROP_OUT from 1096) (DROP_OUT from 1097) (DROP_OUT from 1098) (DROP_OUT from 1099) (DROP_OUT from 1100) (DROP_OUT from 1101) (DROP_OUT from 1102) (DROP_OUT from 1103) (DROP_OUT from 1104) (DROP_OUT from 1105) (DROP_OUT from 1106) (DROP_OUT from 1107) (DROP_OUT from 1108)  */

goto _431;

    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_432:
    /* (1095 from 1096)  */
    pre_context_131_fulfilled_f = 1;
    __quex_debug("pre_context_131_fulfilled_f = true\n");

    --(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(1095);
goto _445;


    __quex_assert_no_passage();
_446:
    /* (1096 from RELOAD_BACKWARD)  */
_478:
    input = *(me->buffer._read_p);


    __quex_debug_state(1096);
if     ( input == 0x6C )  goto _432;
else if( input == 0x0 )   goto _447;
else                      goto _445;


    __quex_assert_no_passage();
_433:
    /* (1096 from 1097)  */
    --(me->buffer._read_p);

    goto _478;


    __quex_assert_no_passage();
_448:
    /* (1097 from RELOAD_BACKWARD)  */
_480:
    input = *(me->buffer._read_p);


    __quex_debug_state(1097);
if     ( input == 0x6F )  goto _433;
else if( input == 0x0 )   goto _449;
else                      goto _445;


    __quex_assert_no_passage();
_434:
    /* (1097 from 1098)  */
    --(me->buffer._read_p);

    goto _480;


    __quex_assert_no_passage();
_450:
    /* (1098 from RELOAD_BACKWARD)  */
_482:
    input = *(me->buffer._read_p);


    __quex_debug_state(1098);
if     ( input == 0x6E )  goto _434;
else if( input == 0x0 )   goto _451;
else                      goto _445;


    __quex_assert_no_passage();
_435:
    /* (1098 from 1099)  */
    --(me->buffer._read_p);

    goto _482;


    __quex_assert_no_passage();
_452:
    /* (1099 from RELOAD_BACKWARD)  */
_484:
    input = *(me->buffer._read_p);


    __quex_debug_state(1099);
if     ( input == 0x67 )  goto _435;
else if( input == 0x0 )   goto _453;
else                      goto _445;


    __quex_assert_no_passage();
_436:
    /* (1099 from 1100)  */
    --(me->buffer._read_p);

    goto _484;


    __quex_assert_no_passage();
_454:
    /* (1100 from RELOAD_BACKWARD)  */
_486:
    input = *(me->buffer._read_p);


    __quex_debug_state(1100);
if     ( input == 0x2D )  goto _436;
else if( input == 0x0 )   goto _455;
else                      goto _445;


    __quex_assert_no_passage();
_437:
    /* (1100 from 1101)  */
    --(me->buffer._read_p);

    goto _486;


    __quex_assert_no_passage();
_456:
    /* (1101 from RELOAD_BACKWARD)  */
_488:
    input = *(me->buffer._read_p);


    __quex_debug_state(1101);
if     ( input == 0x77 )  goto _437;
else if( input == 0x0 )   goto _457;
else                      goto _445;


    __quex_assert_no_passage();
_438:
    /* (1101 from 1102)  */
    --(me->buffer._read_p);

    goto _488;


    __quex_assert_no_passage();
_458:
    /* (1102 from RELOAD_BACKWARD)  */
_490:
    input = *(me->buffer._read_p);


    __quex_debug_state(1102);
if     ( input == 0x61 )  goto _438;
else if( input == 0x0 )   goto _459;
else                      goto _445;


    __quex_assert_no_passage();
_439:
    /* (1102 from 1103)  */
    --(me->buffer._read_p);

    goto _490;


    __quex_assert_no_passage();
_460:
    /* (1103 from RELOAD_BACKWARD)  */
_492:
    input = *(me->buffer._read_p);


    __quex_debug_state(1103);
if     ( input == 0x79 )  goto _439;
else if( input == 0x0 )   goto _461;
else                      goto _445;


    __quex_assert_no_passage();
_440:
    /* (1103 from 1104)  */
    --(me->buffer._read_p);

    goto _492;


    __quex_assert_no_passage();
_462:
    /* (1104 from RELOAD_BACKWARD)  */
_494:
    input = *(me->buffer._read_p);


    __quex_debug_state(1104);
if     ( input == 0x2D )  goto _440;
else if( input == 0x0 )   goto _463;
else                      goto _445;


    __quex_assert_no_passage();
_441:
    /* (1104 from 1105)  */
    --(me->buffer._read_p);

    goto _494;


    __quex_assert_no_passage();
_464:
    /* (1105 from RELOAD_BACKWARD)  */
_496:
    input = *(me->buffer._read_p);


    __quex_debug_state(1105);
if     ( input == 0x62 )  goto _441;
else if( input == 0x0 )   goto _465;
else                      goto _445;


    __quex_assert_no_passage();
_442:
    /* (1105 from 1106)  */
    --(me->buffer._read_p);

    goto _496;


    __quex_assert_no_passage();
_466:
    /* (1106 from RELOAD_BACKWARD)  */
_498:
    input = *(me->buffer._read_p);


    __quex_debug_state(1106);
if     ( input == 0x61 )  goto _442;
else if( input == 0x0 )   goto _467;
else                      goto _445;


    __quex_assert_no_passage();
_443:
    /* (1106 from 1107)  */
    --(me->buffer._read_p);

    goto _498;


    __quex_assert_no_passage();
_468:
    /* (1107 from RELOAD_BACKWARD)  */
_500:
    input = *(me->buffer._read_p);


    __quex_debug_state(1107);
if     ( input == 0x63 )  goto _443;
else if( input == 0x0 )   goto _469;
else                      goto _445;


    __quex_assert_no_passage();
_444:
    /* (1107 from 1108)  */
    --(me->buffer._read_p);

    goto _500;
_431:
if( (me->buffer._backup_lexatom_index_of_lexeme_start_p) != ((QUEX_TYPE_STREAM_POSITION)-1) ) {

if( false == Simple_Buffer_seek(&me->buffer, (me->buffer._backup_lexatom_index_of_lexeme_start_p)) ) {

self.error_code_set_if_first(&self, E_Error_File_SeekFailed);

FLUSH;
}
me->buffer._lexeme_start_p = me->buffer._read_p;
(me->buffer._backup_lexatom_index_of_lexeme_start_p) = ((QUEX_TYPE_STREAM_POSITION)-1);
} else {
me->buffer._read_p = me->buffer._lexeme_start_p;
}
_507:
    /* (1134 from BEFORE_ENTRY) (1134 from RELOAD_FORWARD)  */

    input = *(me->buffer._read_p);


    __quex_debug_init_state("PRE_LONG_X_DTC:Core", 1134);
switch( input ) {
case 0x0: goto _515;
case 0x2D: 
case 0x61: case 0x62: case 0x63: 
case 0x67: 
case 0x6B: case 0x6C: 
case 0x6E: case 0x6F: 
case 0x77: goto _508;
case 0x78: goto _509;
case 0x79: goto _508;
default: goto _512;
}


    __quex_assert_no_passage();
_514:
    /* (DROP_OUT from 1136)  */
if( pre_context_131_fulfilled_f ) {
goto _49;
}

_523:
goto _50;
_522:
    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_511:
    /* (DROP_OUT from 1132)  */
goto _51;


    __quex_assert_no_passage();
_513:
    /* (DROP_OUT from 1135)  */
    goto _523;


    __quex_assert_no_passage();
_512:
    /* (DROP_OUT from 1134)  */
    me->buffer._read_p = me->buffer._lexeme_start_p + 1;
goto _53;
    goto _522;


    __quex_assert_no_passage();
_510:
    /* (1136 from 1136) (1136 from 1135)  */

    ++(me->buffer._read_p);

_526:
    input = *(me->buffer._read_p);


    __quex_debug_state(1136);
if     ( input == 0x78 )  goto _510;
else if( input == 0x0 )   goto _519;
else                      goto _514;


    __quex_assert_no_passage();
_518:
    /* (1136 from RELOAD_FORWARD)  */
    goto _526;


    __quex_assert_no_passage();
_508:
    /* (1132 from 1134)  */
    ++(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(1132);
goto _511;


    __quex_assert_no_passage();
_516:
    /* (1135 from RELOAD_FORWARD)  */
_529:
    input = *(me->buffer._read_p);


    __quex_debug_state(1135);
if     ( input == 0x78 )  goto _510;
else if( input == 0x0 )   goto _517;
else                      goto _513;


    __quex_assert_no_passage();
_509:
    /* (1135 from 1134)  */
    ++(me->buffer._read_p);

    goto _529;
_47:
    /* (1117 from BEFORE_ENTRY)  */
    --(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_init_state("PRE_LONG_X_DTC:Backward-Input-Position-Detection", 1117);
if( input == 0x78 )  goto _501;
else                 goto _503;


    __quex_assert_no_passage();
_503:
    /* (DROP_OUT from 1117)  */
__quex_assert_no_passage();

    __quex_debug(" Drop-Out Catcher\n");


    __quex_assert_no_passage();
_502:
    /* (DROP_OUT from 1114)  */
__quex_debug("pattern 137: backward input position detected\n");

    ++(me->buffer._read_p);

goto _48;


    __quex_assert_no_passage();
_501:
    /* (1114 from 1117)  */
    --(me->buffer._read_p);

    input = *(me->buffer._read_p);


    __quex_debug_state(1114);
goto _502;

    /* (*) Terminal states _______________________________________________________
     *
     * States that implement actions of the 'winner patterns.                     */
_49:
    __quex_debug("* TERMINAL long-way-back/x+/x\n");
    goto _47;
_48:
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))); __quex_debug_counter();

{

#   line 57 "challenge-with-tiny-buffer-sizes.qx"
self.send_text(&self, QUEX_TKN_LONG_WAY_BACK_XP, me->buffer._lexeme_start_p, me->buffer._read_p);
return;

#   line 5643 "Simple/Simple.c"

}
FLUSH;
_50:
    __quex_debug("* TERMINAL [x]+\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)((size_t)(me->buffer._read_p - me->buffer._lexeme_start_p))); __quex_debug_counter();

{

#   line 58 "challenge-with-tiny-buffer-sizes.qx"
self.send_text(&self, QUEX_TKN_XP, me->buffer._lexeme_start_p, me->buffer._read_p);
return;

#   line 5659 "Simple/Simple.c"

}
FLUSH;
_51:
    __quex_debug("* TERMINAL [longwayback\\-]\n");
    me->counter._column_number_at_begin = me->counter._column_number_at_end;
    me->counter._line_number_at_begin = me->counter._line_number_at_end;
    me->counter._column_number_at_end += ((size_t)1); __quex_debug_counter();

{

#   line 59 "challenge-with-tiny-buffer-sizes.qx"
self.send_text(&self, QUEX_TKN_LETTER, me->buffer._lexeme_start_p, me->buffer._read_p);
return;

#   line 5675 "Simple/Simple.c"

}
FLUSH;
_52:
    __quex_debug("* TERMINAL BAD_LEXATOM\n");
Simple_PRE_LONG_X_DTC_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

{
#define BadLexatom ((me->buffer._read_p > me->buffer._memory._front && me->buffer._read_p <= me->buffer.input.end_p) ? (me->buffer._read_p[-1]) : (Simple_lexatom_t)-1)
self.error_code_set_if_first(&self, E_Error_OnBadLexatom);
self.send(&self, QUEX_TKN_TERMINATION);
return;
#undef BadLexatom

}
    /* Bad lexatom detection FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_56:
    __quex_debug("* TERMINAL END_OF_STREAM\n");
Simple_PRE_LONG_X_DTC_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

{

#   line 23 "challenge-with-tiny-buffer-sizes.qx"
self.send_text(&self, QUEX_TKN_TERMINATION, LexemeNull, LexemeNull);
return;

#   line 5705 "Simple/Simple.c"

}
    /* End of Stream FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_54:
    __quex_debug("* TERMINAL LOAD_FAILURE\n");
Simple_PRE_LONG_X_DTC_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

{
self.error_code_set_if_first(&self, E_Error_OnLoadFailure);
self.send(&self, QUEX_TKN_TERMINATION);
return;

}
    /* Load failure FORCES a return from the lexical analyzer, so that no
     * tokens can be filled after the termination token.
     */
return;
_53:
    __quex_debug("* TERMINAL FAILURE\n");
Simple_PRE_LONG_X_DTC_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

{
self.error_code_set_if_first(&self, E_Error_OnFailure);
self.send(&self, QUEX_TKN_TERMINATION);
return;

}
return;
_55:
    __quex_debug("* TERMINAL SKIP_RANGE_OPEN\n");
Simple_PRE_LONG_X_DTC_counter_on_arbitrary_lexeme((struct Simple_tag*)me, LexemeBegin, (me->buffer._read_p));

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
    goto _49;
    goto _50;
    goto _51;
    goto _52;
    goto _56;
    goto _54;
    goto _53;
    goto _55;
}
    __quex_assert_no_passage();
    goto _537; /* prevent unused label */
_537:
switch( target_state_index ) {
case 56: {
goto _56;}
case 445: {
goto _445;}
case 446: {
goto _446;}
case 448: {
goto _448;}
case 450: {
goto _450;}
case 452: {
goto _452;}
case 454: {
goto _454;}
case 456: {
goto _456;}
case 458: {
goto _458;}
case 460: {
goto _460;}
case 462: {
goto _462;}
case 464: {
goto _464;}
case 466: {
goto _466;}
case 468: {
goto _468;}
case 470: {
goto _470;}
case 507: {
goto _507;}
case 513: {
goto _513;}
case 514: {
goto _514;}
case 516: {
goto _516;}
case 518: {
goto _518;}
default: {
goto _518;}
}


    __quex_assert_no_passage();
_519:
    /* (RELOAD_FORWARD from 1136)  */
    target_state_index = 518; target_state_else_index = 514;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _514;

_530:

    __quex_debug3("RELOAD_FORWARD: success->%i; failure->%i", 
                  (int)target_state_index, (int)target_state_else_index);
    __quex_assert(*(me->buffer._read_p) == QUEX_Simple_SETTING_BUFFER_LEXATOM_BUFFER_BORDER);
    
    __quex_debug_reload_before();                 
    /* Callbacks: 'on_buffer_before_change()' and 'on_buffer_overflow()'
     * are called during load process upon occurrence.                        */
    load_result = Simple_Buffer_load_forward(&me->buffer, (Simple_lexatom_t**)position, PositionRegisterN);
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
    case E_LoadResult_ENCODING_ERROR: goto _52;
    case E_LoadResult_OVERFLOW:       Simple_MF_error_code_set_if_first(me, E_Error_Buffer_Overflow_LexemeTooLong); FLUSH;
    default:                          __quex_assert(false);
    }


    __quex_assert_no_passage();
_515:
    /* (RELOAD_FORWARD from 1134)  */
    target_state_index = 507; target_state_else_index = 56;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _512;

    goto _530;


    __quex_assert_no_passage();
_517:
    /* (RELOAD_FORWARD from 1135)  */
    target_state_index = 516; target_state_else_index = 513;

if( me->buffer._read_p != (me->buffer.input.end_p) ) goto _513;

    goto _530;


    __quex_assert_no_passage();
_471:
    /* (RELOAD_BACKWARD from 1108)  */
    target_state_index = 470; target_state_else_index = 445;

_532:
if( me->buffer._read_p != (me->buffer._memory._front) ) goto _445;



    __quex_debug3("RELOAD_BACKWARD: success->%i; failure->%i", 
                  (int)target_state_index, (int)target_state_else_index);
    __quex_assert(input == QUEX_Simple_SETTING_BUFFER_LEXATOM_BUFFER_BORDER);

    __quex_debug_reload_before();                 
    /* Callbacks: 'on_buffer_before_change()' and 'on_buffer_overflow()'
     * are called during load process upon occurrence.                        */
    load_result = Simple_Buffer_load_backward(&me->buffer);
    __quex_debug_reload_after(load_result);

    switch( load_result ) {
    case E_LoadResult_DONE:           { target_state_index = target_state_index; goto QUEX_LABEL_STATE_ROUTER; }      
    case E_LoadResult_NO_MORE_DATA:   { target_state_index = target_state_else_index; goto QUEX_LABEL_STATE_ROUTER; } 
    case E_LoadResult_ENCODING_ERROR: goto _52;
    case E_LoadResult_FAILURE:        Simple_MF_error_code_set_if_first(me, E_Error_OnLoadFailure); FLUSH; 
    default:                          __quex_assert(false);
    }


    __quex_assert_no_passage();
_447:
    /* (RELOAD_BACKWARD from 1096)  */
    target_state_index = 446; target_state_else_index = 445;

    goto _532;


    __quex_assert_no_passage();
_449:
    /* (RELOAD_BACKWARD from 1097)  */
    target_state_index = 448; target_state_else_index = 445;

    goto _532;


    __quex_assert_no_passage();
_451:
    /* (RELOAD_BACKWARD from 1098)  */
    target_state_index = 450; target_state_else_index = 445;

    goto _532;


    __quex_assert_no_passage();
_453:
    /* (RELOAD_BACKWARD from 1099)  */
    target_state_index = 452; target_state_else_index = 445;

    goto _532;


    __quex_assert_no_passage();
_455:
    /* (RELOAD_BACKWARD from 1100)  */
    target_state_index = 454; target_state_else_index = 445;

    goto _532;


    __quex_assert_no_passage();
_457:
    /* (RELOAD_BACKWARD from 1101)  */
    target_state_index = 456; target_state_else_index = 445;

    goto _532;


    __quex_assert_no_passage();
_459:
    /* (RELOAD_BACKWARD from 1102)  */
    target_state_index = 458; target_state_else_index = 445;

    goto _532;


    __quex_assert_no_passage();
_461:
    /* (RELOAD_BACKWARD from 1103)  */
    target_state_index = 460; target_state_else_index = 445;

    goto _532;


    __quex_assert_no_passage();
_463:
    /* (RELOAD_BACKWARD from 1104)  */
    target_state_index = 462; target_state_else_index = 445;

    goto _532;


    __quex_assert_no_passage();
_465:
    /* (RELOAD_BACKWARD from 1105)  */
    target_state_index = 464; target_state_else_index = 445;

    goto _532;


    __quex_assert_no_passage();
_467:
    /* (RELOAD_BACKWARD from 1106)  */
    target_state_index = 466; target_state_else_index = 445;

    goto _532;


    __quex_assert_no_passage();
_469:
    /* (RELOAD_BACKWARD from 1107)  */
    target_state_index = 468; target_state_else_index = 445;

    goto _532;

_533:
/* FLUSH: return after executing 'on_after_match' code. */
    return;


_534:
/* CONTINUE -- after executing 'on_after_match' code. */

_535:
/* CONTINUE -- without executing 'on_after_match' (e.g. on FAILURE). */


    /* Mode change = another function takes over the analysis.
     * => After mode change the analyzer function needs to be quit!
     * ASSERT: 'CONTINUE' after mode change is not allowed.                   */
    __quex_assert(   me->DEBUG_analyzer_function_at_entry 
                  == me->current_analyzer_function);


    if( Simple_TokenQueue_is_full(&self._token_queue) ) {
        return;
    }

    pre_context_131_fulfilled_f = 0;

goto _536;

    __quex_assert_no_passage();

    /* Following labels are referenced in macros. It cannot be detected
     * whether the macros are applied in user code or not. To avoid compiler.
     * warnings of unused labels, they are referenced in unreachable code.   */
    goto _533; /* in FLUSH                 */
    goto _534; /* in CONTINUE              */
    goto _535; /* in CONTINUE and skippers */

    goto _537; /* in QUEX_GOTO_STATE       */


    /* Prevent compiler warning 'unused variable'.                           */
    (void)Simple_LexemeNull;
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
#   undef PRE_X
#   undef PRE_X_PC
#   undef PRE_X_DTC
#   undef PRE_LONG_X
#   undef PRE_LONG_X_PC
#   undef PRE_LONG_X_DTC
#   undef self
#   undef QUEX_LABEL_STATE_ROUTER
}


#include "Simple/Simple-token_ids.h"




void
Simple_member_functions_assign(struct Simple_tag* me)
{
    me->reset = Simple_MF_reset;
    me->reset_file_name = Simple_MF_reset_file_name;
    me->reset_ByteLoader = Simple_MF_reset_ByteLoader;
    me->reset_memory = Simple_MF_reset_memory;
    me->include_push_file_name = Simple_MF_include_push_file_name;
    me->include_push_ByteLoader = Simple_MF_include_push_ByteLoader;
    me->include_push_memory = Simple_MF_include_push_memory;
    me->include_pop = Simple_MF_include_pop;
    me->include_stack_delete = Simple_MF_include_stack_delete;
    me->include_detect_recursion = Simple_MF_include_detect_recursion;
    me->run = Simple_MF_run;
    me->receive = Simple_MF_receive;
    me->token_p = Simple_MF_token_p;
    me->send = Simple_MF_send;
    me->send_n = Simple_MF_send_n;
    me->send_text = Simple_MF_send_text;
    me->send_string = Simple_MF_send_string;
    me->mode = Simple_MF_mode;
    me->set_mode_brutally = Simple_MF_set_mode_brutally;
    me->enter_mode = Simple_MF_enter_mode;
    me->pop_mode = Simple_MF_pop_mode;
    me->pop_drop_mode = Simple_MF_pop_drop_mode;
    me->push_mode = Simple_MF_push_mode;
    me->line_number = Simple_MF_line_number;
    me->line_number_at_begin = Simple_MF_line_number_at_begin;
    me->line_number_at_end = Simple_MF_line_number_at_end;
    me->line_number_set = Simple_MF_line_number_set;
    me->column_number = Simple_MF_column_number;
    me->column_number_at_begin = Simple_MF_column_number_at_begin;
    me->column_number_at_end = Simple_MF_column_number_at_end;
    me->column_number_set = Simple_MF_column_number_set;
    me->version = Simple_MF_version;
    me->print_this = Simple_MF_print_this;
    me->input_name = Simple_MF_input_name;
    me->input_name_set = Simple_MF_input_name_set;
    me->tell = Simple_MF_tell;
    me->seek = Simple_MF_seek;
    me->seek_forward = Simple_MF_seek_forward;
    me->seek_backward = Simple_MF_seek_backward;
    me->undo = Simple_MF_undo;
    me->undo_n = Simple_MF_undo_n;
    me->byte_order_reversion = Simple_MF_byte_order_reversion;
    me->byte_order_reversion_set = Simple_MF_byte_order_reversion_set;
    me->error_code_clear = Simple_MF_error_code_clear;
    me->error_code_clear_this = Simple_MF_error_code_clear_this;
    me->error_code_is_void = Simple_MF_error_code_is_void;
    me->error_code_set_void = Simple_MF_error_code_set_void;
    me->error_code_set_if_first = Simple_MF_error_code_set_if_first;
    me->collect_user_memory = Simple_MF_collect_user_memory;
    me->resources_absent_mark = Simple_MF_resources_absent_mark;
    me->resources_absent = Simple_MF_resources_absent;
}


bool
Simple_user_constructor(struct Simple_tag* me)
{
    (void)me;

#define self  (*(struct Simple_tag*)me)
/* START: User's constructor extensions _______________________________________*/

/* END: _______________________________________________________________________*/
#undef self
    return true;
}

void
Simple_user_destructor(struct Simple_tag* me)
{
    (void)me;

#define self  (*(struct Simple_tag*)me)
/* START: User's constructor extensions _______________________________________*/

/* END: _______________________________________________________________________*/
#undef self
}

bool
Simple_user_reset(struct Simple_tag* me)
{
    (void)me;

#define self  (*(struct Simple_tag*)me)
/* START: User's 'reset' ______________________________________________________*/

/* END: _______________________________________________________________________*/
#undef self
    return true;
}

void
Simple_user_print(struct Simple_tag* me)
{
    (void)me;

#define self  (*(struct Simple_tag*)me)
/* START: User's constructor extensions _______________________________________*/

/* END: _______________________________________________________________________*/
#undef self
}

bool
Simple_user_memento_pack(struct Simple_tag* me, 
                             const char*         InputName, 
                             Simple_Memento* memento) 
{
    (void)me; (void)memento; (void)InputName;

#define self  (*(struct Simple_tag*)me)
/* START: User's memento 'pack' _______________________________________________*/

/* END: _______________________________________________________________________*/
#undef self
    return true;
}

void
Simple_user_memento_unpack(struct Simple_tag*  me, 
                               Simple_Memento*  memento)
{
    (void)me; (void)memento;

#define self  (*(struct Simple_tag*)me)
/* START: User's memento 'unpack' _____________________________________________*/

/* END: _______________________________________________________________________*/
#undef self
}

const char*
Simple_map_token_id_to_name(const Simple_token_id_t TokenID)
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

   case QUEX_TKN_LETTER:           return "LETTER";
   case QUEX_TKN_LONG_WAY_BACK_XP: return "LONG_WAY_BACK_XP";
   case QUEX_TKN_WHITESPACE:       return "WHITESPACE";
   case QUEX_TKN_WHITESPACE_XP:    return "WHITESPACE_XP";
   case QUEX_TKN_WHITESPACE_X_PCY: return "WHITESPACE_X_PCY";
   case QUEX_TKN_XP:               return "XP";
   case QUEX_TKN_XYP:              return "XYP";


   }
}





