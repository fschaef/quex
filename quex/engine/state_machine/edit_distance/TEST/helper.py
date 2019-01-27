from   quex.engine.state_machine.core import *
import quex.engine.state_machine.algorithm.beautifier  as beautifier 

def DFA_compare_path_iterables_in_state_machines(Sm0, Sm1, N):
    paths_0 = [[step[1] for step in path[1:]] for path in Sm0.iterable_paths(N) ]
    paths_1 = [[step[1] for step in path[1:]] for path in Sm1.iterable_paths(N) ]

    for path in paths_1:
        print "path:", _repr_sequence(path)

    def _check(Name, Sm, PathSet):
        for path in PathSet:
            if not Sm.match_NumberSet_sequence(path):
                print "#Sm0:", Sm0.get_string(Option="hex", NormalizeF=False)
                print "#Sm1:", Sm1.get_string(Option="hex", NormalizeF=False)
                print "#Not in Sm%s: %s" % (Name, _repr_sequence(path))
                assert False


    _check("0", Sm0, paths_1)
    _check("1", Sm1, paths_0)
            
def _repr_sequence(Sequence):
    return ":".join(x.get_string("hex") for x in Sequence)

def _repr(Path):
    return ":".join(repr(x[1]) for x in Path)

def DFA_compare_path_iterables(Pi0, Pi1):
    """RETURNS: True, if both path iterables are the same; False, else.
    """
    def _print_set(Name, PS):
        print "#path_set:", Name
        for path in sorted(PS):
            print "    " + path

    path_set_0 = set(_repr(path) for path in Pi0)
    path_set_1 = set(_repr(path) for path in Pi1)

    if path_set_0 == path_set_1: return True

    _print_set("#path_set_0:", path_set_0)
    _print_set("#path_set_1:", path_set_1)
    print "#symdiff:", path_set_0.symmetric_difference(path_set_1)
    
    only_in_0 = [ path for path in Pi0 if _repr(path) not in path_set_1 ]
    only_in_1 = [ path for path in Pi1 if _repr(path) not in path_set_0 ]

    print "#only_in_1:", only_in_1
    print "#only_in_0:", only_in_0
    assert False
    
def DFA_from_SequenceList(SequenceList):
    dfa = DFA()
    for sequence in SequenceList:
        character_set_sequence = [ NumberSet.from_integer(ord(x)) for x in sequence ]
        dfa.add_transition_sequence(dfa.init_state_index, 
                                    character_set_sequence)
    return beautifier.do(dfa)

def DFA_print_SequenceList(dfa, MaxLoopN, Indent="", SetF=False):
    def str_char(C):
        if C > 0 and C < 0xFFFF: return eval("u'\U%08X'" % C)
        else:           return "\\x%04X" % C
    def str_this(X):
        if X is None: 
            return "None"
        elif X.has_size_one(): 
            content = "%s" % str_char(X.get_the_only_element())
        elif SetF:
            content = "%s" % X.get_utf8_string()
        else:         
            content = "%s" % ("|".join(str_char(x) for x in X.UT_iterable_integers()))
        return "(%s)" % content

    txt = sorted(
        Indent + "-".join(str_this(x[1]) for x in path)
        for path in dfa.iterable_paths(MaxLoopN)
    )

    print "\n".join(txt)
    print

def DFA_show_test_sequence(dfa, TestSeq):
    """Print test sequence, step along and show where acceptance
       happened, and where the analysis stopped.
    """
    print 
    print "    " + "|" + "|".join(x for x in TestSeq) + "|"
    state = dfa.get_init_state()
    last_acceptance_step_i = -1
    if state.is_acceptance(): 
        last_acceptance_step_i = 0
    for i, x in enumerate(TestSeq, start=1):
        next_si = state.target_map.get_resulting_target_state_index(ord(x))
        if not next_si: break
        state = dfa.states[next_si]
        if state.is_acceptance(): 
            last_acceptance_step_i = i

    def marker(k):
        if k == last_acceptance_step_i: return "A"
        elif k == i:                    return "^"
        else:                           return " "

    print "    " + " ".join("%s" % marker(k) for k, x in enumerate(TestSeq + " "))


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




