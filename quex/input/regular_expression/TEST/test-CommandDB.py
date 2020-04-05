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
    print("Very basic examples for all commands in CommandDB;")
    sys.exit(0)
    
example_db = {
   "x":            "\\x42",
   "X":            "\\X2022",
   "U":            "\\U000042",
   # Case folding, Reversion
   "C":            ["\\C{a}", "\\C(t){i}"],
   "R":            "\\R{123}",
   # Unicode Property Sets
   "P":            "\\P{Script=Arabic}",
   "N":            "\\N{LEFT-POINTING DOUBLE ANGLE QUOTATION MARK}",
   "G":            "\\G{Lu}",
   "E":            "\\E{cp037}",
   # DFA Algebra
   "Intersection": "\Intersection{[012] [1]}",
   "Union":        "\\Union{[02] [1]}",
   "Not":          "\\Not{\x42}",
   "Diff":         "\\Diff{[012] [1]}",
   "SymDiff":      "\\SymDiff{[012] [123]}",
   "Universal":    "\\Universal",
   "Empty":        "A\\Empty",
   # Helpers
   "Nothing":      "\\Nothing",
   "Any":          "\\Any",
   "Sanitize":     "\\Sanitize{\Any*}",
   "A":            "\\A{a}",
   #
   "Stem":         "\\Stem{a(b+)}",
   "Crown":        "\\Crown{ab+}",
   #
   "DNA":          "\\DNA{GATNC}",
   "RNA":          "\\RNA{GAUC}",
   #
   "TNot":         "\\TNot{abc}",
   "Prolix":       "\\Prolix{abc}",
   "InnerProlix":  "\\InnerProlix{abc}",
   #
   "Begin":        "\\Begin{123 12}",
   "End":          "\\End{123 23}",
   "In":           "\\In{123 2}",
   "NotBegin":     "\\NotBegin{123 ab3}",
   "NotEnd":       "\\NotEnd{123 1bc}",
   "NotIn":        "\\NotIn{123 a}",
   #
   "First":        "\\First{123}",
   "NotFirst":     "\\NotFirst{123}",
   #
   "CutBegin":     "\\CutBegin{123 12}",
   "CutEnd":       "\\CutEnd{123 23}",
   "LeaveBegin":   "\\LeaveBegin{123 123}",
   "LeaveEnd":     "\\LeaveEnd{123 23}",
   #
   # Edit Distance / Levenstein Distance
   "EdInsert":        "\\EdInsert{ab 2 a }",
   "EdInsertN":       "\\EdInsertN{ab 2 a }",
   "EdDelete":        "\\EdDelete{ab 2 a }",
   "EdDeleteN":       "\\EdDeleteN{ab 2 a }",
   "EdSubstitute":    "\\EdSubstitute{ab 2 a b}",
   "EdSubstituteN":   "\\EdSubstituteN{ab 2 a b }",
   "EdTranspose":     "\\EdTranspose{ab 2 a }",
   "EdTransposeN":    "\\EdTransposeN{ab 2 a }",
   "EdLevenshtein":   "\\EdLevenshtein{ab 2 a a a a  }",
   "EdPseudoDamerau": "\\EdPseudoDamerau{ab 2 a a a a b }",
}

L = max(len(x) for x in core.CommandDB)
def test(Cmd, TestString):
    if type(TestString) == list:
        for test_string in TestString: test(Cmd, test_string)
        return

    core.do(TestString, {}, AllowNothingIsNecessaryF=True)
    try: 
        core.do(TestString, {}, AllowNothingIsNecessaryF=True)
    except:
        verdict = "FAIL"
    else:
        verdict = "  OK"

    print("[%s] %s: %s\"%s\"" % (verdict, Cmd, " " * (L - len(Cmd)), TestString))


# for cmd in ("X","x"):
for cmd in sorted(core.CommandDB):
    example_txt = example_db[cmd]
    assert (isinstance(example_txt, str) and example_txt.find(cmd) != -1) \
           or all(txt.find(cmd) != -1 for txt in example_txt)
    test(cmd, example_txt)
