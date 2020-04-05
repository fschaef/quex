# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
import os
import sys
sys.path.insert(0, os.environ["QUEX_PATH"])

import quex.constants as constants

if "--hwut-info" in sys.argv:
    print("Check that there are no trailing unused Enum Values;")
    print("HAPPY: py:[0-9]+:;")
    sys.exit()

enum_db = {
    (name, enum_class)
    for name, enum_class in constants.__dict__.items()
    if name.startswith("E_") 
}

value_list = [
    "%s.%s" % (name, value)
    for name, enum_class in enum_db
    for value in dir(enum_class)
    if not value.startswith("_")
]

print("Unused Enum Values (of %i total in %i enums)" % (len(value_list), len(enum_db)))
print("<no output is good output>")
os.system("./no-unused-enum-values-helper.sh %s" % " ".join(sorted(value_list)))
print("<terminated>")

