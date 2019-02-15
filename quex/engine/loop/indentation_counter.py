from   quex.engine.analyzer.door_id_address_label           import DoorID
from   quex.engine.analyzer.terminal.factory                import CountCmdFactory
from   quex.engine.analyzer.terminal.core                   import Terminal
from   quex.engine.analyzer.terminal.core                   import TerminalCmdList
from   quex.engine.loop.loop_map                            import MiniTerminalGotoLoopEntry
from   quex.engine.misc.interval_handling                   import NumberSet
from   quex.engine.misc.tools                               import typed
from   quex.engine.operations.operation_list                import Op, OpList
from   quex.engine.state_machine.character_counter          import SmLineColumnCountInfo
from   quex.engine.state_machine.core                       import DFA
from   quex.engine.state_machine.index                      import get_state_machine_id
from   quex.input.code.core                                 import CodeTerminal
import quex.engine.analyzer.core                            as     analyzer_generator
import quex.engine.analyzer.door_id_address_label           as     dial
import quex.engine.analyzer.engine_supply_factory           as     engine
import quex.engine.state_machine.algebra.union              as     union
import quex.engine.state_machine.algorithm.beautifier       as     beautifier
import quex.engine.state_machine.construction.sequentialize as     sequentialize
from   quex.engine.counter                                  import IndentationCount_Pre, \
                                                                   CountActionMap
import quex.engine.loop.core                                as     loop
from   quex.constants                                       import E_R
from   quex.blackboard                                      import Lng, \
                                                                   E_IncidenceIDs, \
                                                                   setup as Setup

