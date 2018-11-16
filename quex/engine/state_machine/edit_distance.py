"""PURPOSE: Edit Distance Functions

This module implements functions to transform a given DFA into
a similar DFA. This may happen by means of the following functions:

 'insert':     Add an arbitrary lexatom at 1 position for each 
               matching lexeme.
 'delete':     Remove one transition for each matching lexeme.
 'substitute': Substitute any character of a set by another 
               character set.
 'transpose':  Transpose to adjacent characters.
"""
from   quex.engine.misc.tools                         import iterator_N_on_M_slots, \
                                                             flatten_list_of_lists
from   quex.engine.state_machine.core                 import DFA
import quex.engine.state_machine.index                as     index
import quex.engine.state_machine.algorithm.beautifier as     beautifier

def insert(Dfa, InsertN, CharacterSet):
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

    NOTE: There is NO INSERTION after the lexeme, because this is 
          in contradiction to the concept of a 'match' that goes
          until no match occurs.
    """
    def _treat_transition(new_path, TargetSi, CharacterSet, Info):
        """The transition 
        
           (StartSi)--- CharacterSet --->(TargetSi)
                   
        receives an intermediate transition, so that it becomes

           (StartSi)--- InsertCharacterSet --->(NewSi)--- CharacterSet --->(TargetSi)

        RETURNS: True, if something happend; False, else (i.e. never)
        """
        ConcernedCharacterSet = Info
        new_si = index.get()
        new_path.append((new_si,   ConcernedCharacterSet))
        new_path.append((TargetSi, CharacterSet))
        return True

    path_list = flatten_list_of_lists(
        _generate_adapted_paths(Dfa, path, InsertN, _treat_transition, CharacterSet) 
        for path in Dfa.iterable_paths(1)
    )
    result = DFA.from_path_list(path_list,
                                Dfa.acceptance_state_index_list())
    return beautifier.do(result)

def delete(Dfa, DeleteN, CharacterSet):
    """Modify 'Dfa' so that it matches lexemes with deleted characters. For 
    example, given a DFA that matches

                silencium

    an deletion of '1' from the character set '[sim]' results in a DFA that
    corresponds to the union of the following regular expressions:

                ilencium   ('s'        removed)
                slencium   (first 'i'  removed)
                silencum   (second 'i' removed)
                silencu    ( 'm'       removed)

    characters not mentioned in 'CharacterSet' are never removed.
    """
    def _treat_transition(new_path, TargetSi, CharacterSet, ConcernedCharacterSet):
        """Remove all elements from 'CharacterSet' which are mentioned in 
        'ConcernedCharacterSet'. A transition,
        
           (StartSi)--- CharacterSet --->(TargetSi)
                   
        is replaced by a transition

           (StartSi)--- 'CharacterSet - ConcernedCharacterSet' --->(TargetSi)

        If the resulting set is empty, the transition is removed completely.

        RETURNS: True, if something happend; False, else.
        """
        if CharacterSet.has_intersection(ConcernedCharacterSet):
            remainder = CharacterSet.difference(ConcernedCharacterSet)
            print "#CharacterSet:         ", CharacterSet
            print "#ConcernedCharacterSet:", ConcernedCharacterSet
            print "#remainder:            ", remainder
            # Add an epsilon transition 
            new_path.append((TargetSi, None))
            if not remainder.is_empty():
                print "#Append"
                new_path.append((TargetSi, remainder))
            return True
        else:
            # Old transition remains in place
            new_path.append((TargetSi, CharacterSet))
            return False

    path_list = flatten_list_of_lists(
        _generate_adapted_paths(Dfa, path, DeleteN, 
                                _treat_transition, CharacterSet) 
        for path in Dfa.iterable_paths(1)
    )
    for path in path_list:
        print "#p:", path
    result = DFA.from_path_list(path_list,
                                Dfa.acceptance_state_index_list())
    return beautifier.do(result)

def substitute(Dfa, SubstN, ConcernedCharacterSet, SubstituteCharacterSet):
    def _treat_transition(new_path, TargetSi, CharacterSet, 
                          InfoTuple):
        """Remove all elements from 'CharacterSet' which are mentioned in 
        'ConcernedCharacterSet'. If that happened, enter the complete 
        SubstituteCharacterSet into the transition.
        
           (StartSi)--- CharacterSet --->(TargetSi)
                   
        is replaced by a transition

           (StartSi)--- 'CharacterSet - ConcernedCharacterSet + SubstituteCharacterSet' --->(TargetSi)

        If the resulting set is empty, the transition is removed completely.

        RETURNS: True, if something happend; False, else.
        """
        ConcernedCharacterSet, SubstituteCharacterSet = InfoTuple
        if not CharacterSet.has_intersection(ConcernedCharacterSet): return False
        new_character_set = CharacterSet.difference(ConcernedCharacterSet)
        new_character_set.unite_with(SubstituteCharacterSet)
        new_path.append((TargetSi, new_character_set))
        return True

    path_list = flatten_list_of_lists(
        _generate_adapted_paths(Dfa, path, SubstN, _treat_transition, 
                                (ConcernedCharacterSet, SubstituteCharacterSet)) 
        for path in Dfa.iterable_paths(1)
    )
    return DFA.from_path_list(path_list,
                              Dfa.acceptance_state_index_list())

def _generate_adapted_paths(Dfa, Path, AdaptN, User_treat_transition, UserInfo):
    """Receives a 'Path' through a DFA where each element is a tuple
     
       (state index reached, character set that triggered transition)

    According to the three edit distance operations 'insert', 'delete',
    and 'substitute' the path is adapted. The result is a list of paths.

    The path is, at 'AdaptN' positions. This functions finds all combinations
    of positions on the path, where adaptations can be made. For example,
    if a path has 3 steps and 2 adaptations are to be made then the 
    the following arrays display the possible change configurations

                            [1, 1, 0]
                            [1, 0, 1]
                            [0, 1, 1]

    were a 'array[i] == 1' indicates a change is to be made at step 'i' and
    else, it is left as is. A path of N elements has N-1 steps.
    """
    L        = len(Path)
    insert_n = max(L-1, AdaptN)
    for cursor in iterator_N_on_M_slots(AdaptN, L-1):
        # cursor[i] -> where the i-th insertion happens.
        new_path = [ Path[0] ] # (initial state, entered from 'None')
        some_change_f = False
        for position, si in enumerate(Path[:-1]):
            target_si, character_set = Path[position+1]
            if position in cursor:
                some_change_f |= User_treat_transition(new_path, target_si, character_set, UserInfo)
            else:
                new_path.append((target_si, character_set))
        if some_change_f:
            yield new_path

