# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
import sys
import os
sys.path.insert(0, os.getcwd())
from helper import *

if "--hwut-info" in sys.argv:
    print("Skip-Range: Varrying DelimiterLength (Buffer=length+3)")
    print("CHOICES: 1, 2, 3, 4;")
    sys.exit(0)

DL = sys.argv[1]
if   DL == "1": SEP = "\."
elif DL == "2": SEP = "\.\-"
elif DL == "3": SEP = "\.\-="
elif DL == "4": SEP = "\.\-=>"
else:
    print("Delimiter length argument '%s' not acceptable, use --hwut-info" % DL)
    sys.exit(0)

buffer_size = len(SEP) + 2

def build(Language, CloserRE, BufferSize):
    code = create_range_skipper_code(Language, "", CloserRE, BufferSize, CounterPrintF="short")
    exe, tmp_file_name = compile(Language, code)
    return exe, tmp_file_name

exe, tmp_file = build("ANSI-C", SEP, buffer_size)

# List of strings that are almost the complete seperator, but miss something
test_suffix = SEP.replace("\\", "")
test_suffix_with_missing_tail = [ test_suffix[:i] for i in range(len(test_suffix)) if i != 0 ]


for i in range(26):
    print("--( %i )---------------------------------------------------" % i)
    head = "".join(chr(ord('a') + k) for k in range(i))
    run(exe, head + test_suffix + "X", FilterF=True)
    for NOT_test_suffix in test_suffix_with_missing_tail:
        run(exe, head + NOT_test_suffix + test_suffix + "X", FilterF=True)
    if len(test_suffix_with_missing_tail) > 1: 
        run(exe, head + "".join(test_suffix_with_missing_tail) + test_suffix + "X", FilterF=True)

try: os.remove(exe)
except: pass



