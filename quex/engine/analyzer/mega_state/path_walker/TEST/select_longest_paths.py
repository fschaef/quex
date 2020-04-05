# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
import sys
import os
from   copy import deepcopy
sys.path.insert(0, os.environ["QUEX_PATH"])


from   quex.engine.misc.interval_handling    import *
import quex.engine.state_machine.core   as     core
from   quex.engine.analyzer.state.core  import FSM_State
from   quex.engine.analyzer.mega_state.path_walker.core   import select
from   quex.engine.analyzer.mega_state.path_walker.path   import CharacterPath, CharacterPathStep
from   quex.engine.analyzer.state.transition_map                import TransitionMap              
import quex.engine.analyzer.engine_supply_factory      as     engine

if "--hwut-info" in sys.argv:
    print("Paths: select;")
    print("CHOICES: 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11a, 11b, 12;")
    sys.exit(0)
    
class MiniPath:
    def __init__(self, StateIndexSequence):
        self.step_list = [
            CharacterPathStep(state_index, ord('a'))
            for state_index in StateIndexSequence[:-1]
        ]
        self.step_list.append(CharacterPathStep(StateIndexSequence[-1], None))

    def implemented_state_index_set(self):
        return set(x.state_index for x in self.step_list[:-1])

    def state_index_set(self):
        return set(x.state_index for x in self.step_list)

    def state_index_set_size(self):
        return len(self.step_list)

def get_path_list(PlainLists):
    return [ MiniPath([int(x) for x in sequence]) for sequence in PlainLists ]

def test(*PlainLists):
    path_list = get_path_list(PlainLists)
    print("_________________________________________________________")
    backup = deepcopy(path_list)
    __test(path_list)
    print("REVERSE__________________________________________________")
    backup.reverse()
    __test(backup)

def __test(path_list):
    print()
    print("BEFORE:")
    for i, path in enumerate(path_list):
        print("  ", i, [x.state_index for x in path.step_list])

    path_list = select(path_list)

    print("AFTER:")
    for i, path in enumerate(path_list):
        print("  ", i, [x.state_index for x in path.step_list])
    print()


if "0" in sys.argv:
    test([1, 2, 3],
         [4, 2, 3])

elif "1" in sys.argv:
    test([1, 2, 3],
         [6, 2, 4, 5])

elif "2" in sys.argv:
    print("## End states may appear in other paths without contradiction.")
    test([1, 2, 4],
         [3, 4, 5, 6])

elif "3" in sys.argv:
    test([1, 2, 3],
         [1, 2],
         [2, 3, 4])

elif "4" in sys.argv:
    test([1, 2, 3],
         [1, 2, 4, 5],
         [2, 3, 4],
         [1, 2])

elif "5" in sys.argv:
    test([1, 2, 3],
         [1, 4])

elif "6" in sys.argv:
    test([1, 2, 3],
         [2, 3])
elif "7" in sys.argv:
    test([1, 2, 3],
         [1, 2])
elif "8" in sys.argv:
    test([1, 2, 3],
         [1, 2],
         [2, 3])
elif "9" in sys.argv:
    test([1, 2, 3],
         [1, 2, 3])
elif "10" in sys.argv:
    test([1, 2, 3],
         [2, 3, 4])
elif "11a" in sys.argv:
    test([1, 2, 3],
         [1, 2],
         [2, 3, 4])
elif "11b" in sys.argv:
    test([1, 2, 3],
         [2, 3, 4],
         [1, 2])
elif "12" in sys.argv:
    test([1, 2, 3, 4],
         [2, 3])
