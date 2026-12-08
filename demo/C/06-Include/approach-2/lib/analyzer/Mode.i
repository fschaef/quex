/* -*- C++ -*-  vim:set syntax=cpp: 
 *
 * (C) 2004-2010 Frank-Rene Schaefer
 * ABSOLUTELY NO WARRANTY              */
#ifndef QUEX_INCLUDE_GUARD_Easy__ANALYZER__MODE_I
#define QUEX_INCLUDE_GUARD_Easy__ANALYZER__MODE_I

#include "approach-2/lib/definitions"



 void
Easy_Mode_uncallable_analyzer_function(struct Easy_tag* me)
{ 
    __quex_assert(0); 
    (void)me;
    return; 
}



 void
Easy_Mode_on_entry_exit_null_function(struct Easy_tag* me, const Easy_Mode* TheMode) 
{ (void)me; (void)TheMode; }

 bool
Easy_ModeStack_construct(Easy_ModeStack* me, const size_t N)
{
    me->begin = (const Easy_Mode**)quex_MemoryManager_allocate(
                                N * sizeof(Easy_Mode*),
                                E_MemoryObjectType_MODE_STACK);
    if( ! me->begin ) {
        Easy_ModeStack_resources_absent_mark(me);
        return false;
    }
    else {
        me->end        = &me->begin[0];
        me->memory_end = &me->begin[N];
        return true;
    }
}

 void
Easy_ModeStack_destruct(Easy_ModeStack* me)
{
    if( me->begin ) {
        quex_MemoryManager_free((void*)&me->begin[0],
                                   E_MemoryObjectType_MODE_STACK);
    }
    Easy_ModeStack_resources_absent_mark(me);
}

 void
Easy_ModeStack_resources_absent_mark(Easy_ModeStack* me)
{
    me->begin      = (const Easy_Mode**)0;
    me->end        = (const Easy_Mode**)0;
    me->memory_end = (const Easy_Mode**)0;
}

 bool
Easy_ModeStack_resources_absent(Easy_ModeStack* me)
{
    return    me->end        == (const Easy_Mode**)0
           && me->memory_end == (const Easy_Mode**)0;
}

 void
Easy_ModeStack_print(Easy_ModeStack* me)
{
    const Easy_Mode** iterator = 0x0;
    if( Easy_ModeStack_resources_absent(me) ) {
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



#endif /* QUEX_INCLUDE_GUARD_Easy__ANALYZER__MODE_I */
