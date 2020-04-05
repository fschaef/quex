# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

import quex.engine.state_machine.edit_distance.transposition as transposition
import quex.engine.state_machine.edit_distance.TEST.helper as helper
from   quex.engine.misc.interval_handling                  import NumberSet

if "--hwut-info" in sys.argv:
    print("Transpose;")
    print("CHOICES: seq-1-12, seq-1-123, seq-2-123;")
    sys.exit()

name, n_str, charset_name = sys.argv[1].split("-")

cs = {
    "12":   NumberSet.from_range(ord('1'), ord('2')+1),
    "123":  NumberSet.from_range(ord('1'), ord('3')+1),
}[charset_name]

if name == "seq":
    helper.test_EditDistance_samples(transposition.do, N=int(n_str), Cs=cs)
