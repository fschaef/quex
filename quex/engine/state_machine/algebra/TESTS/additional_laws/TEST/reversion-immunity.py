import os
import sys
sys.path.insert(0, os.environ["QUEX_PATH"])
from   quex.engine.state_machine.core                 import DFA
import quex.engine.state_machine.algebra.reverse      as     reverse
from   quex.engine.state_machine.algebra.TESTS.helper import test2, union, \
                                                             intersection, \
                                                             complement, \
                                                             identity, \
                                                             difference, \
                                                             add_more_DFAs

if "--hwut-info" in sys.argv:
    print "Transitivity with respect to reversion;"
    print "CHOICES: union, intersection, complement, difference;"
    print "HAPPY: [0-9]+;"
    print "SAME;"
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
        first  = reverse.do(union([A, B]))
        second = union([reverse.do(A), reverse.do(B)])
        assert identity(first, second)
        count += 1

elif "difference" in sys.argv:
    def worker(A, B):
        global count
        first  = reverse.do(difference([A, B]))
        second = difference([reverse.do(A), reverse.do(B)])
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
    sys.exit()
    
test2(worker)

print "<terminated: %i>" % count

