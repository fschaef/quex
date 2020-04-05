# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])


from   quex.engine.state_machine.TEST_help.some_dfas     import *
from   quex.engine.state_machine.TEST_help.many_shapes   import *
           
from   quex.engine.state_machine.core                     import *
import quex.engine.state_machine.construction.repeat      as repeat
import quex.engine.state_machine.algorithm.nfa_to_dfa     as nfa_to_dfa
from   quex.engine.state_machine.edit_distance.TEST.helper import DFA_compare_path_iterables, DFA_compare_path_iterables_in_state_machines

if "--hwut-info" in sys.argv:
    print("NFA: Conversion to DFA (subset construction)")
    sys.exit(0)
    
print("_______________________________________________________________________________")
plot_txt = """

          .- 11 ->( 1 )-- 22 ->( 2 )
         /          | eps
        /           v     
     ( 0 )        ( 5 )-- 66 ->( 6 )
        \           n
         \          | eps 
          '- 33 ->( 3 )-- 44 ->( 4 )

The epsilon closures depend on the direction:
    * from 3: epsilon closure (3, 5)
    * from 1: epsilon closure (1, 5)
=> DFA_State '5' is merged into two resulting states.
"""
sm = DFA()
line(sm, sm.init_state_index, (0x11, 1), (0x22, 2))
line(sm, sm.init_state_index, (0x33, 3), (0x44, 4))
line(sm, 5,                              (0x66, 6))
line(sm, 1, (None, 5))
line(sm, 3, (None, 5))

pl0 = sm.iterable_paths(3)
dfa = nfa_to_dfa.do(sm)
pl1 = dfa.iterable_paths(3)
assert DFA_compare_path_iterables(pl0, pl1)

assert dfa.apply_sequence([0x11, 0x22]) is not None
assert dfa.apply_sequence([0x11, 0x66]) is not None
assert dfa.apply_sequence([0x11, 0x44]) is None
assert dfa.apply_sequence([0x33, 0x44]) is not None
assert dfa.apply_sequence([0x33, 0x66]) is not None
assert dfa.apply_sequence([0x33, 0x22]) is None
print(plot_txt)
print(dfa.get_string(NormalizeF=True, Option="hex"))

print("_______________________________________________________________________________")
plot_txt = """

        ( 1 )-- 22 --->( 2 )-- 33 --->( 3 )-- 55 --->( 5 )
          n    .<- 33 --'     
          | .--'           
        ( 0 )-- eps -->( 4 )-- 66 --->( 6 )

DFA_State '4' is be joined into epsilon closure with '0' from beginning.  Later,
when it is detected that '2' triggers on the same trigger set to '0' and '3',
'0' joined with '3'.
"""
sm = DFA()
line(sm, sm.init_state_index, (0x11, 1), (0x22, 2), (0x33, 3), (0x55, 5))
line(sm, sm.init_state_index, (None, 4))
line(sm, 2, (0x33, sm.init_state_index))
line(sm, 4, (0x66, 6))

pl0 = sm.iterable_paths(3)
dfa = nfa_to_dfa.do(sm)
pl1 = dfa.iterable_paths(3)
assert DFA_compare_path_iterables(pl0, pl1)
print(plot_txt)
print(dfa.get_string(NormalizeF=True, Option="hex"))

print("_______________________________________________________________________________")
plot_txt = """

          .---- 11 ---->( 1 )-- 44 --->(( 2 ))
          |               ^    
          |               |       State '3' is combined with '4', because it is 
          |               33      reached by the same trigger '22'. Then, '0' and 
          |               |       '1' need to be combined. However, in that case,
        ( 0 )---- 22 -->( 3 )     it must be sure, that they are combined into
          ^  '.                   as 'cloned' states. No re-transtion to '0' can be
          |    '- 22 -->( 4 )     may be done.
          |               |
          '---- 33 -------'
"""
sm = DFA()
line(sm, sm.init_state_index, (0x11, 1), (0x44, 2))
line(sm, sm.init_state_index, (0x22, 3), (0x33, 1))
line(sm, sm.init_state_index, (0x22, 4), (0x33, sm.init_state_index))
sm.states[2].set_acceptance(True)

path_list = [
    [0x11, 0x44],
    [0x22, 0x33, 0x44],
    [0x22, 0x33, 0x11, 0x44],
    [0x22, 0x33, 0x22, 0x33, 0x44],
    [0x22, 0x33, 0x22, 0x33, 0x11, 0x44],
]

dfa = nfa_to_dfa.do(sm.clone())
## Not testable, for the moment:
### assert DFA_compare_path_iterables_in_state_machines(sm, dfa, 3)

print(plot_txt)
print(dfa.get_string(NormalizeF=True, Option="hex"))

for path in path_list:
   print("[%i] %s" % (dfa.apply_sequence(path) is not None, ".".join("0x%X" % p for p in path)))

print("_______________________________________________________________________________")
plot_txt = """

          .---- 11 ---->( 1 )-- 44 --->(( 2 ))
          |               ^    
          |               |       State '3' is combined with '4', because it is 
          |               33      reached by the same trigger '22'. Then, '0' and 
          |               |       '1' need to be combined. However, in that case,
        ( 0 )---- 22 -->( 3 )     it must be sure, that they are combined into
          ^  '.                   as 'cloned' states. No re-transtion to '0' can be
          |    '- 22 -->( 4 )     may be done.
          |               |
          '---- 33 -------'
"""
sm = DFA()
line(sm, sm.init_state_index, (0x11, 1), (0x44, 2))
line(sm, sm.init_state_index, (0x22, 3), (0x33, 1))
line(sm, sm.init_state_index, (0x22, 4), (0x33, sm.init_state_index))
sm.states[2].set_acceptance(True)

path_list = [
    [0x11, 0x44],
    [0x22, 0x33, 0x44],
    [0x22, 0x33, 0x11, 0x44],
    [0x22, 0x33, 0x22, 0x33, 0x44],
    [0x22, 0x33, 0x22, 0x33, 0x11, 0x44],
]

dfa = nfa_to_dfa.do(sm)
print(plot_txt)
print(dfa.get_string(NormalizeF=False, Option="hex"))

for path in path_list:
   print("[%i] %s" % (dfa.apply_sequence(path) is not None, ".".join("0x%X" % p for p in path)))

