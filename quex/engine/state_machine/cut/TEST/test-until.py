#! /usr/bin/env python
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

from   quex.engine.misc.interval_handling  import NumberSet
import quex.engine.state_machine.cut.until as until
import quex.input.regular_expression.engine        as     regex
from   quex.engine.state_machine.edit_distance.TEST.helper import DFA_show_test_sequence

if "--hwut-info" in sys.argv:
    print "Complement Begin: Cut patterns from P that contain Q."
    print "CHOICES: 0, 1, 2, 3, 4, 5;"
    sys.exit(0)


def test(RE, TestSequenceList):
    print "----------------------------------------------------"
    dfa = regex.do(RE, {}).extract_sm()
    result = until.do(dfa)
    print "#result:", result

    for seq in TestSequenceList:
        DFA_show_test_sequence(result, seq)


## test(["b"])
## test(["b",  "y"])
## test(["bc", "xy"])
## test(["bc"])
test("y|xy", ["abc", "y", "yx", "ay", "ax", "axy"])

