# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
# -*- coding: utf8 -*-
import sys
import os
from   io import StringIO
sys.path.insert(0, os.environ["QUEX_PATH"])

from quex.engine.state_machine.core       import DFA
from quex.input.regular_expression.engine import snap_character_code_iterable

if "--hwut-info" in sys.argv:
    print("Basics: Map character *string* to state machine")
    sys.exit(0)
    
def test(TestString):
    print("expression    = \"" + TestString + "\"")
    print("state machine\n", DFA.from_sequence(snap_character_code_iterable((StringIO(TestString + '"')))))

test("a-z")
test("ABCDE0-9")
test("ABCD\\aE0-9")
test("A-Z\\n^CD\\\"")
test("\\\"")
test("\\\\")
test("\\\\n")
test("ÿ")
