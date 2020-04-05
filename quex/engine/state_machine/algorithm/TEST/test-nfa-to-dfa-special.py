# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])


from   quex.engine.state_machine.core import *
import quex.engine.state_machine.construction.repeat  as repeat 
import quex.engine.state_machine.algorithm.nfa_to_dfa as nfa_to_dfa 
from   quex.engine.state_machine.edit_distance.TEST.helper import DFA_compare_path_iterables
import quex.input.regular_expression.engine           as core

if "--hwut-info" in sys.argv:
    print("NFA: Conversion to DFA - Special Case")
    sys.exit(0)

def test(RE):
    print("-------------------------------------------------------------------------------")
    print("## RE:", RE)
    result = core.do(RE, {}).extract_sm()
    pi0    = result.iterable_paths(3)
    ## print "## DFA:", result
    ## result = repeat.do(result, 1)
    print("## RE+ (repetition):", result.get_string(NormalizeF=True))
    ## print result.get_graphviz_string(NormalizeF=False) 
    result = nfa_to_dfa.do(result)
    pi1    = result.iterable_paths(3)
    assert DFA_compare_path_iterables(pi0, pi1)
    print("## NFA-to-DFA:")
    print(result.get_string(NormalizeF=True))
    ## print result.get_graphviz_string() 
    ## print "## Hopcroft:" 
    ## print result
    ## print result.get_graphviz_string() 

test('1+a*')
test('1+[a-z]*')
test('[A-Z]*1+[a-z]*')
