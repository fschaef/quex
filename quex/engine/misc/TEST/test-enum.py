# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
import sys
import os

sys.path.insert(0, os.environ["QUEX_PATH"])

from quex.engine.misc.quex_enum import QuexEnum
from quex.engine.misc.tools     import cmp
from enum import auto

if "--hwut-info" in sys.argv:
    print("Enums -- Functionality Test")
    sys.exit(0)

# This test has been derived directly from the recipe.
# Extension were made to check important things such as 'safe usage in dictionaries'.
print("(*) Creating an Enum from tuples of names and values:")
print("   ", ['Mo', 'Tu', 'We', 'Th', 'Fr', 'Sa', 'Su'])

class Days(QuexEnum):
    Mo = auto()
    Tu = auto()
    We = auto()
    Th = auto()
    Fr = auto()
    Sa = auto()
    Su = auto()

class Months(QuexEnum):
    Ramadan     = auto()
    Shawwal     = auto()
    Dhu_alHidja = auto()
    Muharram    = auto()

print()
print("(*) String Representations and hash values")
print("All:", Days)
print("Mo: ", Days.Mo, Days.Mo.value)
print("Tu: ", Days.Tu, Days.Tu.value)
print("We: ", Days.We, Days.We.value)
print("Th: ", Days.Th, Days.Th.value)
print("Fr: ", Days.Fr, Days.Fr.value)
print("Sa: ", Days.Sa, Days.Sa.value)
print("Su: ", Days.Su, Days.Su.value)

print()
print("(*) Length = %i" % len(Days))
print() 
print("(*) Compare Matrix (demonstrate iteration and comparison at once)")
print("   Mo Tu We Th Fr Sa Su")
for x in Days:
    print("%s" % x, end=' ') 
    for y in Days:
        print({ 1: " >", -1: " <", 0: " =" }[cmp(x, y)], end=' ')
    print() 

try:    
    print("Try: Days.Mo = 12")
    Days.Mo = 12
except: 
    print("Good, assignment failed!")

print()
print("(*) As element in dictionaries")
# Internally, an integer index i = 0 to N is used to scale the values.
# Here, we make sure, that neither index nor name slipped through as
# comparison for dictionary operations
db = {
        Days.Mo: "Monday",
        Days.Tu: "Tuesday",
        Days.We: "Wednesday",
        Days.Th: "Thursday",
        Days.Fr: "Friday",
        Days.Sa: "Saturday",
        Days.Su: "Sunday",
}
print("  Original:")
for key, value in sorted(db.items(), key=lambda x: QuexEnum.general_key(x[0])):
    print("    ", key, ":", value)

print("  Applying integers:")
for i in range(7):
    db[i] = "Nonsense"

for key, value in sorted(db.items(), key=lambda x: QuexEnum.general_key(x[0])):
    print("    ", key, ":", value)

print("  Applying names:")
print("  The string representation of enum values are actually the same as")
print("  the new strings used as keys. But the keys are not identical and")
print("  therefore they names appear twice.")
for name in ['Mo', 'Tu', 'We', 'Th', 'Fr', 'Sa', 'Su']:
    db[name] = "Nonsense"

for key, value in sorted(db.items(), key=lambda x: "%s" % str(QuexEnum.general_key(x[0]))):
    print("    ", key, ":", value)

print() 
print("(*) Check 'in'")
x = Days.Mo
print("Mo in Days:", x in Days)
x = Months.Ramadan
print("Ramadan in Days:", x in Days)
print()
print("(*) Class Names and Identities")

print("Days:",   Days.__class__.__name__)
print("     ", [x for x in Days])
print("Months:", Months.__class__.__name__)
print("     ", [x for x in Months])
print("Classes of two enums are:", end=' ') 
if id(Days) == id(Months):
    print("id() - identical (ERROR!)")
# elif id(Days.__class__) == id(Months.__class__): 
#    print("id(__class__) identical (ERROR!)")
else:
    print("not identical (GOOD)")

