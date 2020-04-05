# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python3
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])


from quex.engine.state_machine.core import *
from quex.engine.analyzer.state.transition_map import TransitionMap
from quex.constants                 import E_StateIndices

if "--hwut-info" in sys.argv:
    print("DFA: Get Trigger Map (intervals --> target states)")
    sys.exit(0)

def test(state):
    # (*) compute the trigger map
    tm = TransitionMap.from_TargetMap(state.target_map)
    # (*) print the trigger map entries
    for trigger_interval, target_index in tm:
        if target_index is None or target_index == E_StateIndices.DROP_OUT:
            print(trigger_interval.gnuplot_string(-1) + "\n")
        else:   
            print(trigger_interval.gnuplot_string(target_index) + "\n")


# (*) create a couple of number sets and put them as triggers to four 
#     different target states
print("#---------------------------------------------------------------------------------------")
s = DFA_State()
s.add_transition(NumberSet(Interval(0, 10)).union(Interval(20, 30)).union(Interval(40, 50)), 1)
s.add_transition(NumberSet(Interval(10, 15)).union(Interval(31, 40)), 2)
s.add_transition(NumberSet(Interval(15, 16)).union(Interval(17, 18)), 2)
s.add_transition(NumberSet(Interval(55, 60)), 3)
s.add_transition(NumberSet(Interval(60,61)), 4)

print("# in gnuplot: plot [0:70] \"tmp\" w l") 
test(s)

# (*) special case that appeared during other unit test: only two intervals
#     are intermediate 'empty intervals' propperly dealt with?    
print("#---------------------------------------------------------------------------------------")
s = DFA_State()
s.add_transition(NumberSet([Interval(45, 46), Interval(47, 48)]), 1)
test(s)

print("#---------------------------------------------------------------------------------------")
s = DFA_State()
s.add_transition(NumberSet(Interval(46, 47)), 1)
s.add_transition(NumberSet(Interval(48, 49)), 1)
test(s)
        
print("#---------------------------------------------------------------------------------------")
# (*) special case: only one interval at all
s = DFA_State()
s.add_transition(NumberSet(Interval(46, 47)), 1)
test(s)
    
