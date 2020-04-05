# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
import sys
import os

sys.path.append(os.environ["QUEX_PATH"])
import quex.blackboard         
from   quex.engine.misc.unistream  import UniStream
from   quex.input.setup            import NotificationDB         
import quex.output.languages.core  as     languages

quex.blackboard.setup.language_db = languages.db["C++"]()
quex.blackboard.setup.suppressed_notification_list = [ NotificationDB.warning_on_no_token_class_take_text ]
quex.blackboard.setup.output_token_class_file = ""
quex.blackboard.setup.token_class_name_space = ""
quex.blackboard.setup.token_class_name_safe = ""
quex.blackboard.setup.token_class_name = "Token"
quex.blackboard.setup.token_class_support_token_stamp_line_n_f = False
quex.blackboard.setup.token_class_support_token_stamp_column_n_f = False

from quex.input.files.token_type import *
from io import StringIO


if "--hwut-info" in sys.argv:
    print("token_type: Class Name and Namespace;")
    print("CHOICES: 0, 1, 2, 3, 4, 5, 6;")
    sys.exit(0)

def test(Txt):
    descr = TokenTypeDescriptorCore()
    txt = "{" + Txt + " " + "standard{ id: short; }" + "}"
    sh = UniStream(txt, "string", UnsetStringF=True)
    print("-----------------------------")
    print("IN:")
    print("    [ " + txt.replace("\n", "\n    ") + "]")
    print() 
    print("OUT:")
    print() 
    try:
        descr = parse(sh)
    except Exception as inst:
        print("Exception Caught: " + inst.__class__.__name__) 
    print(TokenTypeDescriptor(descr))

arg = sys.argv[1]
test({ 
    "0": "name",
    "1": "name;",
    "2": "name =;",
    "3": "name = ispringen;",
    "3": "name = ispringen::;",
    "4": "name = deutschland::ispringen;",
    "5": "name = deutschland::ispringen::;",
    "6": "name = europa::deutschland::ispringen;",
    }[arg])




