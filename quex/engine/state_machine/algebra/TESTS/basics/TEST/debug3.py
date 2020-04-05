# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

import quex.input.regular_expression.engine      as regex
import quex.engine.state_machine.algorithm.beautifier as beautifier
import quex.engine.state_machine.algebra.complement as complement
import quex.engine.state_machine.algebra.intersection  as intersection
import quex.engine.state_machine.algebra.union   as union
from   quex.engine.state_machine.core            import DFA
import quex.engine.state_machine.check.identity  as identity
import quex.engine.state_machine.check.superset  as superset

def test(A_str):
    print("_____________________________________________________________________")
    if isinstance(A_str, str):
        print(("A = " + A_str).replace("\n", "\\n").replace("\t", "\\t"))
        sm = regex.do(A_str, {}).extract_sm()
    else:
        sm = A_str
        print("A = ", sm)

    ## print "##sm:", sm.get_string(NormalizeF=False)
    result_1st    = complement.do(sm)
    print("complement(A):", result_1st) # .get_string(NormalizeF=False)
    result_2nd    = complement.do(result_1st)
    ## print "##2nd:", result_2nd.get_string(NormalizeF=False)
    print()
    print("union(A, complement(A)):            All  =", DFA.is_Universal(union.do([sm, result_1st])))
    print("intersection(A, complement(A)):     None =", DFA.is_Empty(intersection.do([sm, result_1st])))
    print("identity(A, complement(complement(A)):",     identity.do(sm, result_2nd))
    assert not commonality(sm, result_1st)
    assert not commonality(result_1st, result_2nd)

test('(((((((((p+)r)+i)+)p)+r)+i)+n)+|(priprin|riprin|iprin|prin|rin|in|n)+)x?')

