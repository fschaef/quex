# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
#
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

from   quex.engine.state_machine.core import *
import quex.engine.state_machine.algorithm.beautifier as beautifer
from   quex.blackboard import setup as Setup

from   copy import deepcopy

if "--hwut-info" in sys.argv:
    print("Epsilon Transitions;")
    print("CHOICES: sequence-acc, parallel-acc, repeated-acc;")
    sys.exit(0)

dfa1 = DFA()
init_si = dfa1.init_state_index

if "sequence-acc" in sys.argv:
    s0 = dfa1.add_transition(init_si, ord("a"), AcceptanceF=True)
    s1 = dfa1.add_transition(s0, ord("b"), AcceptanceF=True)

    dfa2 = deepcopy(dfa1)

    dfa2.add_epsilon_transition(s0, s1)
    dfa2.add_epsilon_transition(s1, s0)

    dfa2 = beautifer.do(dfa2)

if "parallel-acc" in sys.argv:
    s0 = dfa1.add_transition(init_si, ord("a"), AcceptanceF=True)
    s1 = dfa1.add_transition(init_si, ord("b"), AcceptanceF=True)

    dfa2 = deepcopy(dfa1)

    dfa2.add_epsilon_transition(s0, s1)
    dfa2.add_epsilon_transition(s1, s0)

    dfa2 = beautifer.do(dfa2)

if "repeated-acc" in sys.argv:
    s0  = dfa1.add_transition(init_si, ord("a"), AcceptanceF=True)
    s1  = dfa1.add_transition(s0, ord("b"), AcceptanceF=True)
    s2  = dfa1.add_transition(s1, ord("c"), init_si)

    dfa2 = deepcopy(dfa1)

    dfa2.add_epsilon_transition(s0, s1)
    dfa2.add_epsilon_transition(s1, s0)

    dfa2 = beautifer.do(dfa2)

print(dfa1)
print(dfa2)
