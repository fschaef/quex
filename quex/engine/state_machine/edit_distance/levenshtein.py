
from   quex.engine.state_machine.core                 import DFA
import quex.engine.state_machine.index                as     index
import quex.engine.state_machine.algorithm.beautifier as     beautifier

def levenshtein(Dfa, N, InsertableCs, DeletableCs, SubstitutableCs, SubstituteCs):
    clone_levels = CloneLevels(Dfa, N)

    for level, clone, si, state, next_level_state_db in clone_levels.level_state_iterable():
        # Insert transitions => Transition to the clones same state
        next_level_si = next_level_state_db[si]
        clone.add_transition(si, next_level_si, InsertableCs)

        # Delete transitions => Epsilon to the clones subsequent states
        for target_si in state.target_map.get_target_state_index_list():
            next_level_target_si = next_level_state_db[target_si]
            if character_set.has_intersection(DeletableCs):
                clone.add_epsilon_transition(si, next_level_target_si)
            
        # Substitutable transitions => Substituted to the clones subsequent states
        for target_si in state.target_map.get_target_state_index_list():
            character_set = state.target_map().get_trigger_set_to_target(target_si)
            if character_set.has_intersection(SubstitutableCs):
                clone.add_transition(si, target_si, SubstituteCs)

    return beautifier.do(result)

class CloneLevels:
    def __init__(self, Dfa, N):
        """Whenever a transition happens which can only occur with an edit
        operation 'insert', 'delete', or 'substitute', there is a transition
        to a next level clone which allows one less edit operation.

        RETURNS: [0] List of DFAs 'clone_list'.
                 [1] State index database 'clone_state_db', where

            clone_state_db[clone_i][state_i] ---> correspondent state index 
                                                  in 'clone_i+1'

        For a given DFA clone 'clone_list[i]', the dictionary entry 
        'db[clone_i][state_i]' gives the state index of the original DFA
        from where the state 'state_i' has been cloned.
        """
        def get_replacement_db(SiIterable):
            return dict((orig_si, index.get() for orig_si in SiIterable))

        self.dfa             = Dfa
        state_index_iterable = Dfa.states.iterkeys()
        self.clone_state_db  = []
        self.clone_list      = []
        prev_clone           = Dfa
        for clone_i in range(N):
            replacement_db       = get_replacement_db(state_index_iterable)
            state_index_iterable = clone_state_db.itervalues()
            clone_state_db.append(replacement_db)
            clone_list.append(prev_clone.clone(replacement_db))

    def level_state_iterable(self):
        for level, clone in enumerate(clones):
            next_level_state_db = next_level_clone_state_db[level]
            for si, state in clone.states.iteritems():
                yield level, clone, si, state, next_level_state_db

    def _get_next_level_correspondent_state(clone_state_db, StateIdx, Level):
        if Level > len(clone_state_db): return None
        return clone_state_db[Level+1][StateIdx]

    def _get_next_level_successor_states(clone_state_db, StateIdx, Level):
        target_si_list = [
            for target_si in self.dfa.states.get_target_state_index_list()
        ]
        if Level > len(self.clone_state_db): return None
        return return [ (si, self.clone_state_db[Level+1][si]) for si in target_si_list ]
