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
                                                             iterator_N_on_M_slots_multiple_occupancy, \
                                                             flatten_list_of_lists
from   quex.engine.state_machine.core                 import DFA
import quex.engine.state_machine.index                as     index
import quex.engine.state_machine.algorithm.beautifier as     beautifier

from   copy import copy

class EdOperation:
    def _modify_paths(self, Dfa, AdaptN, MinStepN):
        """Iterate over paths of 'Dfa'. Apply the derived class's adaptations
        and build a new DFA from the given list of paths.

        RETURNS: New DFA
        """
        path_list = flatten_list_of_lists(
            self._generate_adapted_paths(Dfa, path, AdaptN) 
            for path in Dfa.iterable_paths(1)
            if len(path) > MinStepN
        )
        result = DFA.from_path_list(path_list)
        result = beautifier.do(result)
        result.get_init_state().set_acceptance(False)
        return result

    def _generate_adapted_paths(self, Dfa, Path, AdaptN): 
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
        changed_f  = False
        for cursor in self.generator(len(Path)):
            # cursor[i] -> where the i-th insertion happens.
            new_path         = []
            operation_done_f = False
            for position, step in enumerate(Path + [(None, None)]):
                target_si, character_set = step
                if position in cursor:
                    occupancy_n = sum(int(p == position) for p in cursor)
                    operation_done_f |= self.treat_transition(new_path, target_si, 
                                                              character_set, occupancy_n)
                elif target_si is not None:
                    new_path.append((target_si, character_set))

            if operation_done_f:
                changed_f = True
                yield new_path

        if not changed_f:
            yield copy(Path)


class EdInsert(EdOperation):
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
    def __init__(self, Dfa, CharacterSet, InsertN):
        self._character_set = CharacterSet
        self._dfa           = Dfa
        self._insert_n      = InsertN

    def do(self):
        return self._modify_paths(self._dfa, self._insert_n, 0)

    def treat_transition(self, new_path, TargetSi, CharacterSet, OccupancyN):
        """The transition 
        
           (StartSi)--- CharacterSet --->(TargetSi)
                   
        receives an intermediate transition, so that it becomes

           (StartSi)--- InsertCharacterSet --->(NewSi)--- CharacterSet --->(TargetSi)

        RETURNS: True, if something happend; False, else (i.e. never)
        """
        ConcernedCharacterSet = self._character_set
        if   TargetSi is None:      # terminal step
            for i in range(OccupancyN):
                new_si = index.get()
                new_path.append((new_si,   ConcernedCharacterSet))
        elif CharacterSet is None:  # initial step
            new_si = index.get()
            new_path.append((new_si,   None))
            for i in range(OccupancyN-1):
                new_si = index.get()
                new_path.append((new_si,   ConcernedCharacterSet))
            new_path.append((TargetSi, ConcernedCharacterSet))
        else:
            for i in range(OccupancyN):
                new_si = index.get()
                new_path.append((new_si,   ConcernedCharacterSet))
            new_path.append((TargetSi, CharacterSet))
        return True

    def generator(self, PathL):
        return iterator_N_on_M_slots_multiple_occupancy(self._insert_n, PathL+1)

class EdDelete(EdOperation):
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
    def __init__(self, Dfa, CharacterSet, DeleteN):
        self._dfa           = Dfa
        self._character_set = CharacterSet
        self._delete_n      = DeleteN

    def do(self):
        return self._modify_paths(self._dfa, self._delete_n, self._delete_n)

    def treat_transition(self, new_path, TargetSi, CharacterSet, OccupancyN):
        """Remove all elements from 'CharacterSet' which are mentioned in 
        'ConcernedCharacterSet'. A transition,
        
           (StartSi)--- CharacterSet --->(TargetSi)
                   
        is replaced by a transition

           (StartSi)--- 'CharacterSet - ConcernedCharacterSet' --->(TargetSi)

        If the resulting set is empty, the transition is removed completely.

        RETURNS: True, if something happend; False, else.
        """
        ConcernedCharacterSet = self._character_set
        if     CharacterSet is not None \
           and CharacterSet.has_intersection(ConcernedCharacterSet):
            remainder = CharacterSet.difference(ConcernedCharacterSet)
            # Add an epsilon transition 
            new_path.append((TargetSi, None)) 
            if not remainder.is_empty(): new_path.append((TargetSi, remainder)) 
            return True
        else:
            # Old transition remains in place
            new_path.append((TargetSi, CharacterSet))
            return False

    def generator(self, PathL):
        occupier_n = min(PathL-1, self._delete_n)
        for cursor in iterator_N_on_M_slots(occupier_n, PathL-1):
            yield tuple(cursor[i] + 1 for i, x in enumerate(cursor))

