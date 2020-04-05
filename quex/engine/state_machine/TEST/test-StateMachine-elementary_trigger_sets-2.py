# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python3
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])


from quex.engine.misc.interval_handling import *
from quex.engine.state_machine.core import *
from quex.engine.state_machine.algorithm.nfa_to_dfa import _combine_all_epsilon_closures
from quex.engine.state_machine.state.target_map     import TargetMap
from quex.engine.state_machine.state.target_map_ops import get_elementary_trigger_sets

if "--hwut-info" in sys.argv:
    print("NFA: Get elementary trigger sets II")
    sys.exit(0)

# (*) Special case that caused trouble before: two states
#     trigger on the same trigger to the same target state.
sm = DFA()
sm.add_transition(36, 98, 100)
sm.add_transition(37, 98, 100)

print("states machine = ", sm)

def show(ETS):
    result = repr(ETS)
    result = result.replace("(", "[")
    result = result.replace(",)", ")")
    result = result.replace(")", "]")
    return result

def call_NEW_API(SiList, SM):
    # Adapt the configuration to fit the new function call
    # (previously the 'epsilon_closure_db' has been passed to 'get_elementary_trigger_sets')
    _combine_all_epsilon_closures(SM)
    tm = TargetMap()
    for si in SiList:
        tm.absorb_target_map(sm.states[si].target_map.get_map())
    return get_elementary_trigger_sets(tm)

# (*) compute the elementary trigger set
ets = list(call_NEW_API([36, 37], sm).items())
print("elementary trigger sets = ", show(ets))
i = 10
for target_indices, trigger_set in ets:
    i += 1
    print(trigger_set.gnuplot_string(i))


# (*) Another special case
sm = DFA()
sm.add_transition(36, Interval(98, 100), 100)
sm.add_transition(37, 98, 100)

print("states machine = ", sm)

# (*) compute the elementary trigger set
epsilon_closure_db = sm.get_epsilon_closure_db()
ets = list(call_NEW_API([36, 37], sm).items())
print("elementary trigger sets = ", show(ets))
i = 10
for target_indices, trigger_set in ets:
    i += 1
    print(trigger_set.gnuplot_string(i))
            
