#! /usr/bin/env python
#
# PURPOSE: Test functions that do 'up to' N operations instead of 
#          exactly 'N' operations. For 'Insert', 'Delete', and 'Substitute'
#          this is achieved by restricted 'Levenshtein'.
#______________________________________________________________________________
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

from   quex.engine.misc.interval_handling                  import NumberSet
import quex.engine.state_machine.algebra.intersection      as     intersection
import quex.engine.state_machine.check.identity            as     identity
import quex.engine.state_machine.check.superset            as     superset
import quex.engine.state_machine.algebra.union             as     union
import quex.engine.state_machine.edit_distance.core        as     ed
import quex.engine.state_machine.edit_distance.TEST.helper as     helper
from   quex.engine.state_machine.TEST_help.many_shapes     import get_sm_list

if "--hwut-info" in sys.argv:
    print "Up-to 'N' operations;"
    print "CHOICES: insert, delete, substitue, transpose;"
    sys.exit()

if "insert" in sys.argv:
    def upto_n(dfa, N, Cs0, Cs1):
        if N == 0: return dfa
        return ed.insert_upto(dfa, N, Cs0)

    def exact_n(dfa, N, Cs0, Cs1):
        if N == 0: return dfa
        return ed.insert(dfa, N, Cs0)

elif "delete" in sys.argv:
    def upto_n(dfa, N, Cs0, Cs1):
        if N == 0: return dfa
        return ed.delete_upto(dfa, N, Cs0)

    def exact_n(dfa, N, Cs0, Cs1):
        if N == 0: return dfa
        return ed.delete(dfa, N, Cs0)

elif "substitute" in sys.argv:
    def upto_n(dfa, N, Cs0, Cs1):
        if N == 0: return dfa
        return ed.substitute_upto(dfa, N, Cs0, Cs1)

    def exact_n(dfa, N, Cs0, Cs1):
        if N == 0: return dfa
        return ed.substitute(dfa, N, Cs0, Cs1)

elif "transpose" in sys.argv:
    def produce(dfa, N, Cs0, Cs1):
        manual = union.do( 
              [dfa] + [transposition.do(dfa, n, Cs0)              
                       for n in range(1, N+1)])

        return manual, transposition.do_upto(N, dfa)

def test(dfa, FuncUptoN, FuncExactN):
    dfa_before = dfa.clone()

    cs = dfa.get_union_of_number_sets()

    N = 4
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

        ## result_n_p1 = exact_list[n+1]
        ## print "#result:", result_upto_n, result_n_p1
        ## assert not superset.do(result_upto_n, result_n_p1)

    assert identity.do(dfa, dfa_before)

for i, dfa in enumerate(get_sm_list(NoLoopsF=True)):
    print "%i" % i
    test(dfa, FuncUptoN=upto_n, FuncExactN=exact_n)

print "<terminated %i>" % (i+1)

