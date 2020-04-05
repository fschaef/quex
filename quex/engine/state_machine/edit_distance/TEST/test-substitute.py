# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

import quex.engine.state_machine.edit_distance.core        as ed
import quex.engine.state_machine.edit_distance.TEST.helper as helper
from   quex.engine.state_machine.core                      import *
from   quex.engine.state_machine.TEST_help.many_shapes     import *
from   quex.engine.misc.interval_handling                  import NumberSet

if "--hwut-info" in sys.argv:
    print("Substitute;")
    print("CHOICES: seq-1-1, seq-1-2, seq-1-3, seq-1-all, seq-2-all;")
    sys.exit()

name, n_str, charset_name = sys.argv[1].split("-")

cs_db = {
    "1":   NumberSet.from_integer(ord('1')),
    "2":   NumberSet.from_integer(ord('2')),
    "3":   NumberSet.from_integer(ord('3')),
    "all": NumberSet.from_range(ord('0'), ord('5')),
    "abc": NumberSet.from_range(ord('a'), ord('c') + 1)
}
cs = cs_db[charset_name]

if name == "seq":
    helper.test_EditDistance_samples(ed.substitute, N=int(n_str), 
                                     Cs=cs, ExtraCs=cs_db["abc"])
