# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])
from io import StringIO
from quex.input.regular_expression.exception import RegularExpressionException

import quex.input.regular_expression.traditional_character_set as character_set
from   quex.engine.state_machine.core import DFA
from   quex.blackboard import setup as Setup
from   quex.constants  import INTEGER_MAX

Setup.set_all_character_set_UNIT_TEST()

if "--hwut-info" in sys.argv:
    print("Basics: Map character *range* to state machine")
    sys.exit(0)
    
def test(TestString):
    print("expression    = \"" + TestString + "\"")
    try:
        trigger_set = character_set.do(StringIO(TestString + "]"))
        sm          = DFA.from_character_set(trigger_set)
        print("state machine\n", sm) 
    except RegularExpressionException as x:
        print(repr(x))

test("a-z")
test("ABCDE0-9")
test("ABCD\\aE0-9")
test("A-Z\\n\\\"^CD")
test("^a-z")
test("^a")
test("^ \\n")
test("\"-\"")
test("\\xA9-\\xA9")
