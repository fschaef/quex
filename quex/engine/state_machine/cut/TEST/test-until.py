#! /usr/bin/env python
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

from   quex.engine.misc.interval_handling  import NumberSet
import quex.engine.state_machine.cut.until as until
import quex.input.regular_expression.engine        as     regex
from   quex.engine.state_machine.edit_distance.TEST.helper import DFA_show_test_sequence, \
                                                                  DFA_print_SequenceList

if "--hwut-info" in sys.argv:
    print "Command 'Until' match until occurence of pattern;"
    sys.exit(0)


def test(RE, Paths):
    print "____________________________________________________"
    dfa = regex.do(RE, {}).extract_sm()
    print "--- ORIGINAL: "
    print
    print RE
    print


    result = until.do(dfa)
    print "--- RESULT:"
    print
    print result
    print
    print "--- TEST SEQUENCES:"
    print 

    for seq in get_test_sequence_list(Paths):
        DFA_show_test_sequence(result, seq)

def get_test_sequence_list(Paths):
    orig = "abc"
    return   [ orig + suffix for suffix in Paths ] \
           + [ suffix        for suffix in Paths ] 

# test("y",       ["y",          "yy",   "ya",   "ay"])
# test("y|xy",    ["y",   "xy",  "yx",   "yy",   "xxy", "xyxy"])
test("r?n",    ["rrn"])
# test("y(x|y)",  ["yx",  "yy",  "xy",   "xyx",  "yxyy"])
# test("y(x|y)y", ["yxy", "yyy", "yyyy", "yyxy", "yxxy"])

