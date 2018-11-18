#! /usr/bin/env python
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

import quex.engine.state_machine.edit_distance.core        as ed
import quex.engine.state_machine.edit_distance.TEST.helper as helper
from   quex.engine.state_machine.core                      import *
from   quex.engine.state_machine.TEST_help.many_shapes     import *
from   quex.engine.misc.interval_handling                  import NumberSet

if "--hwut-info" in sys.argv:
    print "Detect cycles in DFA;"
    sys.exit()

dfa    = helper.DFA_from_SequenceList(["baba"])
result = ed.substitute(dfa, 1, NumberSet.from_integer(ord('b')), NumberSet.from_integer(ord('m')))

helper.DFA_print_SequenceList(result, 2)


