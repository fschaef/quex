#! /usr/bin/env python
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

import quex.engine.state_machine.edit_distance.core        as ed
import quex.engine.state_machine.edit_distance.TEST.helper as helper

if "--hwut-info" in sys.argv:
    print "Edit Distance: Transpose;"
    print "CHOICES: Sequences;"
    sys.exit()

if "Sequences" in sys.argv:
    helper.test_EditDistance_samples(ed.transpose)
