from   quex.engine.analyzer.terminal.factory                import CountCmdFactory
from   quex.engine.analyzer.terminal.core                   import TerminalCmdList
from   quex.engine.analyzer.door_id_address_label           import DoorID
from   quex.engine.loop.common                              import OpList_on_before_reload_if_lexeme_is_not_maintained, \
                                                                   dfa_code_list_to_analyzer, insertCountCmdList
from   quex.engine.misc.interval_handling                   import NumberSet
from   quex.engine.counter                                  import CountActionMap
from   quex.engine.operations.operation_list                import Op, OpList
from   quex.engine.state_machine.core                       import DFA
import quex.engine.state_machine.construction.sequentialize as     sequentialize
import quex.engine.state_machine.construction.repeat        as     repeat
from   quex.engine.state_machine.index                      import get_state_machine_id
import quex.engine.state_machine.algorithm.beautifier       as     beautifier
from   quex.engine.misc.tools                               import typed
from   quex.blackboard                                      import setup as Setup
from   quex.constants                                       import E_R

@typed(CaMap=CountActionMap)
def do(ModeName, CaMap, 
       OpenerPattern,           CloserPattern, 
       OpenerSuppressorPattern, CloserSuppressorPattern,
       DoorIdExit, ReloadState, dial_db, 
       NestedF=True):
    def _get_finalized_sm(P, CaMap):
        if P is None: return
        else:         return P.finalize(CaMap).sm

    opener            = _get_finalized_sm(OpenerPattern, CaMap)
    closer            = _get_finalized_sm(CloserPattern, CaMap)
    closer_suppressor = _get_finalized_sm(CloserSuppressorPattern, CaMap)
    opener_suppressor = _get_finalized_sm(OpenerSuppressorPattern, CaMap)

    LOOP_sm_idx  = get_state_machine_id()
    LOOP_door_id = DoorID.state_machine_entry(LOOP_sm_idx, dial_db)

    first_set = NumberSet.from_union_of_iterable([
        opener.get_beginning_character_set(),
        closer.get_beginning_character_set(),
        opener_suppressor.get_beginning_character_set(),
        closer_suppressor.get_beginning_character_set()
    ])
    not_first_set = first_set.get_complement(Setup.buffer_encoding.source_set)

    not_first_repeated_sm = beautifier.do(
        repeat.do(DFA.from_character_set(not_first_set), min_repetition_n=1)
    )
    first_sm              = DFA.from_character_set(first_set)

    dfa_code_list = [
        (not_first_repeated_sm, "<not first repeated>", True, [
                Op.GotoDoorId(LOOP_door_id)]),
        (first_sm, "<first>", True, [
                Op.GotoDoorId(LOOP_door_id)]),
    ]

    if NestedF: # Todo: pass as argument!
        dfa_code_list.extend([
            (opener, "<opener>", True, [
                    Op.Increment(E_R.Counter),
                    Op.GotoDoorId(LOOP_door_id)]),
            (closer, "<closer>", True, [
                    Op.Decrement(E_R.Counter),
                    Op.GotoDoorIdIfCounterEqualZero(DoorIdExit),
                    Op.GotoDoorId(LOOP_door_id)])
        ])
    else:
        dfa_code_list.append(
            (closer, "<closer>", True, [
                    Op.GotoDoorId(DoorIdExit)])
        )

    if closer_suppressor.is_Empty():
        closer_suppressor_closer = beautifier.do(
            sequentialize.do([closer_suppressor, closer])
        )
        dfa_code_list.append(
            (closer_suppressor_closer, "<closer suppressor + closer>", True, [
                Op.GotoDoorId(LOOP_door_id)]))

    if not opener_suppressor.is_Empty():
        opener_suppressor_opener = beautifier.do(
            sequentialize.do([opener_suppressor, opener])
        )
        dfa_code_list.append(
            (opener_suppressor_opener, "<opener suppressor + opener>", True, [ 
                Op.GotoDoorId(LOOP_door_id)]))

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
    count_cmd_factory = CountCmdFactory(ModeName, CaMap, AllowConstTermsF=False)
    dfa_code_list     = insertCountCmdList(count_cmd_factory, dfa_code_list, 
                                           BeatifyF=False)
    count_cmd_factory.run_time_counter_f = True # See PasspartoutCounterCall

    on_before_entry = OpList(
        Op.Assign(E_R.LexemeStartP, E_R.InputP),
    )

    analyzer = dfa_code_list_to_analyzer(dfa_code_list, LOOP_sm_idx, 
                                         ReloadState, dial_db, 
                                         OnBeforeEntry  = on_before_entry,
                                         OnBeforeReload = OpList_on_before_reload_if_lexeme_is_not_maintained(ModeName))

    terminal_list = [
        TerminalCmdList(dfa.get_id(), code, name, dial_db)
        for dfa, name, code in dfa_code_list
    ]

    if NestedF: required_register_set = set([E_R.Counter])
    else:       required_register_set = set()


    return [ analyzer ], terminal_list, \
           required_register_set, \
           count_cmd_factory.run_time_counter_f