class EdSubstitute(EdOperation):
    """Remove all elements from 'CharacterSet' which are mentioned in 
    'ConcernedCharacterSet'. If that happened, enter the complete 
    SubstituteCharacterSet into the transition.
    
       (StartSi)--- CharSet --->(TargetSi)
               
    is replaced by a transition

       (StartSi)--- 'CharSet - ConcernedCharSet + SubstituteCharSet' --->(TargetSi)

    If the resulting set is empty, the transition is removed completely.

    RETURNS: True, if something happend; False, else.
    """
    def __init__(self, Dfa, ConcernedCharacterSet, SubstituteCharacterSet, SubstN):
        self._dfa                      = Dfa
        self._character_set            = ConcernedCharacterSet
        self._substitute_character_set = SubstituteCharacterSet
        self._substitution_n           = SubstN

    def do(self):
        return self._modify_paths(self._dfa, self._substitution_n, self._substitution_n)

    def treat_transition(self, new_path, TargetSi, CharacterSet, OccupancyN):
        ConcernedCharacterSet  = self._character_set
        SubstituteCharacterSet = self._substitute_character_set
        if   not CharacterSet:                                         return False
        elif not CharacterSet.has_intersection(ConcernedCharacterSet): return False
        new_character_set = CharacterSet.difference(ConcernedCharacterSet)
        new_character_set.unite_with(SubstituteCharacterSet)
        new_path.append((TargetSi, new_character_set))
        return True

    def generator(self, PathL):
        occupier_n = min(self._substitution_n, PathL-1)
        for cursor in iterator_N_on_M_slots(occupier_n, PathL-1):
            yield tuple(cursor[i] + 1 for i, x in enumerate(cursor))


def insert(Dfa, InsertN, CharacterSet):
    return EdInsert(Dfa, CharacterSet, InsertN).do()

def delete(Dfa, DeleteN, CharacterSet):
    return EdDelete(Dfa, CharacterSet, DeleteN).do()

def substitute(Dfa, SubstN, ConcernedCharacterSet, SubstituteCharacterSet):
    return EdSubstitute(Dfa, ConcernedCharacterSet, SubstituteCharacterSet, SubstN).do()

def transpose(Dfa, TransposeN, ConcernedCharacterSet):
    def treat_transition(new_path, PrevStep, CurrentStep, ConcernedCharacterSet): 
        """Switch to subsequent transitions.
        
           (StartSi)--- Cs0 --->(TargetSi)--- Cs1 --->(TargetSi)
                   
        is replaced by a transition

           (StartSi)--- Cs1 --->(TargetSi)--- Cs0 --->(TargetSi)

        RETURNS: True, if something happend; False, else.
        """
        start_si, cs0  = PrevStep
        target_si, cs1 = CurrentStep
        if     cs0.has_intersection(ConcernedCharacterSet) \
           and cs1.has_intersection(ConcernedCharacterSet):
            remove0    = cs0.intersection(ConcernedCharacterSet)
            remainder0 = cs0.difference(ConcernedCharacterSet)
            remove1    = cs1.intersection(ConcernedCharacterSet)
            remainder1 = cs1.difference(ConcernedCharacterSet)
            new_cs0 = remainder0.union(remove1)
            new_cs1 = remainder1.union(remove0)
            return (start_si,  new_cs0), (target_si, new_cs1), True
        else:
            return PrevStep, CurrentStep, False

    path_list = flatten_list_of_lists(
        _generate_adapted_paths_on_pivots(Dfa, path, TransposeN, treat_transition, ConcernedCharacterSet)
        for path in Dfa.iterable_paths(1)
    )
    return DFA.from_path_list(path_list)

def _generate_adapted_paths_on_pivots(Dfa, Path, AdaptN, User_treat_transition, UserInfo):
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
                 
                2 --> bacd
                3 --> acbd
                4 --> abdc

    were a 'array[i] == 1' indicates a change is to be made at step 'i' and
    else, it is left as is. A path of N elements has N-1 steps.
    """
    L         = len(Path)
    changed_f = False
    for cursor in iterator_N_on_M_slots(AdaptN, L-1):
        if len(Path) <= 1: continue
        # cursor[i] -> position before the pivot
        operation_done_f = False
        new_path         = [ Path[0] ]
        current_step     = Path[1]
        for position, si in enumerate(Path[2:], start=2):
            prev_step    = current_step
            current_step = Path[position]
            if position - 2 in cursor:
                prev_step, \
                current_step, done_f = User_treat_transition(new_path, 
                                                             prev_step, 
                                                             current_step, UserInfo)
                operation_done_f |= done_f
            new_path.append(prev_step)
        new_path.append(current_step)

        if operation_done_f:
            changed_f = True
            yield new_path

    if not changed_f:
        yield copy(Path)

