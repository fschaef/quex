from   quex.engine.state_machine.core import *
import quex.engine.state_machine.algorithm.beautifier  as beautifier 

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

    for path in dfa.iterable_paths(MaxLoopN):
        print Indent + "-".join(str_this(x[1]) for x in path)

    print

def test_EditDistance(Function, SqL, N, Cs):
    print "#__ %s ____________________________________________" % Function.__name__
    print "# BEFORE:"
    dfa    = DFA_from_SequenceList(SqL)
    DFA_print_SequenceList(dfa, 2, "        ")
    result = Function(dfa, N, Cs)
    print "#_______"
    print "# AFTER:"
    DFA_print_SequenceList(result, 2, "        ")

def test_EditDistance_samples(Function):
    a_set    = NumberSet.from_integer(ord('a'))
    all_set  = NumberSet.from_range(ord('a'), ord('c'))

    print "#----------------------------------------------------------------"
    print "# ONE -----------------------------------------------------------"
    print "#----------------------------------------------------------------"
    test_EditDistance(Function, ["baba"], 1,         a_set)
    test_EditDistance(Function, ["baba", "mama"], 1, a_set)
    test_EditDistance(Function, ["baba", "bla"], 1,  a_set)
    test_EditDistance(Function, ["baba", "a"], 1,    a_set)

    print "#----------------------------------------------------------------"
    print "# ALL -----------------------------------------------------------"
    print "#----------------------------------------------------------------"
    test_EditDistance(Function, ["baba"], 1,         all_set)
    test_EditDistance(Function, ["baba", "mama"], 1, all_set)
    test_EditDistance(Function, ["baba", "bla"], 1,  all_set)
    test_EditDistance(Function, ["baba", "a"], 1,    all_set)



