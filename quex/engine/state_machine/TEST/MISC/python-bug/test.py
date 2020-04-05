# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
from core import *

print("---[core.py]---")
a = X()

print("---[test.py]---")
simple()
print("##test:         ", id(global_var))
not_so_simple()
print("##test:         ", id(global_var))
