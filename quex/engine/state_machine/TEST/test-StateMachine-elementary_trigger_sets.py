# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python3
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])
from operator import itemgetter


from quex.engine.state_machine.algorithm.nfa_to_dfa import _combine_all_epsilon_closures
from quex.engine.state_machine.state.target_map     import TargetMap
from quex.engine.state_machine.state.target_map_ops import get_elementary_trigger_sets
from quex.engine.state_machine.core import *

if "--hwut-info" in sys.argv:
    print("NFA: Get elementary trigger sets (target index --> trigger sets)")
    sys.exit(0)

def call_NEW_API(SiList, SM):
    # Adapt the configuration to fit the new function call
    # (previously the 'epsilon_closure_db' has been passed to 'get_elementary_trigger_sets')
    _combine_all_epsilon_closures(SM)
    tm = TargetMap()
    for si in SiList:
        tm.absorb_target_map(sm.states[si].target_map.get_map())
    return get_elementary_trigger_sets(tm)

# (*) create a couple of number sets and put them as triggers to four 
#     different target states
sm = DFA()
sm.add_transition(10,
                  NumberSet(Interval(0, 10)).union(Interval(20, 30)).union(Interval(40, 50)),
                  1)
sm.add_transition(10,
                  NumberSet(Interval(5, 10)).union(Interval(21, 29)),
                  2)
sm.add_transition(10,
                  NumberSet(Interval(11, 20)).union(Interval(22, 23)).union(Interval(50, 60)),
                  3)
sm.add_transition(10,
                  NumberSet(Interval(35, 42)),
                  4)

sm.create_new_state(StateIdx=1)
sm.create_new_state(StateIdx=2)
sm.create_new_state(StateIdx=3)
sm.create_new_state(StateIdx=4)

print("# in gnuplot: plot [0:70] \"tmp\" w l") 

for key, trigger_set in list(sm.states[10].target_map.get_map().items()):
    print(trigger_set.gnuplot_string(key))

# (*) compute the elementary trigger set
epsilon_closure_db = sm.get_epsilon_closure_db()
ets = list(call_NEW_API([10], sm).items())
i = 10
for target_indices, trigger_set in sorted(ets, key=itemgetter(0)):
    i += 1
    print(trigger_set.gnuplot_string(i))
