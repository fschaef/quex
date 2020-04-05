# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
import sys
import os
from io import StringIO
sys.path.insert(0, os.environ["QUEX_PATH"])

from quex.engine.misc.interval_handling  import Interval, NumberSet
from quex.engine.state_machine.core  import DFA
from quex.input.regular_expression.engine import _macro_parse_argument_setting
from quex.output.syntax_elements          import Argument

if "--hwut-info" in sys.argv:
    print("Section 'define': parse macro argument setting.")
    print("CHOICES: integer-good, set-good, dfa-good, miss-typed;")
    sys.exit(0)

def test(TestString, PatternDict, VariableList):
    print("_____________________________________________________________")
    print("expression:    '%s'" % TestString) 
    print("variable_list: [" + "; ".join("%s %s=%s" % (x.type, x.name, x.default) for x in VariableList) + ";]")
    print()
    try:
        result = _macro_parse_argument_setting(StringIO(TestString), 
                                               VariableList, 
                                               "unit test pattern", 
                                               PatternDict)
    except:
        return
    for name, value in sorted(result.items()):
        print("%s: {" % name)
        print("\n".join("    %s" % x for x in repr(value).split("\n")))
        print("}")
    print()

if "integer-good" in sys.argv:
    test('}',     {}, [ Argument("integer", "x", 5555) ])
    test('1}',    {}, [ Argument("integer", "x", 5555) ])
    test('}',     {}, [ Argument("integer", "x", 5555), Argument("integer", "y", 6666)])
    test('12}',   {}, [ Argument("integer", "x", 5555), Argument("integer", "y", 6666)])
    test('12 3}', {}, [ Argument("integer", "x", 5555), Argument("integer", "y", 6666)])

if "set-good" in sys.argv:
    test('}',            {}, [ Argument("set", "x", NumberSet(Interval(55,67))) ])
    test('[a-z]}',       {}, [ Argument("set", "x", NumberSet(Interval(55,67))) ])
    test('}',            {}, [ Argument("set", "x", NumberSet(Interval(55,67))), 
                               Argument("set", "y", NumberSet(Interval(11,23))) ])
    test('[a-z]}',       {}, [ Argument("set", "x", NumberSet(Interval(55,67))), 
                               Argument("set", "y", NumberSet(Interval(11,23))) ])
    test('[a-z] [A-Z]}', {}, [ Argument("set", "x", NumberSet(Interval(55,67))), 
                               Argument("set", "y", NumberSet(Interval(11,23))) ])

if "dfa-good" in sys.argv:
    SM0 = DFA.from_sequence([1])
    SM1 = DFA.from_sequence([2])
    test('}',      {}, [ Argument("dfa", "x", SM0) ])
    test('a+}',    {}, [ Argument("dfa", "x", SM0) ])
    test('}',      {}, [ Argument("dfa", "x", SM0), Argument("dfa", "y", SM1) ])
    test('a+}',    {}, [ Argument("dfa", "x", SM0), Argument("dfa", "y", SM1) ])
    test('a+ b+}', {}, [ Argument("dfa", "x", SM0), Argument("dfa", "y", SM1) ])

if "miss-typed" in sys.argv:
    SM0 = DFA.from_sequence([1])
    test('a+}',    {}, [ Argument("integer", "x", 5555) ])
    test('[a-z]}', {}, [ Argument("integer", "x", 5555) ])
    test('123}',   {}, [ Argument("set", "x", NumberSet(Interval(55,67))) ])
    test('a+}',    {}, [ Argument("set", "x", NumberSet(Interval(55,67))) ])
    test('a b}',   {}, [ Argument("set", "x", NumberSet(Interval(55,67))) ]) # One argument too much!
    #  Anything can be a DFA: 
    #         * integer: 123   triggers on three letters to acceptance.
    #         * set:     [a-z] triggers on a set to acceptance.
