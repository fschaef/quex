# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
import os
import sys
sys.path.insert(0, os.environ["QUEX_PATH"])
from quex.engine.state_machine.core                 import DFA
from quex.engine.state_machine.algebra.union        import do as union 
from quex.engine.misc.interval_handling             import NumberSet, NumberSet_All
from quex.engine.state_machine.algorithm.nfa_to_dfa import do as nfa_to_dfa
from quex.engine.state_machine.algorithm.hopcroft_minimization import do as hopcroft_minimization

nfa = DFA()
si_3  = 10000
si_2  = 10001
si_2b = 10001
si_1  = 10003
nfa.states[nfa.init_state_index].target_map.add_epsilon_target_state(si_3)
nfa.states[nfa.init_state_index].target_map.add_epsilon_target_state(si_1)
nfa.add_transition(si_1, NumberSet.from_integer(ord('a')), si_2)
nfa.add_transition(si_1, NumberSet.from_integer(ord('b')), si_2b)
nfa.add_transition(si_3, NumberSet_All(), si_3)
nfa.states[si_2b].set_acceptance(True)
nfa.states[si_3].set_acceptance(True)

## print "#NFA:"
## print nfa
## print "#DFA:"
dfa = hopcroft_minimization(nfa_to_dfa(nfa))
print(dfa.get_string(NormalizeF=False))

