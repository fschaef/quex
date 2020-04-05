# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
#
# PURPOSE: Test functions that do 'up to' N operations instead of 
#          exactly 'N' operations. For 'Insert', 'Delete', and 'Substitute'
#          this is achieved by restricted 'Levenshtein'.
#______________________________________________________________________________
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

from   quex.engine.misc.interval_handling                    import NumberSet
import quex.engine.state_machine.algebra.intersection        as     intersection
import quex.engine.state_machine.check.identity              as     identity
import quex.engine.state_machine.check.superset              as     superset
import quex.engine.state_machine.algebra.union               as     union
import quex.engine.state_machine.edit_distance.core          as     ed
import quex.engine.state_machine.edit_distance.transposition as     transposition
import quex.engine.state_machine.edit_distance.TEST.helper   as     helper
from   quex.engine.state_machine.TEST_help.many_shapes       import get_sm_list

if "--hwut-info" in sys.argv:
    print("Up-to 'N' operations;")
    print("CHOICES: insert, delete, substitute, transpose;")
    print("SAME;")
    sys.exit()

if "insert" in sys.argv:
    def upto_n(dfa, N, Cs0, Cs1):
        if N == 0: return dfa
        return ed.insert_upto(dfa, N, Cs0)

    def exact_n(dfa, N, Cs0, Cs1):
        if N == 0: return dfa
        return ed.insert(dfa, N, Cs0)

    operation_n = 3

elif "delete" in sys.argv:
    def upto_n(dfa, N, Cs0, Cs1):
        if N == 0: return dfa
        return ed.delete_upto(dfa, N, Cs0)

    def exact_n(dfa, N, Cs0, Cs1):
        if N == 0: return dfa
        return ed.delete(dfa, N, Cs0)

    operation_n = 10

elif "substitute" in sys.argv:
    def upto_n(dfa, N, Cs0, Cs1):
        if N == 0: return dfa
        return ed.substitute_upto(dfa, N, Cs0, Cs1)

    def exact_n(dfa, N, Cs0, Cs1):
        if N == 0: return dfa
        return ed.substitute(dfa, N, Cs0, Cs1)

    operation_n = 7

elif "transpose" in sys.argv:
    def upto_n(dfa, N, Cs0, Cs1):
        return transposition.do_upto(dfa, N, Cs0)

    def exact_n(dfa, N, Cs0, Cs1):
        return transposition.do(dfa, N, Cs0)

    operation_n = 5

def test(dfa, N, FuncUptoN, FuncExactN):
    dfa_before = dfa.clone()
    cs         = dfa.get_union_of_number_sets()

    exact_list = [ # exact_list[0] == dfa
        FuncExactN(dfa, k, cs, cs) for k in range(N+1)
    ]

    for n in range(1,N):
        result_upto_n = FuncUptoN(dfa, n, cs, cs)
        assert identity.do(union.do(exact_list[:n+1]), result_upto_n)

        for k in range(n+1): 
            result_k = exact_list[k]

            assert superset.do(result_upto_n, result_k)
            assert identity.do(intersection.do([result_upto_n, result_k]), result_k)

        if "insert" in sys.argv:
            result_n_p1 = exact_list[n+1]
            assert not superset.do(result_upto_n, result_n_p1)

    assert identity.do(dfa, dfa_before)

for i, dfa in enumerate(get_sm_list(NoLoopsF=True)):
    print("%i" % i)
    if "insert" in sys.argv and i % 2 == 0: continue # cut the test number for 'insert'
    test(dfa, operation_n, FuncUptoN=upto_n, FuncExactN=exact_n)

print("<terminated %i>" % (i+1))

