from   quex.engine.operations.operation_list          import Op, OpList
from   quex.engine.analyzer.terminal.core             import TerminalCmdList
import quex.engine.state_machine.algorithm.beautifier as     beautifier
import quex.engine.analyzer.builder                   as     analyzer_generator
import quex.engine.analyzer.engine_supply_factory     as     engine
from   quex.constants                                 import E_R

import quex.blackboard as blackboard

def OpList_on_before_reload_if_lexeme_is_not_maintained(ModeName, MaintainRegistersF=False):
    if blackboard.required_counter():
        if True or not MaintainRegistersF:
            return OpList(
                # Count from '_lexeme_start_p' to where reload is going to happen
                # Temporarily set 'InputP' to the end position).
                # Set '_lexeme_start_p' to position where new content is to be filled.
                # Reset InputP to its old position.
                Op.PasspartoutCounterCall(ModeName, E_R.InputP),
                Op.Assign(E_R.LexemeStartP, E_R.InputP),
            )
        else:
            return OpList(
                # Count from '_lexeme_start_p' to where reload is going to happen
                # Temporarily set 'InputP' to the end position).
                # Set '_lexeme_start_p' to position where new content is to be filled.
                # Reset InputP to its old position.
                Op.Assign(E_R.LoopRestartP,    E_R.InputP),
                # Let 'InputP' point to begin (i.e. end) of character, before counting.
                Op.PasspartoutCounterCall(ModeName, E_R.MinRequiredBufferPositionWithoutLexemeStartP),
                # New lexeme start must point on begin of character, as stored in 'InputP'
                Op.Assign(E_R.LexemeStartP,    E_R.InputP), # InputP points to 'MinRequiredBufferPositionWithoutLexemeStartP'
                Op.Assign(E_R.InputP,          E_R.LoopRestartP),
            )

    else:
        return OpList(
            Op.Assign(E_R.LexemeStartP, E_R.InputP)
        )

def dfa_code_list_to_analyzer(DfaCodeList, DfaIndex, OnReloadFailureDoorId, ReloadState, 
                              dial_db, OnBeforeEntry=None, OnBeforeReload=None, Engine=None,
                              MaintainRegistersF=False, ForgetLexemeUponReloadF=False, ModeName=None):
    if Engine is None: Engine = engine.Class_FORWARD()

    def _get_dfa_list(DfaCodeList):
        result = [ dfa for dfa, name, code in DfaCodeList ]
        assert not any(dfa.has_orphaned_states() for dfa in result)
        assert all(dfa.is_DFA_compliant() for dfa in result)
        return result

    if ForgetLexemeUponReloadF:
        on_before_reload = OpList_on_before_reload_if_lexeme_is_not_maintained(ModeName)
    else:
        on_before_reload = None

    analyzer = analyzer_generator.do(_get_dfa_list(DfaCodeList), 
                                     Engine, 
                                     ReloadStateExtern      = ReloadState, 
                                     dial_db                = dial_db,
                                     StateMachineId         = DfaIndex,
                                     OnBeforeEntry          = OnBeforeEntry,
                                     OnBeforeReload         = on_before_reload,
                                     OnReloadFailureDoorId  = OnReloadFailureDoorId,
                                     AlllowInitStateAcceptF = True,
                                     MaintainRegistersF     = MaintainRegistersF)
    assert analyzer.state_machine_id == DfaIndex
    return analyzer, set()

def insertCountCmdList(count_cmd_factory, DfaCodeList, BeatifyF=True):
    """For each entry in 'DfaCodeList' add the column-line number counting commands
    to the list which are appropriate for the according DFA. 

    The third element of the list tells whether count commands need to be inserted.
    """
    #___________________________________________________________________________
    # NOTE 'AllowConstTermsF=False':
    # Reload ignores and resets the lexeme start position. A counting expression 
    # that states something like:
    #
    #                 dfa matches => column_n + 5
    #
    # is wrong because on the way to the lexeme match a reload may have happened
    # which already incremented the column_n to an extend. For example, if the 
    # reload happend after the third character, then before reload 'column_n += 3'. 
    # If upon match the 'column_n += 5', the total increment of 8 would have been
    # applied. This is wrong.
    #
    # However, an expression that respects the new position of lexeme start, such
    # as 'column_n += (current position - lexeme start) * const.' is fine.
    #___________________________________________________________________________
    def _do(dfa, name, insert_count_commands_f, cmd_list):
        if insert_count_commands_f:
            cmd_list[:0] = count_cmd_factory.get(dfa)
        if BeatifyF: return beautifier.do(dfa), name, cmd_list
        else:        return dfa, name, cmd_list

    if not blackboard.required_counter():
        return [
            (dfa, name, cmd_list)
            for dfa, name, insert_count_commands_f, cmd_list in DfaCodeList
        ]
    else:
        return [
            _do(dfa, name, insert_count_commands_f, cmd_list)
            for dfa, name, insert_count_commands_f, cmd_list in DfaCodeList
        ]

def dfa_code_list_terminals(code_list_iterable, dial_db):
    return [
        TerminalCmdList(dfa.get_id(), code, name, dial_db)
        for dfa, name, code in code_list_iterable
    ]
