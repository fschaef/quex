"""PURPOSE: Complement of pattern: '\Not{P}'

   => Matches every lexeme that P does not match.

ALGEBRAIC RELATIONS:

    union(complement(P), P)        == All
    intersection(complement(P), P) == Empty
    complement(complement(P))      == P

(C) 2013-2016 Frank-Rene Schaefer
"""
from   quex.engine.misc.interval_handling               import NumberSet_All
from   quex.engine.state_machine.core                   import DFA
import quex.engine.state_machine.algorithm.beautifier   as beautifier
import quex.engine.state_machine.algebra.difference     as difference
import quex.engine.state_machine.construction.repeat    as repeat
import quex.engine.state_machine.construction.sequentialize as sequentialize
from   quex.engine.state_machine.cut.operations_on_sets import not_begin
from   copy import deepcopy

def do_tersest(SM):
    """
    """
    assert SM.is_DFA_compliant()

    result = deepcopy(SM)

    accept_on_drop_out_si = result.create_new_state(AcceptanceF=True) 

    for state_index, state in SM.states.iteritems():
        result_state = result.states[state_index]

        # drop-out --> transition to 'Accept-All' state.
        tm = state.target_map
        drop_out_trigger_set = tm.get_drop_out_trigger_set_union()
        if not drop_out_trigger_set.is_empty():
            result_state.add_transition(drop_out_trigger_set, 
                                        accept_on_drop_out_si)

        # All other transitions are forgotten in result


    # acceptance state --> non-acceptance state.
    for si in SM.acceptance_state_index_list():
        del result.states[si]

    # 'result.delete_hopeless_states()' is not enough.
    # There might be an acceptance state pending in the void.
    result.clean_up()
    return result.clone()

def do_white(Dfa):
    tnot_r = beautifier.do(repeat.do(do_tersest(SM)))

def _mount_intersecting(Dfa0, Dfa0Si, Dfa1):
    
    Dfa0.assert_consistency() 
    Dfa1.assert_consistency() 

    if sm0.is_Empty() or sm1.is_Empty(): # If one state machine is '\Empty',
        return DFA.Empty()               # then the intersection is '\Empty'.

    init_state_setup = tuple(Dfa0Si, Dfa1.init_state_index)
    result           = DFA(AcceptanceF=intersect_acceptance(init_state_setup, 
                                                            SM_List))

    # Result state setup: A result state is setup out of a state from each DFA.
    #                     state_setup[i] is the state from DFA 'SM_List[i]'.
    worklist       = [ (result.init_state_index, init_state_setup) ]
    state_setup_db = {}
    N              = len(SM_List)
    while worklist:
        state_index, state_setup = worklist.pop()

        # Generate Map that shows what lexatoms trigger to what state combination.
        #
        #       NumberSet    Target DFA_State Combination 
        #       [0:23]   --> [ State1, State24, State56 ]
        #       [0:23]   --> [ State5, State21, State55 ]
        #       [24:60]  --> [ State1, State23, State51 ]
        #
        # 'get_intersection_line_up()' only delivers those transitions where there
        # is a transition for each state machine's state.
        line_up = get_intersection_line_up([SM_List[i].states[si].target_map
                                            for i, si in enumerate(state_setup)])
        for target_state_setup, trigger_set in line_up.iteritems():
            assert len(target_state_setup) == N
            target_index, new_f = state_index_for_combination(state_setup_db,
                                                              target_state_setup)

            acceptance_f = intersect_acceptance(target_state_setup, SM_List)
            result.add_transition(state_index, trigger_set, target_index,
                                  AcceptanceF = acceptance_f)

            if new_f:
                worklist.append((target_index, target_state_setup))

    result.delete_hopeless_states()
    return result



def OLD_do_while(SM):
    """TNot --> tunnel for any incoming sequence not to match R.

    \Any*(R)\Any* --> expression that matches 'R' at any position 
                      inside another expressions.

    => \Diff{\TNot* \Any*(R)\Any*} --> cut any matching path from 
                      \TNot* that may contain R.
    """

    tnot_r    = beautifier.do(repeat.do(do_tersest(SM)))
    any_r     = beautifier.do(repeat.do(DFA.Any()))
    any_r2    = any_r.clone()
    any_R_any = sequentialize.do([any_r, SM, any_r2])
    print "#Dada"
    return difference.do(tnot_r, any_R_any)
