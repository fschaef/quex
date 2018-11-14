from quex.engine.misc.tools import iterator_N_on_M_slots

def insert(Dfa, InsertionN, CharacterSet):
    """Modify 'Dfa' so that it matches lexemes with additional characters. For 
    example, given a DFA that matches

                while

    an insertion of '1' from the character set '[a-z]' results in a DFA that
    corresponds to the union of the following regular expressions:

                w[a-z]hile
                wh[a-z]ile
                whi[a-z]le
                whil[a-z]e

    .------------------------------------------------------------------.
    | NOTE: If the DFA contains CYCLES, and 'insert N' might actually  |
    |       tolerate an infinite number of additional characters.      |
    '------------------------------------------------------------------'

    That is, any transtion such as

               ( 0 )-- 'h' -->( 1 )

    is replaced by

               ( 0 )-- [a-z] -->( 2 )-- 'h' -->( 1 )

    If 'InsertionN' is greater than 1, more than one transition is replaced at
    a time.
    """
    def _treat_transition(new_path, StartSi, TargetSi, CharacterSet, ConcernedCharacterSet):
        """The transition 
        
           (StartSi)--- CharacterSet --->(TargetSi)
                   
        receives an intermediate transition, so that it becomes

           (StartSi)--- InsertCharacterSet --->(NewSi)--- CharacterSet --->(TargetSi)

        """
        new_si = index.get()
        new_path.append((start_si, new_si,    ConcernedCharacterSet))
        new_path.append((new_si,   target_si, CharacterSet))

    path_list = flatten_list_of_lists(
        _generate_adapted_paths(path, _treat_transition, CharacterSet) 
        for path in DFA.iterable_paths(1)
    )
    return DFA.from_path_list(path_list,
                              Dfa.acceptance_state_index_list())

def delete(Dfa, N, CharacterSet):
    """Modify 'Dfa' so that it matches lexemes with deleted characters. For 
    example, given a DFA that matches

                silencium

    an deletion of '1' from the character set '[sim]' results in a DFA that
    corresponds to the union of the following regular expressions:

                ilencium   ('s' removed)
                slencium   (first 'i' removed)
                silencum   (second 'i' removed)
                silencu    ( 'm' removed)

    characters not mentioned in 'CharacterSet' are never removed.
    """
    def _treat_transition(new_path, StartSi, TargetSi, CharacterSet, ConcernedCharacterSet):
        """Remove all elements from 'CharacterSet' which are mentioned in 
        'ConcernedCharacterSet'. A transition,
        
           (StartSi)--- CharacterSet --->(TargetSi)
                   
        is replaced by a transition

           (StartSi)--- 'CharacterSet - ConcernedCharacterSet' --->(TargetSi)

        If the resulting set is empty, the transition is removed completely.
        """
        if character_set.has_intersection(ConcernedCharacterSet):
            remainder = character_set.difference(ConcernedCharacterSet)
            # Add an epsilon transition 
            new_path.append((start_si, target_si, None))
            if not remainer.is_empty():
                new_path.append((start_si, target_si, remainder))
        else:
            # Old transition remains in place
            new_path.append((start_si, target_si, CharacterSet))

    path_list = flatten_list_of_lists(
        _generate_adapted_paths(path, _treat_transition, CharacterSet) 
        for path in DFA.iterable_paths(1)
    )
    return DFA.from_path_list(path_list,
                              Dfa.acceptance_state_index_list())

def substitute(Dfa, N, ConcernedCharacterSet, SubstituteCharacterSet):
    def _treat_transition(new_path, StartSi, TargetSi, CharacterSet, 
                          InfoTuple):
        """Remove all elements from 'CharacterSet' which are mentioned in 
        'ConcernedCharacterSet'. If that happened, enter the complete 
        SubstituteCharacterSet into the transition.
        
           (StartSi)--- CharacterSet --->(TargetSi)
                   
        is replaced by a transition

           (StartSi)--- 'CharacterSet - ConcernedCharacterSet + SubstituteCharacterSet' --->(TargetSi)

        If the resulting set is empty, the transition is removed completely.
        """
        ConcernedCharacterSet, SubstituteCharacterSet = InfoTuple
        if not CharacterSet.has_intersection(ConcernedCharacterSet): return
        new_character_set = CharacterSet.difference(ConcernedCharacterSet)
        new_character_set.unite_with(SubstituteCharacterSet)
        new_path.append((start_si, new_si, new_character_set))

    path_list = flatten_list_of_lists(
        _generate_adapted_paths(path, _treat_transition, 
                                (ConcernedCharacterSet, SubstituteCharacterSet)) 
        for path in DFA.iterable_paths(1)
    )
    return DFA.from_path_list(path_list,
                              Dfa.acceptance_state_index_list())

def _generate_adapted_paths(Path, treat_transition, Info):
    """Receives a 'Path' through a DFA where each element is a tuple
     
       (state index reached, character set that triggered transition)

    According to the three edit distance operations 'insert', 'delete',
    and 'substitute' the path is adapted. The result is a list of paths.
    """
    L        = len(Path)
    insert_n = max(L-1, self.max_insertion_n)
    for cursor in iterator_N_on_M_slots(insert_n, L-1):
        # cursor[i] -> where the i-th insertion happens.
        new_path = []
        for position, si in enumerate(Path):
            start_si      = Path[PositionIndex]
            target_si     = Path[PositionIndex+1]
            character_set = dfa.states[start_si].target_map[target_si]
            if position in cursor:
                treat_transition(new_path, start_si, target_si, Info)
            else:
                new_path.append((start_si, target_si, character_set)
        yield new_path

