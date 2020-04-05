# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
import os
import sys
sys.path.insert(0, os.environ["QUEX_PATH"])
from   quex.engine.state_machine.core                 import DFA
import quex.engine.state_machine.algebra.reverse      as     reverse
import quex.engine.state_machine.algebra.symmetric_difference as symmetric_difference
from   quex.engine.state_machine.algebra.TESTS.helper import test1, test2, union, \
                                                             intersection, \
                                                             complement, \
                                                             identity, \
                                                             difference, \
                                                             add_more_DFAs

if "--hwut-info" in sys.argv:
    print("Transitivity with respect to reversion;")
    print("CHOICES: union, intersection, complement, difference, sym-difference;")
    print("HAPPY: [0-9]+;")
    print("SAME;")
    sys.exit()

count = 0

if "intersection" in sys.argv:
    def worker(A, B):
        global count
        first  = reverse.do(intersection([A, B]))
        second = intersection([reverse.do(A), reverse.do(B)])
        assert identity(first, second)
        count += 1

elif "union" in sys.argv:
    def worker(A, B):
        global count
        count += 1

        first  = reverse.do(union([A, B]))
        Ar     = reverse.do(A)
        Br     = reverse.do(B)
        second = union([Ar, Br])
        assert identity(first, second)

elif "difference" in sys.argv:
    def worker(A, B):
        global count
        first  = reverse.do(difference(A, B))
        second = difference(reverse.do(A), reverse.do(B))
        assert identity(first, second)
        count += 1

elif "sym-difference" in sys.argv:
    def worker(A, B):
        global count
        first  = reverse.do(symmetric_difference.do([A, B]))
        second = symmetric_difference.do([reverse.do(A), reverse.do(B)])
        assert identity(first, second)
        count += 1

elif "complement" in sys.argv:
    def worker(A):
        global count
        first  = reverse.do(complement(A))
        second = complement(reverse.do(A))
        assert identity(first, second)
        count += 1
    
    test1(worker)
    print("<terminated: %i>" % count)
    sys.exit()
    
test2(worker)

print("<terminated: %i>" % count)

