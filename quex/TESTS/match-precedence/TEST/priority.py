# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
import os
import sys
sys.path.append(os.environ["QUEX_PATH"])
sys.path.insert(0, os.getcwd())

import match_precedence_test as test

if "--hwut-info" in sys.argv:
    print("Checking DEMOTION internally.;")
    print("CHOICES: 3-begin, 3-mid, 3-end, 2-begin, 2-end, 1, Nonsense," \
                   "derived-3-begin, derived-3-mid, derived-3-end, derived-2-begin, derived-2-end, derived-1, derived-Nonsense," \
                   "before, derived-before, derived-deeply, superset, subset;")
    sys.exit()

initial_mode = "X"
def check(*TxtList):
    global initial_mode
    print("#---------------------------------------------------------------------------")
    for txt in TxtList:
        print("mode %s" % txt)
    print()
    test.do(TxtList, "PRIORITY", InitialMode=initial_mode)

if   "3-begin" in sys.argv:
    check("X { A {a} B {b} C {c} A DEMOTION; }")
    check("X { A {a} B {b}       A DEMOTION; C {c} }")
    check("X { A {a}             A DEMOTION; B {b} C {c} }")
    check("X {                   A DEMOTION; A {a} B {b} C {c} }")
elif "3-mid" in sys.argv:
    check("X { A {a} B {b} C {c} B DEMOTION; }")
    check("X { A {a} B {b}       B DEMOTION; C {c} }")
    check("X { A {a}             B DEMOTION; B {b} C {c} }")
    check("X {                   B DEMOTION; A {a} B {b} C {c} }")
elif "3-end" in sys.argv:
    check("X { A {a} B {b} C {c} C DEMOTION; }")
    check("X { A {a} B {b}       C DEMOTION; C {c} }")
    check("X { A {a}             C DEMOTION; B {b} C {c} }")
    check("X {                   C DEMOTION; A {a} B {b} C {c} }")
elif "2-begin" in sys.argv:
    check("X { A {a} B {b} A DEMOTION; }")
    check("X { A {a}       A DEMOTION; B {b} }")
    check("X {             A DEMOTION; A {a} B {b} }")
elif "2-end" in sys.argv:
    check("X { A {a} B {b} B DEMOTION; }")
    check("X { A {a}       B DEMOTION; B {b} }")
    check("X {             B DEMOTION; A {a} B {b} }")
elif "1" in sys.argv:
    check("X { A {a} A DEMOTION; }")
    check("X {       A DEMOTION; B {b} }")
elif "Nonsense" in sys.argv:
    check("X { A {a} Nonsense DEMOTION; }")
    check("X {       Nonsense DEMOTION; A {a} }")
elif   "derived-3-begin" in sys.argv:
    check("X { A {a} B {b} C {c} }", "Y : X {       A DEMOTION; }")
    check("X { A {a} B {b} C {c} }", "Y : X { D {d} A DEMOTION; }")
    check("X { A {a} B {b} C {c} }", "Y : X {       A DEMOTION; D {d} }")
    check("X { A {a} B {b} C {c} }", "Y : X { D {d} A DEMOTION; E {e} }")
elif "derived-3-mid" in sys.argv:
    check("X { A {a} B {b} C {c} }", "Y : X {       B DEMOTION; }")
    check("X { A {a} B {b} C {c} }", "Y : X { D {d} B DEMOTION; }")
    check("X { A {a} B {b} C {c} }", "Y : X {       B DEMOTION; D {d} }")
    check("X { A {a} B {b} C {c} }", "Y : X { D {d} B DEMOTION; E {e} }")
elif "derived-3-end" in sys.argv:
    check("X { A {a} B {b} C {c} }", "Y : X {       C DEMOTION; }")
    check("X { A {a} B {b} C {c} }", "Y : X { D {d} C DEMOTION; }")
    check("X { A {a} B {b} C {c} }", "Y : X {       C DEMOTION; D {d} }")
    check("X { A {a} B {b} C {c} }", "Y : X { D {d} C DEMOTION; E {e} }")
elif "derived-2-begin" in sys.argv:
    check("X { A {a} B {b} }", "Y : X {       A DEMOTION; }")
    check("X { A {a} B {b} }", "Y : X { D {d} A DEMOTION; }")
    check("X { A {a} B {b} }", "Y : X {       A DEMOTION; D {d} }")
    check("X { A {a} B {b} }", "Y : X { D {d} A DEMOTION; E {e} }")
elif "derived-2-end" in sys.argv:
    check("X { A {a} B {b} }", "Y : X {       B DEMOTION; }")
    check("X { A {a} B {b} }", "Y : X { D {d} B DEMOTION; }")
    check("X { A {a} B {b} }", "Y : X {       B DEMOTION; D {d} }")
    check("X { A {a} B {b} }", "Y : X { D {d} B DEMOTION; E {e} }")
elif "derived-1" in sys.argv:
    check("X { A {a} }", "Y : X {       A DEMOTION; }")
    check("X { A {a} }", "Y : X { D {d} A DEMOTION; }")
    check("X { A {a} }", "Y : X {       A DEMOTION; D {d} }")
    check("X { A {a} }", "Y : X { D {d} A DEMOTION; E {e} }")
elif "derived-Nonsense" in sys.argv:
    check("X { A {a} }", "Y : X {       Nonsense DEMOTION; }")
    check("X { A {a} }", "Y : X { D {d} Nonsense DEMOTION; }")
    check("X { A {a} }", "Y : X {       Nonsense DEMOTION; D {d} }")
    check("X { A {a} }", "Y : X { D {d} Nonsense DEMOTION; E {e} }")
elif "derived-deeply" in sys.argv:
    initial_mode = "X0"
    check("X0 { A0 {a0} }", 
          "X1 : X0 { A1 {a1} }",
          "X2 : X1 { A2 {a2} }",
          "X3 : X2 { A3 {a3} }",
          "X  : X3 { A0 DEMOTION; }")
elif   "before" in sys.argv:
    check("X { A {a} B {b} C DEMOTION; C {c} }")
elif   "derived-before" in sys.argv:
    check("X { A {a} B {b} C DEMOTION; }", "Y : X { C {c} }")
elif "superset" in sys.argv:
    check("X { A+ {a}        0 {b} [A-Za-z]+ DEMOTION; }")
elif "subset" in sys.argv:
    check("X { [A-Za-z]+ {a} 0 {b} A+        DEMOTION; }")



