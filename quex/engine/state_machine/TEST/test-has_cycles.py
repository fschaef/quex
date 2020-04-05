# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python3
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

from   quex.engine.state_machine.core import *
import quex.engine.state_machine.construction.sequentialize 
import quex.engine.state_machine.algorithm.beautifier  as beautifier 
from   quex.engine.state_machine.TEST_help.many_shapes import *
from   quex.engine.misc.interval_handling              import NumberSet

if "--hwut-info" in sys.argv:
    print("Detect cycles in DFA;")
    sys.exit()

for name in get_sm_shape_names_list():
    print("Name: %s; Cycles: %s;" % (name, get_sm_shape_by_name_with_acceptance(name).has_cycles()))