@typed(CaMap=CountActionMap, IndentationSetup=IndentationCount_Pre)
def do(ModeName, CaMap, IndentationSetup, ReloadState, dial_db):
    """________________________________________________________________________
    Counting whitespace at the beginning of a line.

    TODO: Rewrite --------------------

    An indentation counter is a single state that iterates to itself as long
    as whitespace occurs. During that iteration the column counter is adapted.
    There are two types of adaption:

       -- 'normal' adaption by a fixed delta. This adaption happens upon
          normal space characters.

       -- 'grid' adaption. When a grid character occurs, the column number
          snaps to a value given by a grid size parameter.

    When a newline occurs the indentation counter exits and restarts the
    lexical analysis. If the newline is not followed by a newline suppressor
    the analyzer will immediately be back to the indentation counter state.
    ___________________________________________________________________________
    """
    def _get_finalized_sm(P, CaMap):
        if P is None: return
        else:         return P.finalize(CaMap).sm

    whitespace         = _get_finalized_sm(IndentationSetup.pattern_whitespace, CaMap)
    comment_list       = [ _get_finalized_sm(p, CaMap) for p in IndentationSetup.pattern_comment_list ]
    comment_list       = [ sm for sm in comment_list if sm is not None ]
    newline            = _get_finalized_sm(IndentationSetup.pattern_newline, CaMap)
    suppressed_newline = _get_finalized_sm(IndentationSetup.pattern_suppressed_newline, CaMap)
    badspace           = _get_finalized_sm(IndentationSetup.pattern_badspace, CaMap)

    # 'whitespace' must accept on empty
    whitespace.get_init_state().set_acceptance(True)

    # 'whitespace plus1':
    #    DFA that matches whitespace plus one more character which cannot
    #    be newline, suppressed newline, or comment.
    whitespace_plus1 = whitespace.clone() 
    if suppressed_newline:
        suppressed_newline_beginning_character_set = suppressed_newline.get_beginning_character_set()
    else:
        suppressed_newline_beginning_character_set = NumberSet()

    mismatch = NumberSet.from_union_of_iterable(
          [
             newline.get_beginning_character_set(),
             suppressed_newline_beginning_character_set
          ] 
        + [ 
             dfa.get_beginning_character_set() for dfa in comment_list 
          ]
    )

    # 'whitesplace newline plus' 
    #    DFA that matches whitespace plus newline or suppressed newline.
    #    in both cases, countin restarts at the beginning of the line.
    if suppressed_newline:
        newline_or_suppressed_nl = union.do([newline, suppressed_newline])
    else:
        newline_or_suppressed_nl = newline

    whitespace_newline_plus  = beautifier.do(sequentialize.do([whitespace, 
                                                               newline_or_suppressed_nl]))
    # ENTRY:
    #   indentation = 0
    #   GOTO INDENTATION
    #
    # INDENTATION:
    #   badspace                 -> CALL 'on_indentation_bad' handler
    #                               EXIT
    #   whitespace_plus1         -> SEEK 1 character backwards
    #                               SET  indentation = column_number
    #                               CALL indentation_handler(indentation)
    #                               EXIT
    #   whitespace_newline_plus     CONTINUE
    #   whitespace suppressed_nl -> CONTINUE
    #   whitespace               -> POSSIBLY_COMMENT
    #
    # POSSIBLY_COMMENT:
    #   comment        -> SEEK before comment
    #                     EXIT
    #   accept_nothing -> SEEK before comment
    #                     CALL indentation_handler(indenation)
    #                     EXIT
    INDENTATION_sm_idx       = get_state_machine_id()
    INDENTATION_door_id      = DoorID.state_machine_entry(INDENTATION_sm_idx, dial_db)
    POSSIBLY_COMMENT_sm_idx  = get_state_machine_id()
    POSSIBLY_COMMENT_door_id = DoorID.state_machine_entry(POSSIBLY_COMMENT_sm_idx, dial_db)

    count_cmd_factory = CountCmdFactory(ModeName, CaMap)

    INDENTATION_dfa_code_list = [
        (badspace, "<bad indentation_character>",
             count_cmd_factory.get(badspace) + [ 
             Op.Assign(E_R.InputP, E_R.LexemeStartP),
             Op.IndentationBadHandlerCall(ModeName),
             Op.GotoDoorId(DoorID.continue_without_on_after_match(dial_db))
         ]),
        (whitespace_plus1, "<whitespace_plus1>", 
             # Read pointer still stands on first non-whitespace character.
             count_cmd_factory.get(whitespace) + [
             Op.IndentationHandlerCall(ModeName),
             Op.Assign(E_R.LexemeStartP, E_R.InputP),
             Op.GotoDoorId(DoorID.continue_without_on_after_match(dial_db))
         ]),
        (whitespace_newline_plus, "<whitespace_newline_suppressed_newline>",
             count_cmd_factory.get(whitespace_newline_plus) + [
             Op.GotoDoorId(INDENTATION_door_id)
         ]),
        (whitespace, "<whitespace>",
             count_cmd_factory.get(whitespace) + [
             Op.GotoDoorId(POSSIBLY_COMMENT_door_id),
         ])
    ]
    dial_db.mark_address_as_gotoed(POSSIBLY_COMMENT_door_id.related_address)

    accept_nothing = DFA.Nothing()
    POSSIBLY_COMMENT_dfa_code_list = [
        (accept_nothing, "<accept_on_nothing>", [
            # No counting required; input pointer is reset.
            Op.IndentationHandlerCall(ModeName),
            Op.Assign(E_R.LexemeStartP, E_R.InputP),
            Op.GotoDoorId(DoorID.continue_without_on_after_match(dial_db))
         ])
    ]
    if comment_list:
        POSSIBLY_COMMENT_dfa_code_list.append(
            (union.do(comment_list), "<union_of_comment_list>", [
                # No counting required; input pointer is reset.
                Op.Assign(E_R.InputP, E_R.LexemeStartP),
                Op.GotoDoorId(DoorID.continue_without_on_after_match(dial_db))
             ]),
        )

    def _beautify(DfaCodeList):
        return [ 
            (beautifier.do(dfa), name, code) 
            for dfa, name, code in DfaCodeList if dfa is not None 
        ]

    INDENTATION_dfa_code_list      = _beautify(INDENTATION_dfa_code_list)
    POSSIBLY_COMMENT_dfa_code_list = _beautify(POSSIBLY_COMMENT_dfa_code_list)

    def _dfa_list(DfaCodeList):
        result = [ dfa for dfa, name, code in DfaCodeList ]
        assert not any(dfa.has_orphaned_states() for dfa in result)
        return result

    INDENTATION_dfa_list      = _dfa_list(INDENTATION_dfa_code_list)
    POSSIBLY_COMMENT_dfa_list = _dfa_list(POSSIBLY_COMMENT_dfa_code_list)

    analyzer_list = [
        _get_analyzer(INDENTATION_dfa_list,
                      INDENTATION_sm_idx, ReloadState, dial_db, 
                      OnBeforeEntry=OpList(Op.Assign(E_R.LexemeStartP, E_R.InputP))),
        _get_analyzer(POSSIBLY_COMMENT_dfa_list, 
                      POSSIBLY_COMMENT_sm_idx, ReloadState, dial_db),
    ]

    terminal_list = [
        TerminalCmdList(dfa.get_id(), code, name, dial_db)
        for dfa, name, code in INDENTATION_dfa_code_list
    ] + [
        TerminalCmdList(dfa.get_id(), code, name, dial_db) 
        for dfa, name, code in POSSIBLY_COMMENT_dfa_code_list
    ]

    return analyzer_list, terminal_list, \
           set(), count_cmd_factory.run_time_counter_f
        
def _get_analyzer(DfaList, DfaIndex, ReloadState, dial_db, OnBeforeEntry=None):
    analyzer = analyzer_generator.do(DfaList,
                                     engine.Class_FORWARD(), 
                                     ReloadStateExtern      = ReloadState, 
                                     dial_db                = dial_db,
                                     StateMachineId         = DfaIndex,
                                     OnBeforeEntry          = OnBeforeEntry,
                                     AlllowInitStateAcceptF = True)
    assert analyzer.state_machine_id == DfaIndex
    return analyzer

def _add_pair(psml, SmOriginal, Name, dial_db):
    """Add a state machine-terminal pair to 'psml'. A terminal is generated
    which transits to 'INDENTATION_HANDLER'. The state machine is cloned
    for safety.
    """
    if SmOriginal is None or SmOriginal.is_Empty(): return

    sm = SmOriginal.clone(StateMachineId=dial.new_incidence_id())
    psml.append((sm, MiniTerminalGotoLoopEntry(Name, sm.get_id(), dial_db)))

