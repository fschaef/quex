#! /usr/bin/env python
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

from   quex.engine.state_machine.core import *
from   quex.engine.misc.interval_handling             import NumberSet
import quex.engine.state_machine.construction.sequentialize 
import quex.engine.state_machine.algorithm.beautifier  as beautifier 
from   quex.engine.state_machine.TEST_help.some_dfas   import *

if "--hwut-info" in sys.argv:
    print "Find iterable of paths;"
    print "CHOICES: loops, sequences;"
    sys.exit(0)


def prepare(SequenceList):
    dfa = DFA()
    for sequence in SequenceList:
        character_set_sequence = [ NumberSet.from_integer(ord(x)) for x in sequence ]
        dfa.add_transition_sequence(dfa.init_state_index, 
                                    character_set_sequence)
    return beautifier.do(dfa)

def print_result(dfa, MaxLoopN):
    def str(X):
        if X is None: return "None"
        else:         return "(%s)" % ("|".join(chr(x) for x in X.iterable_integers()))

    print "#________________________________________________"
    for path in dfa.iterable_paths(MaxLoopN):
        print "-".join(str(x[1]) for x in path)

    print

if "sequences" in sys.argv:
    def test(*SequenceList):
        dfa = prepare(SequenceList)
        print_result(dfa, MaxLoopN=1)

    test("Ali")
    test("Ali", "Max")
    test("Ali", "Elli")
    test("Otto", "Otti", "Otmar", "Ot", "Oh", "O", "X")

else:
    def print_loop(dfa):
        print "#________________________________________________"
        dfa = beautifier.do(dfa)
        for n in range(4):
            print_result(dfa, MaxLoopN=n)

    dfa = DFA()
    si0 = dfa.add_transition(dfa.init_state_index, ord('a'), 
                             dfa.init_state_index, 
                             AcceptanceF=True)
    print_loop(dfa)

    dfa = DFA()
    si0 = dfa.add_transition(dfa.init_state_index, ord('a'), 
                             AcceptanceF=True)
    si1 = dfa.add_transition(si0, ord('b'), si0,
                             AcceptanceF=True)
    print_loop(dfa)
    
    dfa = DFA()
    si0 = dfa.add_transition(dfa.init_state_index, ord('a'), 
                             dfa.init_state_index, 
                             AcceptanceF=True)
    si1 = dfa.add_transition(dfa.init_state_index, ord('b'),
                             AcceptanceF=True)
    print_loop(dfa)

    si0 = dfa.add_transition(dfa.init_state_index, ord('a'), 
                             dfa.init_state_index, 
                             AcceptanceF=True)
    si1 = dfa.add_transition(dfa.init_state_index, ord('b'),
                             AcceptanceF=True)
    si2 = dfa.add_transition(si1, ord('b'), si1,
                             AcceptanceF=True)
    print_loop(dfa)
