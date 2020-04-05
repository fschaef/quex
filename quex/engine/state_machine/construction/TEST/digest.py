# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
#
# TEST: Test several operations, that they digest input DFAs properly.
#
# Ensure, for all related operations that:
#
#      (1) They leave the input DFAs untouched.
#      (2) The result is isolated from its input DFAs.
#______________________________________________________________________________
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

from   quex.engine.state_machine.core import *
import quex.engine.state_machine.construction.parallelize   as     parallelize 
import quex.engine.state_machine.algebra.union              as     union
import quex.engine.state_machine.algebra.intersection       as     intersection
import quex.engine.state_machine.algebra.complement         as     complement
from   quex.engine.state_machine.check.identity             import do as identity 
# print("recursionlimit:", sys.getrecursionlimit())

from   quex.engine.state_machine.algebra.TESTS.helper       import __dfa_list


from   quex.blackboard import setup as Setup
from   copy import deepcopy


if "--hwut-info" in sys.argv:
    print("Digest: Operations do not influence Operands;")
    sys.exit(0)

dfa_list_copy = deepcopy(__dfa_list)
count = 0

def test(Name, function):
    print("--( %s and complement )--------" % Name)
    sm = function(dfa_list_copy)
    # Ensure operation did not effect operands
    assert all(identity(dfa0, dfa1) for dfa0, dfa1 in zip(__dfa_list, dfa_list_copy))

    # Modify the result
    for state in sm.states.values():
        state.target_map.clear()

    # Ensure that modification to result did not influence operands
    assert all(identity(dfa0, dfa1) for dfa0, dfa1 in zip(__dfa_list, dfa_list_copy))

    # Perform compelemt on complete
    sm_copy = deepcopy(sm)
    sm_c    = complement.do(sm_copy)
    assert identity(sm, sm_copy)

    global count
    count += len(__dfa_list)
    print("<ok>")

def test_complement():
    print("--( only complement )--------")
    for dfa, dfa_copy in zip(__dfa_list, dfa_list_copy):
        dfa_c = complement.do(dfa)
        # Ensure operation did not effect operands
        assert identity(dfa, dfa_copy) 

        # Modify the result
        for state in dfa_c.states.values():
            state.target_map.clear()

        # Ensure that modification to result did not influence operands
        assert identity(dfa, dfa_copy) 

        global count
        count += 1
    print("<ok>")

test("parallelize",  parallelize.do)
test("intersection", intersection.do)
test("union",        union.do)
test_complement()
print("<terminated %s>" % count)
