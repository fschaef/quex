# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
import sys
import os
from io import StringIO
sys.path.insert(0, os.environ["QUEX_PATH"])

import quex.input.regular_expression.engine as core

from quex.engine.misc.interval_handling      import Interval, NumberSet
from quex.input.regular_expression.engine    import snap_set_expression
from quex.input.regular_expression.exception import *
from quex.input.regular_expression.macro     import MacroCall, \
                                                    PatternShorthand
from quex.output.syntax_elements             import Argument

from quex.blackboard import setup as Setup
Setup.buffer_limit_code = 0
Setup.path_limit_code   = 0

if "--hwut-info" in sys.argv:
    print("Replacement: Macro Calls;")
    print("CHOICES: direct, shadowed;")
    sys.exit(0)

def test(TestString, PatternDict):
    print("-------------------------------------------")
    TestString = "[:" + TestString + ":]"
    stream = StringIO(TestString)
    print("expression    = " + TestString) 
    try:
        print("character set = " + snap_set_expression(stream, PatternDict).get_string(Option="hex", NormalizeF=True))
    except RegularExpressionException as x:
        print("Expression Expansion:\n" + repr(x))


argument_list1 = [ 
    Argument("set", "X", NumberSet(Interval(55,67))), 
]
argument_list2 = [ 
    Argument("set", "X", NumberSet(Interval(55,67))), 
    Argument("set", "Y", NumberSet(Interval(11,23))) 
]
pattern_dict = {}
pattern_dict["OR"]   = PatternShorthand("OR",   MacroCall(argument_list2, "{X}|{Y}", None))
pattern_dict["ADDZ"] = PatternShorthand("ADDZ", MacroCall(argument_list1, "{X}z", None))
pattern_dict["NEST"] = PatternShorthand("NEST", MacroCall(argument_list2, "{ADDZ {OR {X} {Y}}}", None))

if "direct" in sys.argv:
    test('{OR   a b}', pattern_dict)
    test('{ADDZ a}',   pattern_dict)
    test('{NEST a b}', pattern_dict)
else:
    pattern_dict.update({
        "X": PatternShorthand("X", core.do('a', {}).extract_sm()), 
        "Y": PatternShorthand("Y", core.do('b', {}).extract_sm())
    })
    test('{OR   {X} {Y}}', pattern_dict)
    test('{ADDZ {X}}',     pattern_dict)
    test('{NEST {X} {Y}}', pattern_dict)

