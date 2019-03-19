from   quex.input.code.core                                 import CodeTerminal
from   quex.engine.analyzer.terminal.factory                import CountCmdFactory
from   quex.engine.analyzer.terminal.core                   import TerminalCmdList
from   quex.engine.analyzer.door_id_address_label           import DoorID
from   quex.engine.loop.common                              import OpList_on_before_reload_if_lexeme_is_not_maintained, \
                                                                   dfa_code_list_to_analyzer
import quex.engine.loop.core                                as     loop
from   quex.engine.loop.indentation_counter                 import _add_pair
from   quex.engine.misc.interval_handling                   import NumberSet, NumberSet_All
from   quex.engine.counter                                  import CountActionMap
from   quex.engine.operations.operation_list                import Op, OpList
from   quex.engine.state_machine.core                       import DFA
import quex.engine.state_machine.construction.sequentialize as     sequentialize
import quex.engine.state_machine.construction.repeat        as     repeat
from   quex.engine.state_machine.index                      import get_state_machine_id
import quex.engine.state_machine.algorithm.beautifier       as     beautifier
import quex.engine.analyzer.door_id_address_label           as     dial
from   quex.engine.analyzer.terminal.core                   import Terminal
from   quex.engine.misc.tools                               import typed
from   quex.blackboard                                      import Lng, setup as Setup
from   quex.constants                                       import E_R

@typed(CaMap=CountActionMap)
def do(ModeName, CaMap, OpenerPattern, CloserPattern, 
       OpenerSuppressorPattern, CloserSuppressorPattern,
       DoorIdExit, ReloadState, dial_db):
    """
                                    .---<---+----------<------+------------------.
                                    |       |                 |                  |
                                    |       | not             | open_n += 1      |  
                                  .------.  | Closer[0]       |                  |
       -------------------------->| Loop +--'                 |                  |
                                  |      |                    | yes              | 
                                  |      |                    |                  |
                                  |      |          .-------------.              |
                                  |      +----->----| Opener[1-N] |              |
                                  |      |          |      ?      |              |
                                  |      |          '-------------'              |
                                  |      |                                       | open_n > 0
                                  |      |          .-------------.              | 
                                  |      +----->----| Closer[1-N] |--------------+------> RESTART
                                  |      |          |      ?      | open_n -= 1    else
                                  |      |          '-------------'             
                                  |      |                             
                                  |  BLC +-->-.  
                              .->-|      |     \                 Reload State 
            .-DoorID(S, 1)--./    '------'      \            .------------------.
         .--| after_reload  |                    \          .---------------.   |
         |  '---------------'                     '---------| before_reload |   |
         |                                                  '---------------'   |
         '---------------------------------------------------|                  |
                                                     success '------------------'     
                                                                     | failure      
                                                                     |            
                                                              .---------------.       
                                                              | SkipRangeOpen |       
                                                              '---------------'                                                                   

    """
    psml, \
    iid_aux_reentry = _get_state_machine_vs_terminal_list(SuppressedCloserSm, SuppressedOpenerSm,
                                                          CloserPattern, OpenerPattern, DoorIdExit, dial_db)

    if ReloadState: engine_type = ReloadState.engine_type
    else:           engine_type = None

    # The first opening pattern must have matched --> counter = 1
    entry_op_list = OpList(Op.AssignConstant(E_R.Counter, 1))

    analyzer_list,         \
    terminal_list,         \
    loop_map,              \
    door_id_loop,          \
    required_register_set, \
    run_time_counter_f     = loop.do(CaMap,
                                     BeforeEntryOpList          = entry_op_list,
                                     OnLoopExitDoorId           = DoorIdExit,
                                     EngineType                 = engine_type,
                                     ReloadStateExtern          = ReloadState,
                                     ParallelSmTerminalPairList = psml,
                                     dial_db                    = dial_db,
                                     ModeName                   = ModeName) 

    reentry_op_list = [
        Op.GotoDoorId(door_id_loop)
    ]
    terminal_list.append(
        Terminal(CodeTerminal(Lng.COMMAND_LIST(reentry_op_list, dial_db)),
                 Name        = "<SKIP NESTED RANGE REENTRY>",
                 IncidenceId = iid_aux_reentry, 
                 dial_db     = dial_db)
    )

    required_register_set.add(E_R.Counter)
    return analyzer_list, \
           terminal_list, \
           required_register_set, \
           run_time_counter_f

