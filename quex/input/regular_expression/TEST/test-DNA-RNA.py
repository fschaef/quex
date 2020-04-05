# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
# vim:fileencoding=utf8 
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

import quex.input.regular_expression.engine as core
from   quex.input.regular_expression.exception import RegularExpressionException
from   quex.blackboard import setup as Setup
from   quex.constants  import INTEGER_MAX
Setup.set_all_character_set_UNIT_TEST()
Setup.buffer_limit_code = -1
Setup.path_limit_code   = -1

if "--hwut-info" in sys.argv:
    print("DNA/RNA Nomenclature for incompletely specified bases;")
    print("CHOICES: DNA, RNA;")
    sys.exit(0)
    
def test(TestString):
    print("-------------------------------------------------------------------")
    print("expression    = \"" + TestString + "\"")

    try: 
        sm = core.do(TestString, {}, AllowNothingIsNecessaryF=True)
        print("state machine\n", sm) 

    except RegularExpressionException as x:
        print(x._message)
    except:
        pass

if "DNA" in sys.argv:
    test("\\DNA{GATC}")
    test("\\DNA{RYMKSWHBVDN}")
    test("\\DNA{gatc}")            # ERROR
    test("\\DNA{rymkswhbvdn}")     # ERROR
    test("\\DNA{U}")               # ERROR
    test("\\DNA{X}")               # ERROR
else:
    test("\\RNA{GAUC}")
    test("\\RNA{RYMKSWHBVDN}")
    test("\\RNA{gatc}")            # ERROR
    test("\\RNA{rymkswhbvdn}")     # ERROR
    test("\\RNA{T}")               # ERROR
    test("\\RNA{X}")               # ERROR
    
