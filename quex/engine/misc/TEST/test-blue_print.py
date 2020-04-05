# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

from quex.engine.misc.string_handling import blue_print
from quex.output.languages.core import db
from quex.blackboard import setup as Setup, Lng

Setup.language_db = db["C++"]()

if "--hwut-info" in sys.argv:
    print("String Handling: blue_print")
    print("CHOICES: basic, file")
    sys.exit(0)

def test(Txt, Replacements):
    before = Txt
    after  = blue_print(before, Replacements)
    print('"%s" \t-> "%s"' % (before, after))


if sys.argv[1] == "basic":
    test("$$X",   [("$$X", "x")])
    test(" $$X",  [("$$X", "x")])
    test("$$X ",  [("$$X", "x")])
    test(" $$X ", [("$$X", "x")])

    test("$$X$$Y",     [("$$X", "x"),   ("$$Y", "y")])
    test("$$X$$$$Y$$", [("$$X$$", "x"), ("$$Y$$", "y")])

    test("QUEX_TYPE_TOKEN",   [("QUEX_TYPE_TOKEN", "Token"), ("QUEX_TYPE_SOMETHING", "Something")])
    test("  QUEX_TYPE_TOKEN", [("QUEX_TYPE_TOKEN", "Token"), ("QUEX_TYPE_SOMETHING", "Something")])
    test("  $$QUEX_LIB_DIR$$", [("$$QUEX_LIB_DIR$$", "LibDir"), ("QUEX_TYPE_SOMETHING", "Something")])
    test("  $$QUEX_LIB_DIR$$$$QUEX_LIB_DIR$$", [("$$QUEX_LIB_DIR$$", "LibDir"), ("QUEX_TYPE_SOMETHING", "Something")])

elif sys.argv[1] == "file":
    helper_variable_replacements = [
        ["$$HELPER_DEFINITIONS$$", "helper_definitions"],
        ["$$OUTPUT_DIR$$",         "output_dir"],
        ["$$QUEX_LIB_DIR$$",       "quex_lib_dir"],
        ["$$NAMESPACE_OPEN$$",     "namespace_open"],
        ["$$NAMESPACE_CLOSE$$",    "namespace_close"],
        ["$$TOKEN_CLASS$$",        "token_class"],
    ]

    template_str = Lng.open_template(Lng.token_template_file())
    txt = blue_print(template_str, [
        ["$$BODY$$",                    "body"],
        ["$$CONSTRUCTOR$$",             "constructor"],
        ["$$COPY$$",                    "copy"],
        ["$$DESTRUCTOR$$",              "destructor"],
        ["$$STANDARD_MEMBERS$$",        "standard_members"],
        ["$$DISTINCT_MEMBERS$$",        "distinct_members"],
        ["$$FOOTER$$",                  "footer"],
        ["$$FUNC_TAKE_TEXT$$",          "func_take_text"],
        ["$$HEADER$$",                  "header"],
        ["$$QUICK_SETTERS$$",           "quick_setters"],
        ["$$SETTERS_GETTERS$$",         "setters_getters"],
        ["$$UNION_MEMBERS$$",           "union_members"],
        ["$$VIRTUAL_DESTRUCTOR$$",      "virtual_destructor"],
    ] + helper_variable_replacements)
    print(txt)

else:
    print("<Missing Argument>")



