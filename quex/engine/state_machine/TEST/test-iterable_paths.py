# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python3
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

from   quex.engine.state_machine.core import *
from   quex.engine.misc.interval_handling             import NumberSet
import quex.engine.state_machine.construction.sequentialize 
import quex.engine.state_machine.algorithm.beautifier  as beautifier 
from   quex.engine.state_machine.TEST_help.some_dfas   import *
import quex.engine.state_machine.edit_distance.TEST.helper  as helper

if "--hwut-info" in sys.argv:
    print("Find iterable of paths;")
    print("CHOICES: loops, sequences;")
    sys.exit(0)

if "sequences" in sys.argv:
    def test(*SequenceList):
        dfa = helper.DFA_from_SequenceList(SequenceList)
        helper.DFA_print_SequenceList(dfa, MaxLoopN=1)

    test("Ali")
    test("Ali", "Max")
    test("Ali", "Elli")
    test("Otto", "Otti", "Otmar", "Ot", "Oh", "O", "X")

else:
    def print_loop(dfa):
        print("#________________________________________________")
        dfa = beautifier.do(dfa)
        for n in range(4):
            helper.DFA_print_SequenceList(dfa, MaxLoopN=n)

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
