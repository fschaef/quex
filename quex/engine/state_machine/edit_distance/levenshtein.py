
from   quex.engine.state_machine.core                 import DFA
import quex.engine.state_machine.index                as     index
import quex.engine.state_machine.algorithm.beautifier as     beautifier

def levenshtein(Dfa, N, ConcernedCharacterSet):

    clone_list, \
    clone_state_db = _get_level_clones(Dfa)

    # Insert transitions => Transition to the clones same state
    for level, clone in enumerate(clones):
        for si, state in clone.states.iteritems():
            next_level_correspondent_si = clone_state_db[level][si]
            clone.add_transition(si, next_level_target_si, ConcernedCharacterSet)

    # Delete transitions => Epsilon to the clones subsequent states
    for level, clone in enumerate(clones):
        for si, state in clone.states.iteritems():
            # iterate over  
            for target_si in _get_next_level_successor_states():
                clone.add_epsilon_transition(si, target_si)
                

    # Substitute transitions => Epsilon to the clones subsequent states
    for level, clone in enumerate(clones):
        for si, state in clone.states.iteritems():
            for target_si in _get_next_level_successor_states():

    return beautifier.do(result)

def _get_level_clones(Dfa, N):
    """Whenever a transition happens which can only occur with an edit
    operation 'insert', 'delete', or 'substitute', there is a transition
    to a next level clone which allows one less edit operation.

    RETURNS: [0] List of DFAs 'clone_list'.
             [1] State index database 'clone_state_db', where

        clone_state_db[clone_i][state_i] ---> original state index

    For a given DFA clone 'clone_list[i]', the dictionary entry 
    'db[clone_i][state_i]' gives the state index of the original DFA
    from where the state 'state_i' has been cloned.
    """
    def replacement_db(Dfa):
        return dict((orig_si, index.get() for orig_si in Dfa.states))

    clone_state_db = [ None ] # Not to be used
    clone_state_db.extend(replacement_db(Dfa) for clone_i in range(N))
    
    clone_list = [ Dfa ]
    clone_list.extend(
        (clone_i, Dfa.clone(clone_state_db[clone_i]))
        for clone_i in range(N)
    )

    return clone_list, clone_state_db

def _get_next_level_correspondent_state(clone_state_db, StateIdx, Level):
    if Level > len(clone_state_db): return None
    return clone_state_db[Level+1][StateIdx]

def _get_next_level_successor_states(clone_state_db, StateIdx, Level):
    target_si_list = [
        for target_si in states.get_target_state_index_list()
    ]
    if Level > len(clone_state_db): return None
    return return [ clone_state_db[Level+1][si] for si in target_si_list ]
