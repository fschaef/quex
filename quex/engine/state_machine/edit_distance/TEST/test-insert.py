# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

from   quex.engine.misc.interval_handling                  import NumberSet
import quex.engine.state_machine.edit_distance.core        as ed
import quex.engine.state_machine.edit_distance.TEST.helper as helper

if "--hwut-info" in sys.argv:
    print("Insert;")
    print("CHOICES: seq-1-1, seq-1-2, seq-2-X, seq-3-X;")
    sys.exit()

name, n_str, charset_name = sys.argv[1].split("-")

cs = {
    "1":   NumberSet.from_integer(ord('1')),
    "2":   NumberSet.from_integer(ord('2')),
    "X":   NumberSet.from_integer(ord('X'))
}[charset_name]

if name == "seq":
    helper.test_EditDistance_samples(ed.insert, N=int(n_str), Cs=cs)


