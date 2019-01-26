#! /usr/bin/env python
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

from   quex.engine.misc.interval_handling  import NumberSet
import quex.engine.state_machine.algebra.complement_variants as complement_variants
import quex.input.regular_expression.engine        as     regex
from   quex.engine.state_machine.edit_distance.TEST.helper import DFA_show_test_sequence, \
                                                                  DFA_print_SequenceList

if "--hwut-info" in sys.argv:
    print "Command 'Until' match until occurence of pattern;"
    print "CHOICES: sequence, alternative, sequence-iter-overlap;"
    sys.exit(0)


def test(RE, Paths):
    print "____________________________________________________"
    dfa = regex.do(RE, {}).extract_sm()
    print "--- ORIGINAL: "
    print
    print RE
    print


    result = complement_variants.do_while(dfa)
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
    tail = "----"
    return   [ orig + suffix + tail for suffix in Paths ] \
           + [ suffix + tail        for suffix in Paths ] 

if "sequence" in sys.argv:
    test("y",  ["y",  "yy",   "ya",   "ay"])
    test("yy", ["yy", "yyy",  "yya",  "ayy"])
    test("xy", ["xy", "xyy",  "xya",  "axy"])
    test("yyy", ["yyy", "yyyy",  "yyya",  "ayyy"])
elif "alternative":
    ## test("y|x",     ["y", "x",   "xy",  "yx",   "yy",   "xxy", "xyxy"])
    ## test("y(x|y)",  ["yx", "yy", "xy",   "xyx",  "yxyy"])
    test("(x|y)z", ["xz", "yz",   "yyz", "xxz", "xyz", "zyxz", "zxyz"])

