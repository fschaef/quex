# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
import sys
import test_NumberSet_base

if "--hwut-info" in sys.argv:
    print("NumberSet: Union")
    sys.exit(0)

def the_union(Comment, A, B):
    print("#\n#" + Comment)
    print("#  A          = " + repr(A))
    print("#  B          = " + repr(B))
    result = A.union(B)
    result.assert_consistency()
    print("#  union(A,B) = " + repr(result))
    result = B.union(A)
    result.assert_consistency()
    print("#  union(B,A) = " + repr(result))


test_NumberSet_base.do("UNION", the_union)
