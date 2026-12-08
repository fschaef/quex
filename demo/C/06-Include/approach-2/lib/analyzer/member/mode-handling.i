/* -*- C++ -*- vim:set syntax=cpp:
 * (C) Frankt-Rene Schaefer
 * ABSOLUTELY NO WARRANTY               */
#ifndef QUEX_INCLUDE_GUARD_Easy__ANALYZER__MEMBER__MODE_HANDLING_I
#define QUEX_INCLUDE_GUARD_Easy__ANALYZER__MEMBER__MODE_HANDLING_I

#include "approach-2/lib/definitions"
#include "approach-2/lib/analyzer/Mode"



 const Easy_Mode*
Easy_MF_mode(struct Easy_tag* me) 
{ return me->__current_mode_p; }

 void 
Easy_MF_set_mode_brutally(struct Easy_tag* me, const Easy_Mode* ModeP) 
/* Core of all mode setting functions. 
 *
 * ADAPTS: -- current mode pointer.
 *         -- current analyzer function pointer
 *         -- setting the buffer's handlers for 'on_buffer_overflow' and 
 *            'on_buffer_before_change'                                   */
{ 
    __quex_debug_show_mode_transition(me, ModeP);

    me->__current_mode_p          = ModeP;
    me->current_analyzer_function = ModeP->analyzer_function; 

    Easy_Buffer_callbacks_set(&me->buffer, 
                                    me->__current_mode_p->buffer_callbacks.on_buffer_before_change,
                                    me->__current_mode_p->buffer_callbacks.on_buffer_overflow,
                                    (void*)me);
}

 void    
Easy_MF_enter_mode(struct Easy_tag* me, const Easy_Mode* TargetMode) 
{

    const Easy_Mode* SourceMode = me->__current_mode_p;



    me->__current_mode_p->on_exit(me, TargetMode);


#   ifdef QUEX_OPTION_ASSERTS
    if( ! me->__current_mode_p->has_exit_to(TargetMode) ) {
        QUEX_DEBUG_PRINT2("Mode '%s' has no exit to '%s'.\n", 
                          me->__current_mode_p->name,
                          TargetMode->name);
        Easy_MF_error_code_set_if_first(me, E_Error_ModeInadmissibleTransition);
    }
    if( ! TargetMode->has_entry_from(me->__current_mode_p) ) {
        QUEX_DEBUG_PRINT2("Mode '%s' has no entry from '%s'.\n", 
                          TargetMode->name,
                          me->__current_mode_p->name);
        Easy_MF_error_code_set_if_first(me, E_Error_ModeInadmissibleTransition);
    }
#   endif

    Easy_MF_set_mode_brutally(me, TargetMode);


    TargetMode->on_entry(me, SourceMode);         

}

 void 
Easy_MF_pop_mode(struct Easy_tag* me) 
{ 
    if( me->_mode_stack.end == me->_mode_stack.begin ) {
        Easy_MF_error_code_set_if_first(me, E_Error_ModeStack_PopOnTopLevel);
    }
    else {
        --(me->_mode_stack.end);
        Easy_MF_enter_mode(me, *me->_mode_stack.end); 
    }
}

 void
Easy_MF_pop_drop_mode(struct Easy_tag* me) 
{ 
    if( me->_mode_stack.end == me->_mode_stack.begin ) {
        Easy_MF_error_code_set_if_first(me, E_Error_ModeStack_PopOnTopLevel);
    }
    else {
        --(me->_mode_stack.end);
    }
}
    
 void       
Easy_MF_push_mode(struct Easy_tag* me, Easy_Mode* new_mode) 
{ 
    if( me->_mode_stack.end == me->_mode_stack.memory_end ) {
        Easy_MF_error_code_set_if_first(me, E_Error_ModeStack_Overflow);
    }
    else {
        *me->_mode_stack.end = me->__current_mode_p;
        ++(me->_mode_stack.end);
        Easy_MF_enter_mode(me, new_mode); 
    }
}



#endif /* QUEX_INCLUDE_GUARD_Easy__ANALYZER__MEMBER__MODE_HANDLING_I */
