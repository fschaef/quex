from   quex.engine.state_machine.index            import get_state_machine_id
from   quex.engine.state_machine.core             import DFA
from   quex.engine.operations.operation_list      import Op, OpList
from   quex.engine.analyzer.terminal.factory      import CountCmdFactory
from   quex.engine.analyzer.door_id_address_label import DoorID
from   quex.engine.counter                        import CountActionMap
from   quex.engine.misc.tools                     import typed
from   quex.engine.loop.common                    import OpList_on_before_reload_if_lexeme_is_not_maintained, \
                                                         insertCountCmdList, \
                                                         dfa_code_list_to_analyzer, \
                                                         dfa_code_list_terminals
                                                         
from   quex.blackboard import Lng
from   quex.constants  import E_R

@typed(CaMap=CountActionMap)
def do(ModeName, CaMap, CharacterSet, ReloadState, dial_db, EngineType=None):
    def _one_or_any_repetition(CharacterSet):
        dfa = DFA()
        si = dfa.add_transition(dfa.init_state_index, CharacterSet, AcceptanceF=True)
        dfa.add_transition(si, CharacterSet, si)
        return dfa

    if EngineType is not None:
        engine_type = EngineType
    else:
        if ReloadState: engine_type = ReloadState.engine_type
        else:           engine_type = None

    LOOP_sm_id                = get_state_machine_id()
    LOOP_door_id              = DoorID.state_machine_entry(LOOP_sm_id, dial_db)
    ON_RELOAD_FAILURE_door_id = None # Nothing special to be done
    # If nothing matches, leave the skipping loop.
    EXIT_door_id              = DoorID.continue_without_on_after_match(dial_db)

    Lng.debug_unit_name_set("%s:skip" % ModeName)

    character_sets_of_common_count_actions_list = [
        number_set
        for number_set, count_action in CaMap.iterable_in_sub_set(CharacterSet)
    ]

    # Repeat as much as possible on the same character set with the same
    # character count action (e.g. 'column += constant * lexeme_length')
    dfa_code_list = [
        # 'True', because 'cmd_list' cannot be applied. Here, a count action
        # for the repeated character set is required.
        (_one_or_any_repetition(character_set), "<skip terminal>", True, [
           Op.Assign(E_R.LexemeStartP, E_R.InputP),
           Op.GotoDoorId(LOOP_door_id)
        ])
        for character_set in character_sets_of_common_count_actions_list
    ] 
    # 'False': Lexeme has zero-length => no counting required.
    dfa_code_list.append((DFA.Nothing(), "<skip terminal exit>", False, [
                          Op.GotoDoorId(EXIT_door_id)]))

    count_cmd_factory = CountCmdFactory(ModeName, CaMap, AllowConstTermsF=False)
    dfa_code_list     = insertCountCmdList(count_cmd_factory, dfa_code_list, 
                                           BeatifyF=True)

    on_before_entry = OpList(
        Op.Assign(E_R.LexemeStartP, E_R.InputP),
    )

    # 'OpList_on_before_reload_if_lexeme_is_not_maintained()'
    # => calls 'Op.PasspartoutCounterCall()'
    count_cmd_factory.run_time_counter_f = True

    analyzer = dfa_code_list_to_analyzer(dfa_code_list, LOOP_sm_id, 
                                         ON_RELOAD_FAILURE_door_id,
                                         ReloadState, dial_db, 
                                         OnBeforeEntry           = on_before_entry,
                                         ForgetLexemeUponReloadF = True,
                                         ModeName                = ModeName,
                                         Engine                  = engine_type)

    return [ analyzer ], \
           dfa_code_list_terminals(dfa_code_list, dial_db), \
           character_sets_of_common_count_actions_list, \
           set() # set([E_R.CountReferenceP])

# COMMENT: The following might actually be part of code-generation.
# Assumption: during repetition same characters are more likely to appear.
#
#                    .----------------------.
#                    |   .----.             |
#                    |   |    +--- 'a' --->-|
#                    '-->|    +--- 'b' --->-|   
#                        |    +--- 'c' --->-|
#                        |    +--- 'd' --->-'
#                        |    |
#                        |    +--- drop-out -->
#                        '----'
#
# Becomes transformed into:
# 
#     .----------------------------------------------------------.
#     |                            .---------------------.       |
#     |   .----.                   |   .----.            |       |
#     |   |    +--- 'a' --->-------'-->|    +-- 'a' --->-'       |
#     '-->|    +--- 'b' --->-...       |    +-- 'else' --->-- 'undo 1'
#         |    +--- 'c' --->-...       '----'
#         |    +--- 'd' --->-...
#         |    |
#         |    +--- drop-out -->
#         '----'
#
# This way, a satelite state only compares against a single letter, which is 
# much faster.
# fschaef, Feb. 2019.
