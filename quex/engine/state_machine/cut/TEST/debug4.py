# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

import quex.input.regular_expression.engine             as regex
import quex.engine.state_machine.cut.operations_on_sets as derived
import quex.engine.state_machine.algebra.union          as union
import quex.engine.state_machine.algebra.intersection   as intersection
import quex.engine.state_machine.check.identity         as identity
import quex.engine.state_machine.check.superset         as superset
import quex.engine.state_machine.algorithm.beautifier   as beautifier

if "--hwut-info" in sys.argv:
    print("Complement Begin: Cut patterns from P that contain Q.")
    print("CHOICES: 0, 1, 2, 3, 4, 5;")
    sys.exit(0)

def clean(SM):
    result = beautifier.do(SM)
    result.clean_up()
    return result
    
def test(Original, Cutter):
    print(("Original = " + Original).replace("\n", "\\n").replace("\t", "\\t"))
    print(("Cutter   = " + Cutter).replace("\n", "\\n").replace("\t", "\\t"))
    orig   = regex.do(Original, {}).extract_sm()
    cutter = regex.do(Cutter, {}).extract_sm()
    #print orig.get_string(NormalizeF=False)
    #print cutter.get_string(NormalizeF=False)
    result = clean(derived.not_in(orig, cutter))
    print()
    if False:
        if not result.is_Empty():
            print("superset(Original, result):           %s" % superset.do(orig, result))
        if not result.is_Empty():
            tmp = clean(intersection.do([cutter, result]))
            print("intersection(Cutter, result) is None: %s" % tmp.is_Empty())
        tmp = clean(union.do([orig, result]))
        print("union(Original, result) == Original:  %s" % identity.do(tmp, orig))
        print()
    print("result = ", result.get_string(NormalizeF=True))

    assert_considerations(orig, cutter, result)

def assert_considerations(A, B, result):
    print("#A:",      A)
    print("#result:", result)
    print("#_____")
    union_result = union.do([result, A])
    print("#_____")
    print("#union:", union_result)
    assert identity.do(union.do([result, A]), A)

test('[01]+', '0')

