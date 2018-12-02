from   quex.engine.state_machine.core import *
import quex.engine.state_machine.algorithm.beautifier  as beautifier 

def DFA_compare_path_iterables(Pi0, Pi1):
    """RETURNS: True, if both path iterables are the same; False, else.
    """
    path_list_0 = [ ":".join(repr(x[1]) for x in path) for path in Pi0 ]
    path_list_1 = [ ":".join(repr(x[1]) for x in path) for path in Pi1 ]
    return set(path_list_0) == set(path_list_1)
    
def DFA_from_SequenceList(SequenceList):
    dfa = DFA()
    for sequence in SequenceList:
        character_set_sequence = [ NumberSet.from_integer(ord(x)) for x in sequence ]
        dfa.add_transition_sequence(dfa.init_state_index, 
                                    character_set_sequence)
    return beautifier.do(dfa)

def DFA_print_SequenceList(dfa, MaxLoopN, Indent=""):
    def str_this(X):
        if X is None: return "None"
        else:         return "(%s)" % ("|".join(chr(x) for x in X.UT_iterable_integers()))

    txt = sorted(
        Indent + "-".join(str_this(x[1]) for x in path)
        for path in dfa.iterable_paths(MaxLoopN)
    )

    print "\n".join(txt)
    print

def test_EditDistance(Function, SqL, N, Cs, ExtraCs=None):
    global test_EditDistance_index
    test_EditDistance_index += 1

    print "#__ (%i) %s ____________________________________________" \
          % (test_EditDistance_index, Function.__name__)
    print "# before:"
    dfa    = DFA_from_SequenceList(SqL)
    DFA_print_SequenceList(dfa, 2, "            ")
    if not ExtraCs: result = Function(dfa, N, Cs)
    else:           result = Function(dfa, N, Cs, ExtraCs)
    print "#_______"
    print "# after:"
    DFA_print_SequenceList(result, 2, "            ")

def test_EditDistance_samples(Function, N, Cs, ExtraCs=None):
    global test_EditDistance_index 
    test_EditDistance_index = 0

    print "#________________________________________________________________"
    print "# ONE "
    print "#"
    test_EditDistance(Function, ["1"],          N, Cs, ExtraCs)
    test_EditDistance(Function, ["12"],         N, Cs, ExtraCs)
    test_EditDistance(Function, ["123"],        N, Cs, ExtraCs)
    test_EditDistance(Function, ["123", "134"], N, Cs, ExtraCs)
    test_EditDistance(Function, ["12",  "13"],  N, Cs, ExtraCs)
    test_EditDistance(Function, ["12",  "1"],   N, Cs, ExtraCs)




