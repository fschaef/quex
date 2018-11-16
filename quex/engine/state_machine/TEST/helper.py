from   quex.engine.state_machine.core import *
import quex.engine.state_machine.algorithm.beautifier  as beautifier 

def DFA_from_SequenceList(SequenceList):
    dfa = DFA()
    for sequence in SequenceList:
        character_set_sequence = [ NumberSet.from_integer(ord(x)) for x in sequence ]
        dfa.add_transition_sequence(dfa.init_state_index, 
                                    character_set_sequence)
    return beautifier.do(dfa)

def DFA_print_SequenceList(dfa, MaxLoopN):
    def str_this(X):
        if X is None: return "None"
        else:         return "(%s)" % ("|".join(chr(x) for x in X.UT_iterable_integers()))

    print "#________________________________________________"
    for path in dfa.iterable_paths(MaxLoopN):
        print "-".join(str_this(x[1]) for x in path)

    print
