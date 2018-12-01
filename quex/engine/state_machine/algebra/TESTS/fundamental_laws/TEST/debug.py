import os
import sys
sys.path.insert(0, os.environ["QUEX_PATH"])
from quex.engine.state_machine.core                 import DFA
from quex.engine.state_machine.algebra.TESTS.helper import test3, union, \
                                                           intersection, \
                                                           identity, dfa, \
                                                           __dfa_list

if "--hwut-info" in sys.argv:
    print "Associativity;"
    print "HAPPY: [0-9]+;"
    sys.exit()

count = 0


def test(A, B, C):
    print "#A:"
    print A
    print "#B:"
    print B
    print "#C:"
    print C
    print "#union A, B:", union([A, B])
    global count
    first  = union([union([A.clone(), B.clone()]), C.clone()])
    second = union([A.clone(), union([B.clone(), C.clone()])])
    if identity(first, second): print "#OK"; return

    print "#first:"
    print first
    print "#second:"
    print second

test(__dfa_list[0], __dfa_list[2], __dfa_list[6])

print "<terminated: %i>" % count
