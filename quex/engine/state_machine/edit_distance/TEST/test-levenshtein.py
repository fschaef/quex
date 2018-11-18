#! /usr/bin/env python
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

import quex.engine.state_machine.edit_distance.levenshtein as levenshtein
import quex.engine.state_machine.edit_distance.TEST.helper as helper
from   quex.engine.misc.interval_handling                  import NumberSet

if "--hwut-info" in sys.argv:
    print "Edit Distance: Levenshtein Automaton;"
    print "CHOICES: Sequences;"
    sys.exit()

all_set = NumberSet.from_range(ord('1'), ord('4'))

dfa = helper.DFA_from_SequenceList(["12"])
result = levenshtein.do(dfa, 1, all_set, all_set, all_set, all_set)
print result
print "#--"
helper.DFA_print_SequenceList(result, 3)
print "#--"
