# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
import os
import sys
sys.path.append(os.environ["QUEX_PATH"])
sys.path.insert(0, os.getcwd())

from   quex.core                          import _determine_initial_mode
from   quex.input.files.specifier.mode_db import ModeDb_Builder
import quex.input.files.mode              as     mode
from   quex.input.code.base               import SourceRef
from   quex.input.code.core               import CodeUser, CodeUser_NULL
import quex.input.files.consistency_check as     consistency_check
import quex.output.languages.core         as     languages

import quex.blackboard                    as     blackboard

blackboard.setup.language_db = languages.db["C++"]()

from   io import StringIO

def do(TxtList, DELETED_Op, InitialMode="X"):
    mode_parsed_db = {}
    for txt in TxtList:
        sh = StringIO(txt)
        sh.name = "<string>"
        mode.parse(sh, mode_parsed_db)

    builder = ModeDb_Builder(mode_parsed_db)
    builder.detect_empty_non_abstract_modes(mode_parsed_db)
    builder.collect_base_mode_information(mode_parsed_db)
    builder.collect_and_prioritize_patterns()
    builder.finalize()

    blackboard.initial_mode = _determine_initial_mode(mode_parsed_db, CodeUser(InitialMode, SourceRef.from_FileHandle(sh)))
    consistency_check.initial_mode(mode_parsed_db.values(), blackboard.initial_mode)

    iterable = [
        (mode_builder.name, mode_builder.get_Mode_Prep(), mode_builder)
        for mode_builder in builder.builderList
    ]
    for name, x, builder in sorted(iterable, key=lambda x: x[0]):
        print("Mode: '%s'" % x.name)
        for i, pattern in enumerate(x.pattern_list):
            terminal = builder.terminal_db[pattern.incidence_id]
            print("(%i) %s {%s}" % (i, pattern.pattern_string(), "".join(terminal.pure_code()).strip()))


