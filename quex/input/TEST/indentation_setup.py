# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
import sys
import os
sys.path.append(os.environ["QUEX_PATH"])

from io import StringIO

import quex.input.files.specifier.counter as     counter
import quex.engine.misc.error             as     error
from   quex.engine.misc.file_in           import EndOfStreamException
from   quex.blackboard                    import setup as Setup
Setup.suppressed_notification_list = []

if "--hwut-info" in sys.argv:
    print("Parse Indentation Setup;")
    print("CHOICES: basic, twice, intersection, intersection-2, non-numeric;")
    sys.exit()

# choice = sys.argv[1]
count_n = 0
def test(Text):
    global count_n
    count_n += 1

    if Text.find("\n") == -1:
        print("(%i) |%s|\n" % (count_n, Text))
    else:
        print("(%i)\n::\n%s\n::\n" % (count_n, Text))

    sh      = StringIO(Text)
    sh.name = "test_string"

    descr = None
    if "debug" in sys.argv:
        if "%s" % count_n == sys.argv[3]:
            # Try beyond an exception catcher
            descr = counter.parse_IndentationSetup(sh)
        else:
            return

    try:    
        descr = counter.parse_IndentationSetup(sh)

    except EndOfStreamException:
        error.log("End of file reached while parsing 'indentation' section.", sh, DontExitF=True)

    except:
        print("Exception!")

    if descr is not None: print(descr)
    print()

if False:
    test("[\\v\\a] => whitespace")
    sys.exit()

if "basic" in sys.argv:

    test("[\\v\\a]")
    test("[\\v\\a] >")
    test("[\\v\\a] => whitespace")
    test("[\\v\\a] => bytespace")
    test("[\\v\\a] => newline;>")
    test("[\\v\\a] => suppressor;>")
    test("[\\v\\a] => bad;>")
    test("[\\v\\a] => suspend;>")
    test(">")
    test("[\\v\\a] =>")
    test("[\\v\\a] =>>")

elif "twice" in sys.argv:
    test("[\\v\\a] => whitespace;\n[\\t] => whitespace;>")
    test("[\\v\\a] => newline;\n[\\t] => newline;>")
    test("[\\v\\a] => suppressor;\n[\\t] => suppressor;>")
    test("[\\v\\a] => suspend;\n[\\t] => suspend;>")
    test("[\\v\\a] => bad;\n[\\t] => bad;>")

elif "intersection" in sys.argv:
    test("[abc] => whitespace;\n[cde] => newline;>")
    test("[abc] => whitespace;\n[cde] => suppressor;>")
    test("[abc] => whitespace;\n[cde] => bad;>")
    test("[abc] => whitespace;\n[cde] => suspend;>")

    test("[abc] => bad;\n[cde] => newline;>")
    test("[abc] => bad;\n[cde] => suppressor;>")
    test("[abc] => bad;\n[cde] => whitespace;>")
    test("[abc] => bad;\n[cde] => suspend;>")

    test("[abc] => newline;\n[cde] => bad;>")
    test("[abc] => newline;\n[cde] => suppressor;>")
    test("[abc] => newline;\n[cde] => whitespace;>")
    test("[abc] => newline;\n[cde] => suspend;>")

    test("[abc] => suppressor;\n[cde] => bad;>")
    test("[abc] => suppressor;\n[cde] => whitespace;>")
    test("[abc] => suppressor;\n[cde] => newline;>")
    test("[abc] => suppressor;\n[cde] => suspend;>")

    test("[abc] => suspend;\n[cde] => bad;>")
    test("[abc] => suspend;\n[cde] => whitespace;>")
    test("[abc] => suspend;\n[cde] => newline;>")
    test("[abc] => suspend;\n[cde] => suppressor;>")

elif "intersection-2" in sys.argv:

    test("abc*  => newline;\n[ce] => whitespace;>")
    test("abc*  => newline;\n[be] => whitespace;>")
    test("ac*b? => newline;\n[ce] => whitespace;>")
    test("ac*b  => newline;\n[ce] => whitespace;>")

elif "non-numeric" in sys.argv:
    test("/* empty will do */>")
