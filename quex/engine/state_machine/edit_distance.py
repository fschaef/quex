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

    That is, any transtion such as

               ( 0 )-- 'h' -->( 1 )

    is replaced by

               ( 0 )-- [a-z] -->( 2 )-- 'h' -->( 1 )

    If 'InsertionN' is greater than 1, more than one transition is replaced at
    a time.
    """
    def adapt(path):
        L        = len(SiList)
        insert_n = max(L-1, self.max_insertion_n)
        for cursor in iterator_N_on_M_slots(insert_n, L-1):
            # cursor[i] -> where the i-th insertion happens.
            new_path = []
            for position, si in enumerate(SiList):
                start_si      = SiList[insert_pos_index]
                target_si     = SiList[insert_pos_index+1]
                character_set = self.dfa.states[start_si].target_map[target_si]

                if position in cursor:
                    new_path.append((start_si, new_si, self.insert_character_set))
                new_path.append((new_si, target_si, character_set))

            self.path_list.append(new_path)

    def __treat_transition(path, PositionIndex):
        start_si      = SiList[PositionIndex]
        target_si     = SiList[PositionIndex+1]
        character_set = self.dfa.states[start_si].target_map[target_si]

        if position in cursor:
            path.append((start_si, new_si, self.insert_character_set))
        path.append((new_si, target_si, character_set))

    path_list = [
        adapt(path) for path in DFA.paths_without_loops_iterable()
    ]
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
    result = DeleteWalker(Dfa, N, CharacterSet).do()
    return DFA.from_path_list(result.path_list, Dfa.acceptance_state_index_list())

class InsertWalker(TreeWalker):

class DeleteWalker(TreeWalker):
    def on_path_found(self, SiList):
        L        = len(SiList)
        insert_n = max(L-1, self.max_insertion_n)
        for cursor in iterator_N_on_M_slots(insert_n, L-1):
            # cursor[i] -> where the i-th insertion happens.
            new_path = []
            for position, si in enumerate(SiList):
                start_si      = SiList[insert_pos_index]
                target_si     = SiList[insert_pos_index+1]
                character_set = self.dfa.states[start_si].target_map[target_si]

                if position in cursor:
                    new_character_set = character_set.subtract(self.delete_character_set)
                    if new_character_set.is_empty(): continue
                    new_path.append((start_si, new_si, new_character_set))
                else:
                    new_path.append((new_si, target_si, character_set))

            self.path_list.append(new_path)

class SubstituteWalker(TreeWalker):
    def on_path_found(self, SiList):
        L        = len(SiList)
        insert_n = max(L-1, self.max_insertion_n)
        for cursor in iterator_N_on_M_slots(insert_n, L-1):
            # cursor[i] -> where the i-th insertion happens.
            new_path = []
            for position, si in enumerate(SiList):
                start_si      = SiList[insert_pos_index]
                target_si     = SiList[insert_pos_index+1]
                character_set = self.dfa.states[start_si].target_map[target_si]

                if position in cursor:
                    new_character_set = self.__substitute_all(character_set)
                    if new_character_set.is_empty(): continue
                    new_path.append((start_si, new_si, new_character_set))
                else:
                    new_path.append((new_si, target_si, character_set))

            self.path_list.append(new_path)

