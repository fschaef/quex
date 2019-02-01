#! /usr/bin/env python
"""PURPOSE: Test the '\LeaveBegin' operations.

Operations an tests have been implemented, But the UTS need more work
on the details.

Also the \LeaveEnd UTs must be setup!

AUTHOR: Frank-Rene Schaefer
"""
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

import quex.input.regular_expression.engine               as regex
from   quex.engine.state_machine.core                     import DFA
from   quex.engine.state_machine.TEST_help.many_shapes    import get_sm_list, \
                                                                 get_sm_shape_by_name_with_acceptance, \
                                                                 set_unique_transition_f, \
                                                                 get_sm_shape_names_list

import quex.engine.state_machine.cut.operations_on_lexemes  as cut      
import quex.engine.state_machine.cut.operations_on_sets     as derived
from   quex.engine.state_machine.cut.TEST.common            import more_DFAs, \
                                                                   unary_checks, \
                                                                   parse_REs
import quex.engine.state_machine.algebra.union              as     union
import quex.engine.state_machine.construction.sequentialize as     sequentialize
import quex.engine.state_machine.algebra.intersection       as     intersection
import quex.engine.state_machine.check.identity             as     identity
import quex.engine.state_machine.check.superset             as     superset
import quex.engine.state_machine.algorithm.beautifier       as     beautifier
from   quex.engine.state_machine.edit_distance.TEST.helper  import DFA_print_SequenceList, \
                                                                   DFA_from_SequenceList

if "--hwut-info" in sys.argv:
    print "Leave Begin: Cut P so that it does start with Q."
    sys.exit(0)

count = 0
def test(RE0, RE1):
	global count
	count += 1
	print "___________________________________________________________"
	print "A:", RE0
	print "B:", RE1
	dfa0 = regex.do(RE0, {}, AllowNothingIsNecessaryF=True).extract_sm()
	dfa1 = regex.do(RE1, {}, AllowNothingIsNecessaryF=True).extract_sm()
	result = cut.leave_begin(dfa0, dfa1)
	print
	print "Result: "
	DFA_print_SequenceList(result, 4, Indent="   ")

test("abc",     "ab")
test("123|abc", "ab")
test("a*bc",    "ab")
test("a*bc",    "ab*")
test("ab*c",    "ab*")
test("abc*",    "ab*")
test("a*b*c*",  "ab")
test("aaabc",   "a*b")

print "<terminated: %i>" % count


