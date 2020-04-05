# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
# PURPOSE: Testing massive Events that cause NFA-to-DFA actions.
#
# If handled recursively with a function call stack the unit tests of this
# file are most likeley to cause an exception. When the recursion is implemented
# as an iteration, such as with 'TreeWalker' or 'TreeIterator', these issues
# do not occur. 
#
# The nominal results of these tests is '<terminated>' instead of some
# exception being thrown.
#
# AUTHOR: Frank-Rene Schaefer
#______________________________________________________________________________
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])


from   quex.engine.state_machine.TEST_help.some_dfas  import *
from   quex.engine.state_machine.core                 import *
import quex.engine.state_machine.index                as state_machine_index 
import quex.engine.state_machine.construction.repeat  as repeat
import quex.engine.state_machine.algorithm.nfa_to_dfa as nfa_to_dfa

if "--hwut-info" in sys.argv:
    print("NFA: Conversion to DFA (subset construction)")
    print("CHOICES: Epsilon, AmbigousTarget;")
    sys.exit(0)
    
while state_machine_index.get() < 10000:
    pass

def test(sm, PrintF=True):
    print("state number:", len(sm.states))

    sys.setrecursionlimit(40)
    dfa = nfa_to_dfa.do(sm)

    print("result:")
    if PrintF: print(dfa)
    else:      print("states: ", len(dfa.states))


if "Epsilon" in sys.argv:

    # Linear: _________________________________________________________________
    #
    sm = DFA()
    si = sm.init_state_index     
    for i in range(2):
        si = sm.add_epsilon_transition(si)
    sm.add_transition(si, ord('a'), AcceptanceF=True)

    test(sm)

    # Tree: ___________________________________________________________________
    #
    sm     = DFA()
    si     = sm.init_state_index     
    trigger = 0
    worklist = [(si, 0)] # (state index from where to branch, depth)
    while worklist:
        si, depth = worklist.pop()
        s0 = sm.add_epsilon_transition(si)
        s1 = sm.add_epsilon_transition(si)
        if depth < 10:
            worklist.append((s0, depth+1))
            worklist.append((s1, depth+1))
        else:
            sm.add_transition(s0, trigger % 10, AcceptanceF=True); trigger += 1
            sm.add_transition(s1, trigger % 10, AcceptanceF=True); trigger += 1

    test(sm)

if "AmbigousTarget" in sys.argv:

    # Fork: ___________________________________________________________________
    #
    #        .- a -->( )---- b ---->( )---- c ---->( ) ....
    #     .-'
    #   ( )---- a -->( )---- b ---->( )---- c ---->( ) ....
    #     '-.
    #        '- a -->( )---- b ---->( )---- c ---->( ) ....
    #
    sm = DFA()
    init_si = sm.init_state_index     
    pike_head_list = [
        sm.add_transition(init_si, ord('a')) for i in range(1000)
    ]
    for si in pike_head_list:
        si = sm.add_transition(si, ord('b'))
        si = sm.add_transition(si, ord('c'))
        si = sm.add_transition(si, ord('d'))
        si = sm.add_transition(si, ord('e'))
        sm.add_transition(si, ord('f'), AcceptanceF=True)

    test(sm)

    # Inverse Tree: ____________________________________________________
    #
    #        .- a -->( )----- b --->( )---- c ---->( ) ....
    #     .-'           '.          .'
    #   ( )               '.-- b --:
    #     '-.           .-'         '.
    #        '- a -->( )----- b --->( )...
    #
    sm      = DFA()
    si      = sm.init_state_index     
    si0 = sm.add_transition(sm.init_state_index, ord('a'))
    si1 = sm.add_transition(sm.init_state_index, ord('a'))
    worklist = [(si0, si1, 0)] 
    while worklist:
        si0, si1, depth = worklist.pop()
        depth += 1
        if depth < 1000:
            target0_si = sm.add_transition(si0, ord('a') + depth)
            sm.add_transition(si1, ord('a') + depth, target0_si)

            target1_si = sm.add_transition(si0, ord('a') + depth)
            sm.add_transition(si1, ord('a') + depth, target1_si)

            worklist.append((target0_si, target1_si, depth))
        else:
            sm.add_transition(si0, ord('a') + depth, AcceptanceF=True)
            sm.add_transition(si1, ord('a') + depth, AcceptanceF=True)

    test(sm, PrintF=False)



