from   quex.engine.analyzer.door_id_address_label           import DoorID
from   quex.engine.analyzer.terminal.factory                import CountCmdFactory
from   quex.engine.analyzer.terminal.core                   import TerminalCmdList
from   quex.engine.loop.loop_map                            import MiniTerminalGotoLoopEntry
from   quex.engine.misc.tools                               import typed
from   quex.engine.operations.operation_list                import Op, OpList
from   quex.engine.state_machine.core                       import DFA
from   quex.engine.state_machine.index                      import get_state_machine_id
import quex.engine.analyzer.core                            as     analyzer_generator
import quex.engine.analyzer.door_id_address_label           as     dial
import quex.engine.analyzer.engine_supply_factory           as     engine
import quex.engine.state_machine.algebra.union              as     union
import quex.engine.state_machine.algorithm.beautifier       as     beautifier
from   quex.engine.counter                                  import IndentationCount_Pre, \
                                                                   CountActionMap
from   quex.constants                                       import E_R

from   itertools import chain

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
    suspend_list       = [ _get_finalized_sm(p, CaMap) for p in IndentationSetup.pattern_suspend_list ]
    suspend_list       = [ sm for sm in suspend_list if sm is not None ]
    newline            = _get_finalized_sm(IndentationSetup.pattern_newline, CaMap)
    suppressed_newline = _get_finalized_sm(IndentationSetup.pattern_suppressed_newline, CaMap)
    badspace           = _get_finalized_sm(IndentationSetup.pattern_badspace, CaMap)

    # 'whitespace' must accept on empty
    whitespace.get_init_state().set_acceptance(True)

    # ENTRY:
    #   indentation = 0
    #   GOTO INDENTATION
    #
    # INDENTATION:
    #   badspace   -> CALL 'on_indentation_bad' handler
    #   whitespace -> AFTER_INDENTATION
    #
    # AFTER_INDENTATION:
    #   suspend        -> SEEK before suspend
    #                     EXIT
    #   accept_nothing -> SEEK before suspend
    #                     CALL indentation_handler(indenation)
    #                     EXIT
    INDENTATION_sm_idx        = get_state_machine_id()
    INDENTATION_door_id       = DoorID.state_machine_entry(INDENTATION_sm_idx, dial_db)
    AFTER_INDENTATION_sm_idx  = get_state_machine_id()
    AFTER_INDENTATION_door_id = DoorID.state_machine_entry(AFTER_INDENTATION_sm_idx, dial_db)

    count_cmd_factory = CountCmdFactory(ModeName, CaMap)

    INDENTATION_dfa_code_list = [
        (badspace, "<bad indentation_character>",
             count_cmd_factory.get(badspace) + [ 
             Op.IndentationBadHandlerCall(ModeName),
             Op.Assign(E_R.LexemeStartP, E_R.InputP),
             Op.GotoDoorId(DoorID.continue_without_on_after_match(dial_db))
         ]),
        (whitespace, "<whitespace>",
             count_cmd_factory.get(whitespace) + [
             Op.Assign(E_R.LexemeStartP, E_R.InputP),
             Op.GotoDoorId(AFTER_INDENTATION_door_id),
         ])
    ]
    dial_db.mark_address_as_gotoed(AFTER_INDENTATION_door_id.related_address)

    accept_nothing = DFA.Nothing()
    AFTER_INDENTATION_dfa_code_list = [
        (accept_nothing, "<accept_on_nothing>", [
            # No counting required; input pointer is reset.
            Op.IndentationHandlerCall(ModeName),
            Op.Assign(E_R.LexemeStartP, E_R.InputP),
            Op.GotoDoorId(DoorID.continue_without_on_after_match(dial_db))
         ]),
        (newline, "<newline>",
             count_cmd_factory.get(newline) + [
             Op.GotoDoorId(INDENTATION_door_id)
         ])
    ]

    if suppressed_newline:
        AFTER_INDENTATION_dfa_code_list.append(
            (suppressed_newline, "<suppressed_newline>",
                 count_cmd_factory.get(suppressed_newline) + [
                 Op.GotoDoorId(INDENTATION_door_id)
            ])
        )
    
    if suspend_list:
        AFTER_INDENTATION_dfa_code_list.append(
            (union.do(suspend_list), "<union_of_suspend_list>", [
                # No counting required; input pointer is reset.
                Op.Assign(E_R.InputP, E_R.LexemeStartP),
                Op.GotoDoorId(DoorID.continue_without_on_after_match(dial_db))
             ])
        )

    def _beautify(DfaCodeList):
        return [ 
            (beautifier.do(dfa), name, code) 
            for dfa, name, code in DfaCodeList if dfa is not None 
        ]

    INDENTATION_dfa_code_list       = _beautify(INDENTATION_dfa_code_list)
    AFTER_INDENTATION_dfa_code_list = _beautify(AFTER_INDENTATION_dfa_code_list)

    def _dfa_list(DfaCodeList):
        result = [ dfa for dfa, name, code in DfaCodeList ]
        assert not any(dfa.has_orphaned_states() for dfa in result)
        return result

    INDENTATION_dfa_list      = _dfa_list(INDENTATION_dfa_code_list)
    AFTER_INDENTATION_dfa_list = _dfa_list(AFTER_INDENTATION_dfa_code_list)

    on_before_reload = OpList(
        # Count from '_lexeme_start_p' to where reload is going to happen
        # Temporarily set 'InputP' to the end position).
        # Set '_lexeme_start_p' to position where new content is to be filled.
        # Reset InputP to its old position.
        Op.Assign(E_R.LoopRestartP, E_R.InputP),
        Op.Assign(E_R.InputP,       E_R.MinRequiredBufferPositionWithoutLexemeStartP),
        Op.PasspartoutCounterCall(ModeName),
        Op.Assign(E_R.LexemeStartP, E_R.InputP),
        Op.Assign(E_R.InputP,       E_R.LoopRestartP)
    )
    on_before_entry = OpList(Op.Assign(E_R.LexemeStartP, E_R.InputP))
    count_cmd_factory.run_time_counter_f = True # See PasspartoutCounterCall

    reload_state = ReloadState
    # If the reload state is created, all analyzers shall use the same
    INDENTATION_analyzer = _get_analyzer(INDENTATION_dfa_list, INDENTATION_sm_idx, 
                                         reload_state, dial_db, 
                                         OnBeforeEntry  = on_before_entry,
                                         OnBeforeReload = on_before_reload)
    reload_state = INDENTATION_analyzer.reload_state
    AFTER_INDENTATION_analyzer = _get_analyzer(AFTER_INDENTATION_dfa_list, AFTER_INDENTATION_sm_idx, 
                                               reload_state, dial_db)

    analyzer_list = [
        INDENTATION_analyzer, AFTER_INDENTATION_analyzer
    ]
    
    terminal_list = [
        TerminalCmdList(dfa.get_id(), code, name, dial_db)
        for dfa, name, code in chain(INDENTATION_dfa_code_list, AFTER_INDENTATION_dfa_code_list)
    ]

    return analyzer_list, terminal_list, \
           set([E_R.LoopRestartP]), \
           count_cmd_factory.run_time_counter_f
        
def _get_analyzer(DfaList, DfaIndex, ReloadState, dial_db, OnBeforeEntry=None, OnBeforeReload=None):
    analyzer = analyzer_generator.do(DfaList,
                                     engine.Class_FORWARD(), 
                                     ReloadStateExtern      = ReloadState, 
                                     dial_db                = dial_db,
                                     StateMachineId         = DfaIndex,
                                     OnBeforeEntry          = OnBeforeEntry,
                                     OnBeforeReload         = OnBeforeReload,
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

