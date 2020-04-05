# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

import quex.input.regular_expression.engine    as regex
import quex.engine.state_machine.check.swallow as swallow

if "--hwut-info" in sys.argv:
    print("swallow: inside A match_b")
    # print "CHOICES: True, False, Pre-Post-Contexts-True, Pre-Post-Contexts-False;"
    sys.exit(0)
    
def test(A, B):
    def __core(Pattern0, Pattern1):
        print(("Pattern A = " + Pattern0).replace("\n", "\\n").replace("\t", "\\t"))
        print(("Pattern B = " + Pattern1).replace("\n", "\\n").replace("\t", "\\t"))
        sm0 = regex.do(Pattern0, {}).extract_sm()
        sm1 = regex.do(Pattern1, {}).extract_sm()
        print("A swallows B = ", swallow.inside_A_match_B(sm0, sm1))

    print("---------------------------")
    __core(A, B)
    print()
    __core(B, A)

test("a", "a")
test("b", "ab")
test("a", "a{5}")
test("albert", "a(de)?lbert")
test("xalbert", "a(de)?lbert")
test("albertx", "a(de)?lbert")
test("(alb)|(er)", "albert")
test("albert", "a((de|com)*(lb|com)*e)+[a-z]+")
test("albert", "xa((de|com)*(lb|com)*e)+[a-z]+x")
