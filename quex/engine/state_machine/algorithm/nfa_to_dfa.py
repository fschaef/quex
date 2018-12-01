# TODO: Draw relation to Powerset Construction: 
#       "https://en.wikipedia.org/wiki/Powerset_construction"
#
# (C) Frank-Rene Schaefer
#from   quex.engine.state_machine.core                 import DFA
#from   quex.engine.state_machine.state.core           import DFA_State
from   quex.engine.state_machine.state.target_map_ops import NEW_get_elementary_trigger_sets
from   quex.engine.state_machine.index                import map_state_combination_to_index

def do(SM, Class_StateMachine=None, Class_State=None):
    """Creates a deterministic finite automaton (DFA) from a state machine 
    - which may be a NFA (non-deterministic finite automaton). 
    
    This is a generalized version of the 'subset construction' algorithm. Where
    subsection construction focuses on letters of an alphabet for the
    investigation of transitions, this algorithm focuses on elementary trigger
    sets. A very good description of the subset construction algorithm can be
    found in 'Engineering a Compiler' by Keith Cooper.
    """
    result = SM.clone()
    _combine_all_epsilon_closures(result)

    worklist   = result.states.keys()
    closure_db = {}
    expand_db  = dict((si, set([si])) for si in result.states.iterkeys())

    while worklist:
        # 'start_state_index' is the index of an **existing** state in the state machine.
        # It was either created above, in DFA's constructor, or as a target
        # state index.
        si    = worklist.pop()
        state = result.states[si]

        # if not state.target_map.ambiguities_possible(): continue

        # Compute the elementary trigger sets together with the epsilon closure 
        # of target state combinations that they trigger to. In other words: 
        # find the ranges of characters where the state triggers to a unique state 
        # combination. E.g:
        #            Range        Target DFA_State Combination 
        #            [0:23]   --> [ State1, State2, State10 ]
        #            [24:60]  --> [ State1 ]
        #            [61:123] --> [ State2, State10 ]
        #
        elementary_trigger_set_infos = NEW_get_elementary_trigger_sets(state.target_map)
        state.target_map.clear()

        # (*) loop over all elementary trigger sets
        for closure_of_target_state_indices, trigger_set in elementary_trigger_set_infos.iteritems():
            assert type(closure_of_target_state_indices) == tuple
            if   trigger_set.is_empty():                    
                continue
            elif len(closure_of_target_state_indices) == 1: 
                target_state_index = closure_of_target_state_indices[0]
                state.target_map.add_transition(trigger_set, target_state_index)
            else:
                closure_of_target_state_indices = _origin(expand_db, closure_of_target_state_indices)
                target_state_index = closure_db.get(closure_of_target_state_indices)
                if target_state_index is None:
                    target_state_index = result.create_new_state_from_closure(closure_of_target_state_indices)
                    closure_db[closure_of_target_state_indices] = target_state_index
                    expand_db[target_state_index] = closure_of_target_state_indices
                    worklist.append(target_state_index)

                state.target_map.add_transition(trigger_set, target_state_index)
        # del result.states[si]

    result.delete_orphaned_states()
    return result 

def _origin(expand_db, Closure):
    new_closure = []
    for si in Closure:
        new_closure.extend(expand_db[si])
    return tuple(sorted(set(new_closure)))

def _combine_all_epsilon_closures(sm):
    """For any state that inhabits epsilon transitions, generate a new state
    from the states of its epsilon closure. The original state is removed.
    All target state indices are adapted.
    """
    epsilon_closure_db = sm.epsilon_closure_db()
    replacement_db = {}
    for si, etsi_set in epsilon_closure_db.iteritems():
        replacement_db[si] = sm.create_new_state_from_closure(etsi_set, 
                                                              RemoveEpsilonTansitionsF=True)

    # Delete only after all replacement states have been created.
    for si, etsi_set in epsilon_closure_db.iteritems():
        del sm.states[si]

    sm.replace_target_indices(replacement_db)
    if sm.init_state_index in replacement_db:
        sm.init_state_index = replacement_db[sm.init_state_index]

    sm.delete_orphaned_states()


