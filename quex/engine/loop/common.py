from   quex.engine.operations.operation_list      import Op, OpList
import quex.engine.analyzer.core                  as     analyzer_generator
import quex.engine.analyzer.engine_supply_factory as     engine
from   quex.constants                             import E_R

def OpList_on_before_reload_if_lexeme_is_not_maintained(ModeName):
    return OpList(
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


