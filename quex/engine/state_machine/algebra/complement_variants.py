"""PURPOSE: Complement of pattern: '\Not{P}'

   => Matches every lexeme that P does not match.

ALGEBRAIC RELATIONS:

    union(complement(P), P)        == All
    intersection(complement(P), P) == Empty
    complement(complement(P))      == P

(C) 2013-2016 Frank-Rene Schaefer
"""
from   quex.engine.state_machine.core                   import DFA
import quex.engine.state_machine.algorithm.beautifier   as beautifier
import quex.engine.state_machine.algebra.difference     as difference
import quex.engine.state_machine.construction.repeat    as repeat
import quex.engine.state_machine.construction.sequentialize as sequentialize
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

