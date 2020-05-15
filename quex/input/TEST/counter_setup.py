# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
import sys
import os
sys.path.append(os.environ["QUEX_PATH"])

from io import StringIO

import quex.input.files.specifier.counter             as     counter
from   quex.engine.misc.unistream                     import UniStream
import quex.engine.misc.error                         as     error
from   quex.engine.misc.file_in                       import EndOfStreamException
from   quex.blackboard                                import setup as Setup
import quex.engine.state_machine.transformation.core  as     bc_factory

# Setup.buffer_element_specification_prepare()
import quex.output.languages.core as languages
Setup.language_db = languages.db["C++"]()
Setup.suppressed_notification_list = []
Setup.buffer_setup("", 1, "unicode", "")

if "--hwut-info" in sys.argv:
    print("Parse Counter Setup;")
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
    sh.name = "<string>"

    descr = None
    try:    
        descr = counter.parse_CountActionMap(sh)

    except EndOfStreamException:
        error.log("End of file reached while parsing 'counter' section.", sh, DontExitF=True)

    except:
        print("Exception!")

    if descr is not None: print(descr)
    print()

if "basic" in sys.argv:

    test(">")
    test("[\\v\\a]")
    test("[\\v\\a] >")
    test("[\\v\\a] => grid")
    test("[\\v\\a] => trid")
    test("[\\v\\a] => grid>")
    test("[\\v\\a] => grid 4;>")
    test("[\\v\\a] => columns;>")
    test("[\\v\\a] => columns 0rXVI;>")
    test("[\\v\\a] => lines;>")
    test("[\\v\\a] => columns;\n[\\t] => grid 10;")
    test("[\\v\\a] => columns;\n[\\t] => grid 10;>")
    test("[\\n]    => columns;>")
    test("x        => lines; [\\n]    => columns 2;>")

elif "twice" in sys.argv:
    test("[\\v\\a] => columns 10;\n[\\t] => columns 10; \\else => columns 66;>")
    test("[\\v\\a] => grid 10;\n[\\t] => grid 10; \\else => columns 66;>")
    test("[\\v\\a] => lines;\n[\\t] => lines; \\else => columns 66;>")

elif "intersection" in sys.argv:
    test("[abc] => columns 1;\n[cde] => columns 2;>")
    test("[abc] => columns 1;\n[cde]  => grid  4;>")
    test("[abc] => columns 10;\n[cde] => lines;>")

    test("[abc] => grid 10;\n[cde] => grid 1;>")
    test("[abc] => grid 10;\n[cde] => columns 1;>")
    test("[abc] => grid 10;\n[cde] => lines;>")

    test("[abc] => lines 1;\n[cde] => lines 5;>")
    test("[abc] => lines;\n[cde] => grid  10;>")
    test("[abc] => lines;\n[cde] => columns;>")


elif "intersection-2" in sys.argv:

    test("c+ => lines;\n[ce] => columns;>")
    test("e+ => lines;\n[be] => columns;>")
    test("a? => lines;\n[ce] => columns;>")
    test("ae* => lines;\n[ce] => columns;>")
    test("a => lines;\nc => columns;>")

elif "non-numeric" in sys.argv:
    test("[\\v\\a] => grid variable;>")
    test("[\\v\\a] => grid variable kongo;>")
    test("[\\v\\a] => columns variable2;>")
    test("[\\v\\a] => columns variable 2;>")
    test(">")
    test("/* empty will do */>")

elif "bad-keyword" in sys.argv:
    test("[abc] => suppressor;>")
    test("[abc] => bad;>")
