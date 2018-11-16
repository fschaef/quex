#! /usr/bin/env python
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

from   quex.engine.state_machine.core                  import *
import quex.engine.state_machine.edit_distance         as ed
import quex.engine.state_machine.TEST.helper           as helper
from   quex.engine.state_machine.TEST_help.many_shapes import *
from   quex.engine.misc.interval_handling              import NumberSet

if "--hwut-info" in sys.argv:
    print "Detect cycles in DFA;"
    sys.exit()

dfa    = helper.DFA_from_SequenceList(["12"])
result = ed.insert(dfa, 1, NumberSet.from_integer(ord('a')))

print result.get_string(NormalizeF=False)
helper.DFA_print_SequenceList(result, 2)


