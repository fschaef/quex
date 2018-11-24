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
import quex.engine.state_machine.algebra.identity          as     identity
import quex.engine.state_machine.algebra.union             as     union
import quex.engine.state_machine.edit_distance.core        as     ed
import quex.engine.state_machine.edit_distance.TEST.helper as     helper
from   quex.engine.state_machine.TEST_help.many_shapes     import get_sm_list

if "--hwut-info" in sys.argv:
    print "Up-to 'N' operations;"
    print "CHOICES: insert, delete, substitue, transpose;"
    sys.exit()

if "insert" in sys.argv:
    def produce(dfa, N, Cs0, Cs1):
        manual = union.do( 
              [dfa] + [ed.insert(dfa, n, ConcernedCharacterSet=Cs0)              
                       for n in range(1, N+1)])
        return manual, ed.insert_upto(N, dfa)

elif "delete" in sys.argv:
    def produce(dfa, N, Cs0, Cs1):
        manual = union.do( 
              [dfa] + [ed.delete(dfa, n, ConcernedCharacterSet=Cs0)              
                       for n in range(1, N+1)])
        return manual, ed.delete_upto(N, dfa)

elif "substitute" in sys.argv:
    def produce(dfa, N, Cs0, Cs1):
        manual = union.do( 
              [dfa] + [ed.substitue(dfa, n, ConcernedCharacterSet=Cs0, SubstituteCharacterSet=Cs1)              
                       for n in range(1, N+1)])
        return manual, ed.substitute_upto(N, dfa)

elif "transpose" in sys.argv:
    def produce(dfa, N, Cs0, Cs1):
        manual = union.do( 
              [dfa] + [transposition.do(dfa, n, Cs0)              
                       for n in range(1, N+1)])

        return manual, transposition.do_upto(N, dfa)

def get_all_characters(Dfa):
    return union.do([
        state.target_map.get_trigger_set_union()
        for state in Dfa.states.itervalues()
    ])

for i, dfa in enumerate(get_sm_list()):
    cs = get_all_characters(dfa)

    result, result0, resultN, manual = produce(dfa, cs, cs)

    assert identity.do(manual,                        result)
    assert identity.do(result0,                       dfa)
    assert identity.do(intersection(result, dfa),     dfa)
    assert identity.do(intersection(result, resultN), resultN)
    assert superset.do(result, dfa)

print "<terminated %i>" % (i+1)
