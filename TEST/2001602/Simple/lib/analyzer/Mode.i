/* -*- C++ -*-  vim:set syntax=cpp: 
 *
 * (C) 2004-2010 Frank-Rene Schaefer
 * ABSOLUTELY NO WARRANTY              */
#ifndef QUEX_INCLUDE_GUARD_Simple__ANALYZER__MODE_I
#define QUEX_INCLUDE_GUARD_Simple__ANALYZER__MODE_I

#include "Simple/lib/definitions"



inline void
Simple_Mode_uncallable_analyzer_function(Simple* me)
{ 
    __quex_assert(0); 
    (void)me;
    return; 
}



inline void
Simple_Mode_on_entry_exit_null_function(Simple* me, const Simple_Mode* TheMode) 
{ (void)me; (void)TheMode; }

inline bool
Simple_ModeStack_construct(Simple_ModeStack* me, const size_t N)
{
    me->begin = (const Simple_Mode**)quex::MemoryManager_allocate(
                                N * sizeof(Simple_Mode*),
                                E_MemoryObjectType_MODE_STACK);
    if( ! me->begin ) {
        Simple_ModeStack_resources_absent_mark(me);
        return false;
    }
    else {
        me->end        = &me->begin[0];
        me->memory_end = &me->begin[N];
        return true;
    }
}

inline void
Simple_ModeStack_destruct(Simple_ModeStack* me)
{
    if( me->begin ) {
        quex::MemoryManager_free((void*)&me->begin[0],
                                   E_MemoryObjectType_MODE_STACK);
    }
    Simple_ModeStack_resources_absent_mark(me);
}

inline void
Simple_ModeStack_resources_absent_mark(Simple_ModeStack* me)
{
    me->begin      = (const Simple_Mode**)0;
    me->end        = (const Simple_Mode**)0;
    me->memory_end = (const Simple_Mode**)0;
}

inline bool
Simple_ModeStack_resources_absent(Simple_ModeStack* me)
{
    return    me->end        == (const Simple_Mode**)0
           && me->memory_end == (const Simple_Mode**)0;
}

inline void
Simple_ModeStack_print(Simple_ModeStack* me)
{
    const Simple_Mode** iterator = 0x0;
    if( Simple_ModeStack_resources_absent(me) ) {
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



#endif /* QUEX_INCLUDE_GUARD_Simple__ANALYZER__MODE_I */