def _get_state_machine_vs_terminal_list(SuppressedCloserSm, SuppressedOpenerSm, 
                                        CloserPattern, OpenerPattern, DoorIdExit, dial_db): 
    """Additionally to all characters, the loop shall walk along the 'closer'.
    If the closer matches, the range skipping exits. Characters need to be 
    counted properly.

    RETURNS: [0] list(state machine, terminal)
             [1] incidence id of auxiliary terminal that goto-s to the
                 loop entry.

    The auxiliary terminal is necessary since the DoorID of the loop entry
    cannot be known beforehand.
    """
    # DoorID of loop entry cannot be known beforehand.
    # => generate an intermediate door_id from where the loop is entered.
    iid_aux_reentry     = dial.new_incidence_id()
    door_id_aux_reentry = dial.DoorID.incidence(iid_aux_reentry, dial_db)

    # Opener Pattern Reaction
    opener_op_list = [
        Op.Increment(E_R.Counter),
        Op.GotoDoorId(door_id_aux_reentry)
    ]

    # Closer Pattern Reaction
    closer_op_list = [
        Op.Decrement(E_R.Counter),
        Op.GotoDoorIdIfCounterEqualZero(DoorIdExit),
        Op.GotoDoorId(door_id_aux_reentry)
    ]

    def sm_terminal_pair(Pattern, Name, OpList, dial_db):
        sm       = Pattern.get_cloned_sm(StateMachineId=dial.new_incidence_id())
        terminal = loop.MiniTerminal(Lng.COMMAND_LIST(OpList, dial_db), 
                                     Name, sm.get_id())
        return sm, terminal

    smt_list = [ 
        sm_terminal_pair(OpenerPattern, "<SKIP NESTED RANGE OPENER>",
                         opener_op_list, dial_db),
        sm_terminal_pair(CloserPattern, "<SKIP NESTED RANGE CLOSER>",
                         closer_op_list, dial_db)
    ]

    _add_pair(smt_list, SuppressedCloserSm.clone(),
              "<SKIP RANGE SUPPRESSED CLOSER>", dial_db)

    _add_pair(smt_list, SuppressedOpenerSm.clone(),
              "<SKIP RANGE SUPPRESSED OPENER>", dial_db)

    return smt_list, iid_aux_reentry

def do(ModeName, CaMap, 
       OpenerPattern, CloserPattern, 
       OpenerSuppressorPattern, CloserSuppressorPattern,
       DoorIdExit, ReloadState, dial_db):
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
        (not_first_repeated_sm, "<not first repeated>", [
                Op.GotoDoorId(LOOP_door_id)
             ]),
        (first_sm, "<first>", [
                Op.GotoDoorId(LOOP_door_id)
             ]),
        (opener, "<opener>", [
                Op.Increment(E_R.Counter),
                Op.GotoDoorId(LOOP_door_id)
             ]),
        (closer, "<closer>", [
                Op.Decrement(E_R.Counter),
                Op.GotoDoorIdIfCounterEqualZero(DoorIdExit),
                Op.GotoDoorId(LOOP_door_id)
             ]),
        ]

    if closer_suppressor.is_Empty():
        closer_suppressor_closer = beautifier.do(
            sequentialize.do([closer_suppressor, closer])
        )
        dfa_code_list.append(
            (closer_suppressor_closer, "<closer suppressor + closer>", [
                Op.GotoDoorId(LOOP_door_id)
             ]))

    if not opener_suppressor.is_Empty():
        opener_suppressor_opener = beautifier.do(
            sequentialize.do([opener_suppressor, opener])
        )
        dfa_code_list.append(
            (opener_suppressor_opener, "<opener suppressor + opener>", [ 
                Op.GotoDoorId(LOOP_door_id)
             ]))

    # Insert count code at front
    count_cmd_factory = CountCmdFactory(ModeName, CaMap)
    dfa_code_list = [
        (dfa, name, count_cmd_factory.get(dfa) + op_list)
        for dfa, name, op_list in dfa_code_list
    ]

    on_before_entry = OpList(
        Op.Assign(E_R.LexemeStartP, E_R.InputP),
    )

    extra_CmdList_before_begin = [ Op.AssignConstant(E_R.Counter,1) ]
    analyzer = dfa_code_list_to_analyzer(dfa_code_list, LOOP_sm_idx, 
                                         ReloadState, dial_db, 
                                         OnBeforeEntry  = on_before_entry,
                                         OnBeforeReload = OpList_on_before_reload_if_lexeme_is_not_maintained(ModeName))

    count_cmd_factory.run_time_counter_f = True # See PasspartoutCounterCall

    terminal_list = [
        TerminalCmdList(dfa.get_id(), code, name, dial_db)
        for dfa, name, code in dfa_code_list
    ]

    return [ analyzer ], terminal_list, \
           set([E_R.Counter, E_R.LoopRestartP]), \
           count_cmd_factory.run_time_counter_f, \
           extra_CmdList_before_begin
