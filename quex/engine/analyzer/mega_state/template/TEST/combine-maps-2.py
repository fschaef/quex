# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
#
# NOTE: Recursion is not considered during measurement. See note in README.txt.
#
# (C) Frank-Rene Schaefer
#______________________________________________________________________________
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

import quex.engine.analyzer.mega_state.template.core               as templates
from   quex.engine.analyzer.mega_state.template.state              import TemplateState, combine_maps
from   quex.engine.analyzer.mega_state.template.TEST.templates_aux import *

from   quex.engine.misc.interval_handling import *
from   quex.constants  import E_StateIndices, INTEGER_MAX


if "--hwut-info" in sys.argv:
    print("Transition Map Templates: Combine Combined Trigger Maps")
    print("CHOICES: 1, 2;")
    sys.exit(0)

def test(TriggerMapA, StateN_A, TriggerMapB, StateN_B, DrawF=True):

    analyzer, state_a, state_b = configure_States(TriggerMapA, StateN_A, TriggerMapB, StateN_B)

    print()
    print("(Straight)---------------------------------------")
    combine(analyzer, state_a, state_b, "A", "B", DrawF)
    print("(Vice Versa)-------------------------------------")
    combine(analyzer, state_b, state_a, "A", "B", DrawF)

tm0 = [ 
    (Interval(-INTEGER_MAX, 20), (100, 200, 300)),
    (Interval(20, INTEGER_MAX),  (100, 100, 100)),
]

if "1" in sys.argv:
    tm1 = [ 
            (Interval(-INTEGER_MAX, 10), (100, 200, 300)),
            (Interval(10, 20),          (100, 100, 100)),
            (Interval(20, 30),          (100, 200, 300)),
            (Interval(30, INTEGER_MAX),  (100, 100, 100)),
          ]
    test(tm0, 3, tm1, 3, False)

elif "2" in sys.argv:
    tm1 = [ 
            (Interval(-INTEGER_MAX, 10), (100, 200, 300)),
            (Interval(10, 20),          (200, 100, 100)),
            (Interval(20, 30),          (300, 400, 500)),
            (Interval(30, INTEGER_MAX),  (200, 100, 100)),
          ]
    test(tm0, 3, tm1, 3, False)


