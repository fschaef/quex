# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
import os
import sys
sys.path.append(os.environ["QUEX_PATH"])
sys.path.insert(0, os.getcwd())

from   quex.input.files.specifier.mode_db import ModeDb_Builder
import quex.input.files.mode       as     mode
from   quex.input.code.base        import SourceRef
from   quex.input.code.core        import CodeUser
import quex.output.languages.core  as     languages

import quex.blackboard             as     blackboard

blackboard.setup.language_db = languages.db["C++"]()

from   io import StringIO

def do(TxtList, DELETED_Op):
    mode_prep_prep_db = {}
    for txt in TxtList:
        sh = StringIO(txt)
        sh.name = "<string>"
        mode.parse(sh, mode_prep_prep_db)

    blackboard.initial_mode = CodeUser("X", SourceRef.from_FileHandle(sh))

    builder = ModeDb_Builder(mode_prep_prep_db)
    builder.collect_base_mode_information()
    builder.collect_and_prioritize_patterns()
    builder.finalize()

    for x in sorted(iter(builder.mode_prep_db.values()), key=lambda x: x.name):
        print("Mode: '%s'" % x.name)
        for i, pattern in enumerate(x.pattern_list):
            terminal = x.terminal_db[pattern.incidence_id]
            print("(%i) %s {%s}" % (i, pattern.pattern_string(), "".join(terminal.pure_code()).strip()))


