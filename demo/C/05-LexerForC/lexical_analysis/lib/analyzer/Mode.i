/* -*- C++ -*-  vim:set syntax=cpp: 
 *
 * (C) 2004-2010 Frank-Rene Schaefer
 * ABSOLUTELY NO WARRANTY              */
#ifndef QUEX_INCLUDE_GUARD_LexerForC__ANALYZER__MODE_I
#define QUEX_INCLUDE_GUARD_LexerForC__ANALYZER__MODE_I

#include "lexical_analysis/lib/definitions"



 void
LexerForC_Mode_uncallable_analyzer_function(struct LexerForC_tag* me)
{ 
    __quex_assert(0); 
    (void)me;
    return; 
}



 void
LexerForC_Mode_on_entry_exit_null_function(struct LexerForC_tag* me, const LexerForC_Mode* TheMode) 
{ (void)me; (void)TheMode; }

 bool
LexerForC_ModeStack_construct(LexerForC_ModeStack* me, const size_t N)
{
    me->begin = (const LexerForC_Mode**)quex_MemoryManager_allocate(
                                N * sizeof(LexerForC_Mode*),
                                E_MemoryObjectType_MODE_STACK);
    if( ! me->begin ) {
        LexerForC_ModeStack_resources_absent_mark(me);
        return false;
    }
    else {
        me->end        = &me->begin[0];
        me->memory_end = &me->begin[N];
        return true;
    }
}

 void
LexerForC_ModeStack_destruct(LexerForC_ModeStack* me)
{
    if( me->begin ) {
        quex_MemoryManager_free((void*)&me->begin[0],
                                   E_MemoryObjectType_MODE_STACK);
    }
    LexerForC_ModeStack_resources_absent_mark(me);
}

 void
LexerForC_ModeStack_resources_absent_mark(LexerForC_ModeStack* me)
{
    me->begin      = (const LexerForC_Mode**)0;
    me->end        = (const LexerForC_Mode**)0;
    me->memory_end = (const LexerForC_Mode**)0;
}

 bool
LexerForC_ModeStack_resources_absent(LexerForC_ModeStack* me)
{
    return    me->end        == (const LexerForC_Mode**)0
           && me->memory_end == (const LexerForC_Mode**)0;
}

 void
LexerForC_ModeStack_print(LexerForC_ModeStack* me)
{
    const LexerForC_Mode** iterator = 0x0;
    if( LexerForC_ModeStack_resources_absent(me) ) {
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



#endif /* QUEX_INCLUDE_GUARD_LexerForC__ANALYZER__MODE_I */
