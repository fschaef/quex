/* -*- C++ -*-  vim:set syntax=cpp: 
 *
 * (C) 2004-2010 Frank-Rene Schaefer
 * ABSOLUTELY NO WARRANTY              */
#ifndef QUEX_INCLUDE_GUARD_LineNumberPragma__ANALYZER__MODE_I
#define QUEX_INCLUDE_GUARD_LineNumberPragma__ANALYZER__MODE_I

#include "LineNumberPragma/lib/definitions"



inline void
LineNumberPragma_Mode_uncallable_analyzer_function(LineNumberPragma* me)
{ 
    __quex_assert(0); 
    (void)me;
    return; 
}


inline void
LineNumberPragma_Mode_on_indentation_null_function(LineNumberPragma* lexer, LineNumberPragma_indentation_t Indentation, LineNumberPragma_lexatom_t* Begin)
{ (void)lexer; (void)Indentation; (void)Begin; }


inline void
LineNumberPragma_Mode_on_entry_exit_null_function(LineNumberPragma* me, const LineNumberPragma_Mode* TheMode) 
{ (void)me; (void)TheMode; }

inline bool
LineNumberPragma_ModeStack_construct(LineNumberPragma_ModeStack* me, const size_t N)
{
    me->begin = (const LineNumberPragma_Mode**)quex::MemoryManager_allocate(
                                N * sizeof(LineNumberPragma_Mode*),
                                E_MemoryObjectType_MODE_STACK);
    if( ! me->begin ) {
        LineNumberPragma_ModeStack_resources_absent_mark(me);
        return false;
    }
    else {
        me->end        = &me->begin[0];
        me->memory_end = &me->begin[N];
        return true;
    }
}

inline void
LineNumberPragma_ModeStack_destruct(LineNumberPragma_ModeStack* me)
{
    if( me->begin ) {
        quex::MemoryManager_free((void*)&me->begin[0],
                                   E_MemoryObjectType_MODE_STACK);
    }
    LineNumberPragma_ModeStack_resources_absent_mark(me);
}

inline void
LineNumberPragma_ModeStack_resources_absent_mark(LineNumberPragma_ModeStack* me)
{
    me->begin      = (const LineNumberPragma_Mode**)0;
    me->end        = (const LineNumberPragma_Mode**)0;
    me->memory_end = (const LineNumberPragma_Mode**)0;
}

inline bool
LineNumberPragma_ModeStack_resources_absent(LineNumberPragma_ModeStack* me)
{
    return    me->end        == (const LineNumberPragma_Mode**)0
           && me->memory_end == (const LineNumberPragma_Mode**)0;
}

inline void
LineNumberPragma_ModeStack_print(LineNumberPragma_ModeStack* me)
{
    const LineNumberPragma_Mode** iterator = 0x0;
    if( LineNumberPragma_ModeStack_resources_absent(me) ) {
        QUEX_DEBUG_PRINT("<uninitialized>\n");
    }
    else {
        QUEX_DEBUG_PRINT("{\n");
        QUEX_DEBUG_PRINT1("    size:    %i;\n",
                          (int)(me->memory_end - me->begin));
        QUEX_DEBUG_PRINT("    content: [");
        if( me->end > me->memory_end || me->end < me->begin ) {
            QUEX_DEBUG_PRINT("<pointer corrupted>");
        }
        else {
            for(iterator=&me->end[-1]; iterator >= me->begin; --iterator) {
                QUEX_DEBUG_PRINT1("%s, ", (*iterator)->name);
            }
        }
        QUEX_DEBUG_PRINT("]\n");
        QUEX_DEBUG_PRINT("  }\n");
    }
}



#endif /* QUEX_INCLUDE_GUARD_LineNumberPragma__ANALYZER__MODE_I */
