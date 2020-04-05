# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
import os
import sys
sys.path.insert(0, os.environ["QUEX_PATH"])
from quex.engine.state_machine.core                 import DFA
import quex.engine.state_machine.algebra.complement_variants as complement_variants
from quex.engine.state_machine.algebra.TESTS.helper import test1, \
                                                           union, \
                                                           intersection, \
                                                           complement, \
                                                           identity, \
                                                           add_more_DFAs
import sys

if "--hwut-info" in sys.argv:
    print("Complement laws producing Empty and Universal;")
    print("HAPPY: [0-9]+;")
    sys.exit()

count = 0


dfa = DFA.from_sequence([ord(x) for x in "ab"])

print("#dfa:", complement_variants.outrun_not(dfa))
print("#dfa:", complement_variants.swallow_not(dfa))
print("#dfa:", complement_variants.bite_not(dfa))

print("<terminated: %i>" % count)


