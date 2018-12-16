#! /usr/bin/env python
# vim:fileencoding=utf8 
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

import quex.input.regular_expression.engine as core
from   quex.input.regular_expression.exception import RegularExpressionException
from   quex.blackboard import setup as Setup
from   quex.constants  import INTEGER_MAX
Setup.set_all_character_set_UNIT_TEST()
Setup.buffer_limit_code = -1
Setup.path_limit_code   = -1

if "--hwut-info" in sys.argv:
    print "Example calls to every element in CommandDB;"
    sys.exit(0)
    
def test(TestString):
    print "-------------------------------------------------------------------"
    print "expression    = \"" + TestString + "\""
    try: 
        sm = core.do(TestString, {}, AllowNothingIsNecessaryF=True)
        print "state machine\n", sm 

    except RegularExpressionException, x:
        print x._message
    except:
        pass

command_list = [x[0] for x in core.CommandDB]
