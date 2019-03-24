from   quex.engine.operations.operation_list          import Op, OpList
import quex.engine.state_machine.algorithm.beautifier as     beautifier
import quex.engine.analyzer.core                      as     analyzer_generator
import quex.engine.analyzer.engine_supply_factory     as     engine
from   quex.constants                                 import E_R

import quex.blackboard as blackboard

def OpList_on_before_reload_if_lexeme_is_not_maintained(ModeName):
    if blackboard.required_counter():
        return OpList(
            # Count from '_lexeme_start_p' to where reload is going to happen
            # Temporarily set 'InputP' to the end position).
            # Set '_lexeme_start_p' to position where new content is to be filled.
            # Reset InputP to its old position.
            Op.PasspartoutCounterCall(ModeName, E_R.MinRequiredBufferPositionWithoutLexemeStartP),
            Op.Assign(E_R.LexemeStartP, E_R.MinRequiredBufferPositionWithoutLexemeStartP)
        )
    else:
        return OpList(
            Op.Assign(E_R.LexemeStartP, E_R.MinRequiredBufferPositionWithoutLexemeStartP)
        )

def dfa_code_list_to_analyzer(DfaCodeList, DfaIndex, ReloadState, dial_db, OnBeforeEntry=None, OnBeforeReload=None):
    def _get_dfa_list(DfaCodeList):
        result = [ dfa for dfa, name, code in DfaCodeList ]
        assert not any(dfa.has_orphaned_states() for dfa in result)
        assert all(dfa.is_DFA_compliant() for dfa in result)
        return result

    analyzer = analyzer_generator.do(_get_dfa_list(DfaCodeList),
                                     engine.Class_FORWARD(), 
                                     ReloadStateExtern      = ReloadState, 
                                     dial_db                = dial_db,
                                     StateMachineId         = DfaIndex,
                                     OnBeforeEntry          = OnBeforeEntry,
                                     OnBeforeReload         = OnBeforeReload,
                                     AlllowInitStateAcceptF = True)
    assert analyzer.state_machine_id == DfaIndex
    return analyzer

def insertCountCmdList(count_cmd_factory, DfaCodeList, BeatifyF=True):
    """For each entry in 'DfaCodeList' add the column-line number counting commands
    to the list which are appropriate for the according DFA. 

    The third element of the list tells whether count commands need to be inserted.
    """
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


