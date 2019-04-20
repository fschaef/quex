"""
_______________________________________________________________________________

PURPOSE: Reduction of run-time effort of the lexical analyzer. 

Acceptance and input position storages may be spared depending on the paths of
the state machine graph. 
_______________________________________________________________________________
EXPLANATION:

Formally an FSM consists of a set of states that are related by their
transitions. Each state is an object of class FSM_State and has the following
components:

    * entry:          actions to be performed at the entry of the state.

    * input:          what happens to get the next character.

    * transition_map: a map that tells what state is to be entered 
                      as a reaction to the current input character.

There's global 'drop-out' state which has entries from each state. The entries
of the 'drop-out' state inhibit the operations upon drop-out of each state.

_______________________________________________________________________________
(C) 2010-2019 Frank-Rene Schaefer
ABSOLUTELY NO WARRANTY
_______________________________________________________________________________
"""

from   quex.engine.analyzer.door_id_address_label   import DialDB
import quex.engine.analyzer.trace_analysis.core                    as trace_analysis
import quex.engine.analyzer.trace_analysis.position_register_map   as position_register_map
from   quex.engine.analyzer.state.entry             import Entry
from   quex.engine.analyzer.state.core              import Processor, \
                                                           FSM_State, \
                                                           ReloadState
import quex.engine.operations.operation_list_on_drop_out  as operation_list_on_drop_out
from   quex.engine.analyzer.state.entry_action      import TransitionAction
from   quex.engine.operations.operation_list        import Op, \
                                                           OpList
import quex.engine.analyzer.mega_state.analyzer     as     mega_state_analyzer
import quex.engine.analyzer.engine_supply_factory   as     engine
import quex.engine.state_machine.construction.combination as     combination

from   quex.engine.state_machine.core               import DFA
from   quex.engine.state_machine.state.single_entry import SeAccept      
import quex.engine.state_machine.algebra.reverse    as     reverse
import quex.engine.misc.error                       as     error

from   quex.engine.misc.tools                       import typed
from   quex.blackboard  import setup as Setup, \
                               signal_lexatoms
from   quex.constants   import E_IncidenceIDs, \
                               E_TransitionN, \
                               E_Op, \
                               E_R, \
                               E_StateIndices

from   collections      import defaultdict
import itertools
from   operator         import attrgetter, itemgetter

@typed(dial_db=DialDB)
def do(SmOrSmList, EngineType=engine.FORWARD, 
       ReloadStateExtern=None, OnBeforeReload=None, OnAfterReload=None, 
       OnBeforeEntry=None, dial_db=None, OnReloadFailureDoorId=None, CutF=True, 
       ReverseF=False, StateMachineId=None, AlllowInitStateAcceptF=False, MaintainRegistersF=False):
    assert dial_db is not None

    SM = _prepare(SmOrSmList, StateMachineId, ReverseF, AlllowInitStateAcceptF, CutF)

    # Generate FSM from DFA
    analyzer = FSM_Builder.do(SM, EngineType, ReloadStateExtern, 
                              OnBeforeEntry, dial_db=dial_db, 
                              MaintainRegistersF=MaintainRegistersF, 
                              OptimizeF=True,
                              PrepareReloadF=True,
                              OnBeforeReload=OnBeforeReload,
                              OnAfterReload=OnAfterReload,
                              OnReloadFailureDoorId=OnReloadFailureDoorId)

    # FSM_State.transition_map:        Interval --> DoorID
    # MegaState.transition_map:        Interval --> TargetByStateKey
    #                               or Interval --> DoorID
    return analyzer

class FSM_Builder:
    def __init__(self, SM, EngineType, dial_db):
        self.__r = FSM(EngineType, SM.init_state_index, dial_db)

    @classmethod
    @typed(SM=DFA, EngineType=engine.Base, OnBeforeEntry=(OpList, None))
    def do(cls, SM, EngineType, ReloadStateExtern=None, OnBeforeEntry=None, dial_db=None, MaintainRegistersF=False, OptimizeF=False, PrepareReloadF=False, OnBeforeReload=None, OnAfterReload=None, OnReloadFailureDoorId=None):
        """ReloadStateExtern is only to be specified if the analyzer needs
        to be embedded in another one.
        """
        builder = cls(SM, EngineType, dial_db) \
           .analyse_and_prepare_state_entries_and_drop_outs(SM, EngineType, OnBeforeEntry, MaintainRegistersF) \

        if OptimizeF:
           builder.optimize() 

        if PrepareReloadF:
           builder.prepare_reload(EngineType, ReloadStateExtern, OnBeforeReload, OnAfterReload, OnReloadFailureDoorId) \

        if Setup.compression_type_list: 
           builder.find_and_construct_mega_states()

        return builder.result

    @property
    def result(self):
        return self.__r

    def analyse_and_prepare_state_entries_and_drop_outs(self, SM, EngineType, OnBeforeEntry=None, MaintainRegistersF=False):
        if OnBeforeEntry is None: OnBeforeEntry = OpList()

        result = self.__r
        result._prepare_states(SM, OnBeforeEntry)
        if   EngineType.is_BACKWARD_INPUT_POSITION():
            self.__prepare_entries_and_drop_out_without_position_recovery(EngineType, SM,
                                                 operation_list_on_drop_out.do_backward_input_position_detection)
        elif EngineType.is_BACKWARD_PRE_CONTEXT():
            self.__prepare_entries_and_drop_out_without_position_recovery(EngineType, SM,
                                                 operation_list_on_drop_out.do_backward_pre_context)
        else:
            # (*) PathTrace database
            if MaintainRegistersF: state_info_db = trace_analysis.pseudo(SM, result._to_db)
            else:                  state_info_db = trace_analysis.do(SM, result._to_db)

            self.__prepare_entries_and_drop_out(EngineType, state_info_db, MaintainRegistersF)

        return self

    def optimize(self):
        """Use information about position storage registers that can be shared.
           Replace old register values with new ones.
        """
        result = self.__r
        for state in result.state_db.itervalues():
            state.entry.replace_position_registers(result.position_register_map)
            state.entry.delete_superfluous_commands()

        result.drop_out.entry.replace_position_registers(result.position_register_map)
        return self

    def prepare_reload(self, EngineType, ReloadStateExtern, OnBeforeReload, OnAfterReload, OnReloadFailureDoorId):
        result = self.__r
        self._prepare_reload_state(ReloadStateExtern, EngineType)

        # DoorID-s required by '.prepare_for_reload()'
        result.prepare_DoorIDs()

        # Prepare the reload BEFORE mega state compression!
        # (Null-operation, in case no reload required.)
        # TransitionMap:              On BufferLimitCode --> ReloadState
        # ReloadState.door of state:  OnBeforeReload
        #                             prepare goto on reload success and reload fail
        # State.door of ReloadState:  OnAfterReload (when reload was a success).
        for si, state in sorted(result.state_db.iteritems(), key=itemgetter(0)):
            # Null-operation, in case no reload required.
            state.prepare_for_reload(result, OnBeforeReload, OnAfterReload,
                                     OnFailureDoorId=OnReloadFailureDoorId) 
        return self

    def _prepare_reload_state(self, ReloadStateExtern, EngineType):
        result = self.__r
        if ReloadStateExtern is None:
            result.reload_state          = ReloadState(EngineType=EngineType, dial_db=result.dial_db)
            result.reload_state_extern_f = False
        else:
            result.reload_state          = ReloadStateExtern
            result.reload_state_extern_f = True

    def __prepare_entries_and_drop_out_without_position_recovery(self, EngineType, SM, _getCmdListOnDropOut):
        """ATTENTION: This only works, if no input position need to be stored at any time.

        """
        result = self.__r
        if hasattr(EngineType, "bipd_incidence_id"): bipd_incidence_id = EngineType.bipd_incidence_id()
        else:                                        bipd_incidence_id = None

        for state_index, state in sorted(SM.states.iteritems(), key=itemgetter(0)):
            if not result.state_db[state_index].transition_map.has_drop_out(): continue
            result.drop_out.entry.enter_OpList(E_StateIndices.DROP_OUT, 
                                             state_index, 
                                             _getCmdListOnDropOut(state, result.dial_db, bipd_incidence_id))
                                                  
        result._position_register_map = None

    def __prepare_entries_and_drop_out(self, EngineType, state_info_db, MaintainRegistersF):
        """This is the 'heart' of the whole analysis.
        """
        result = self.__r
        # (*) Drop Out Behavior
        #     The PathTrace objects tell what to do at drop_out. From this, the
        #     required entry actions of states can be derived.
        self._configure_all_drop_outs(state_info_db)

        # (*) Entry Behavior
        #     Implement the required entry actions.
        self._configure_all_entries(state_info_db) 

        # (*) Position Register Map (Used in 'optimizer.py')
        if EngineType.requires_position_register_map():
            result._position_register_map = position_register_map.do(state_info_db)
        else:
            result._position_register_map = None

        result._state_brief_db_for_printing = state_info_db

    def _configure_all_drop_outs(self, state_info_db):
        result = self.__r
        for si, state_info in sorted(state_info_db.iteritems(), key=itemgetter(0)):
            if not result.state_db[si].transition_map.has_drop_out(): continue

            op_list = self._drop_out_configure(si, state_info, 
                                              state_info_db.acceptance_condition_db)
            result.drop_out.entry.enter_OpList(E_StateIndices.DROP_OUT, si, op_list)
        
    def _drop_out_configure(self, StateIndex, state_brief, acceptance_condition_db):
        """____________________________________________________________________
        Every analysis step ends with a 'drop-out'. At this moment it is
        decided what pattern has won. Also, the input position pointer must be
        set so that it indicates the right location where the next step starts
        the analysis. 

        Consequently, a drop-out action contains two elements:

         -- Acceptance: Either the winning pattern's acceptance id is determined
            from the state machine's graph, or it is given by the setting of
            variable 'last_acceptance' (as set by the accepting state). 

         -- Terminal Router: Modify input position for next analysis step and
            goto terminal correspondent to the winning pattern (by acceptance_id).
        _______________________________________________________________________
        """
        result = self.__r
        if state_brief.restore.acceptance_sequence is not None:
            # UNIFORM Acceptance scheme for all paths through the state.
            #     -- Apply the uniform accepter. 
            #     -- No related state needs to store acceptance.
            accepter = Op.Accepter() 
            accepter.content.absorb((acceptance_condition_db[acceptance_id], acceptance_id) 
                                    for acceptance_id in state_brief.restore.acceptance_sequence) 
        else:
            # NON-UNIFORM: Different paths result in different acceptances schemes.
            # -- The acceptance must be stored in the state where it occurs, 
            # -- It must be restored in 'this' state.
            accepter = None # Only rely on 'last_acceptance' being stored.

        # (*) Terminal Router
        terminal_router = Op.RouterByLastAcceptance()
        for acceptance_id, restore_brief in state_brief.restore.position_db.iteritems():
            terminal_router.content.add(acceptance_id, 
                                        restore_brief.transition_n_since_positioning)

        return operation_list_on_drop_out.do(accepter, terminal_router)

    def _configure_all_entries(self, state_info_db):
        """DropOut objects may rely on acceptances and input positions being 
           stored. This storage happens at state entries.
           
           Function 'drop_out_configure()' registers which states have to store
           the input position and which ones have to store acceptances. These
           tasks are specified in the two members:

                 require_acceptance_storage_db
                 position_storage_db

           It is tried to postpone the storing as much as possible along the
           state paths from store to restore. Thus, some states may not have to
           store, and thus the lexical analyzer becomes a little faster.
        """
        result = self.__r
        self._implement_required_acceptance_storage(state_info_db)
        self._implement_required_position_storage(state_info_db)

    def _implement_required_acceptance_storage(self, state_info_db):
        """
        Storing Acceptance / Postpone as much as possible.
        
        The stored 'last_acceptance' is only needed at the first time
        when it is restored. So, we could walk along the path from the 
        accepting state to the end of the path and see when this happens.
        
        Critical case:
        
          State V --- "acceptance = A" -->-.
                                            \
                                             State Y ----->  State Z
                                            /
          State W --- "acceptance = B" -->-'
        
        That is, if state Y is entered from state V is shall store 'A'
        as accepted, if it is entered from state W is shall store 'B'.
        In this case, we cannot walk the path further, and say that when
        state Z is entered it has to store 'A'. This would cancel the
        possibility of having 'B' accepted here. There is good news:
        
        ! During the 'drop_out_configure()' the last acceptance is restored    !
        ! if and only if there are at least two paths with differing           !
        ! acceptance patterns. Thus, it is sufficient to consider the restore  !
        ! of acceptance in the drop_out as a terminal condition.               !

        EXCEPTION:

        When a state is reached that is part of '__dangerous_positioning_state_set'
        then it is not safe to assume that all sub-paths have been considered.
        The acceptance must be stored immediately.
        """
        result = self.__r
        # Not Postponed: Collected acceptances to be stored in the acceptance states itself.
        #
        # Here, storing Acceptance cannot be deferred to subsequent states, because
        # the first state that restores acceptance is the acceptance state itself.
        #
        # (1) Restore only happens if there is non-uniform acceptance. See 
        #     function 'drop_out_configure(...)'. 
        # (2) Non-uniform acceptance only happens, if there are multiple paths
        #     to the same state with different trailing acceptances.
        # (3) If there was an absolute acceptance, then all previous trailing 
        #     acceptance were deleted (longest match). This contradicts (2).
        #
        # (4) => Thus, there are only pre-contexted acceptances in such a state.
        #
        # It is possible that a deferred acceptance are already present in the doors. But, 
        # since they all come from trailing acceptances, we know that the acceptance of
        # this state preceeds (longest match). Thus, all the acceptances we add here 
        # preceed the already mentioned ones. Since they all trigger on lexemes of the
        # same length, the only precendence criteria is the acceptance_id.
        # 
        for si, state_brief in state_info_db.iteritems():
            entry = result.state_db[si].entry
            for acceptance_id in state_brief.store.acceptance_sequence:
                entry.add_Accepter_on_all(state_info_db.acceptance_condition_db[acceptance_id], 
                                          acceptance_id)

    def _implement_required_position_storage(self, state_info_db):
        """
        Store Input Position / Postpone as much as possible.

        Before we do not reach a state that actually restores the position, it
        does make little sense to store the input position. 

                         Critical Point: Loops and Forks

        If a loop is reached then the input position can no longer be determined
        by the transition number. The good news is that during 'drop_out_configure'
        any state that has undetermined positioning restores the input position.
        Thus 'restore_position_f(register)' is enough to catch this case.
        """
        result = self.__r
        def iterable(state_info_db):
            for storing_si, state_brief in state_info_db.iteritems():
                for acceptance_id, target_states_in_direction_of_restore in state_brief.store.position_db.iteritems():
                    for target_si in target_states_in_direction_of_restore: 
                        yield storing_si, acceptance_id, target_si

        for storing_si, acceptance_id, target_si in iterable(state_info_db):
            # Store input position upon entry into successor states of the 
            # position storing state.
            acceptance_condition_set = state_info_db.acceptance_condition_db[acceptance_id] 
            entry                    = result.state_db[target_si].entry
            entry.add_StoreInputPosition(StateIndex       = target_si, 
                                         FromStateIndex   = storing_si, 
                                         AccConditionSet  = acceptance_condition_set,
                                         PositionRegister = acceptance_id, 
                                         Offset           = 0)

    def find_and_construct_mega_states(self):
        result = self.__r
        mega_state_analyzer.do(result)
        # Prepare Reload:
        # (Null-operation, in case no reload required.)
        # TransitionMap:                  On BufferLimitCode --> ReloadState
        # ReloadState.door of mega state: Router to doors of implemented states.
        for state in result.mega_state_list:
            state.prepare_again_for_reload(result) 

        return self


class FSM:
    """A 'FSM', in Quex-Lingo, is a finite state automaton where entries 
    from different transitions are each associated with dedicated actions.

                  events
           ...   ----->---[ Action 0 ]---.               .--->   ...
                                          \     .-----.-'
           ...   ----->---[ Action 1 ]-----+---( State )----->   ...
                                          /     '-----'
           ...   ----->---[ Action 2 ]---'        

    A 'FSM' must be considered in contrast to a 'DFA', a finite state machine
    where all transitions into a state trigger the same action.
    """
    def __init__(self, EngineType, InitStateIndex, dial_db):
        self.__engine_type      = EngineType
        self.__init_state_index = InitStateIndex
        self.__state_db         = {}
        self.dial_db            = dial_db
        self.drop_out           = Processor(E_StateIndices.DROP_OUT, Entry(self.dial_db))
        self.__state_machine_id = None

    @typed(SM=DFA, OnBeforeEntry=OpList)
    def _prepare_states(self, SM, OnBeforeEntry):
        self.__acceptance_state_index_list = SM.acceptance_state_index_list()
        self.__state_machine_id            = SM.get_id()

        # (*) From/To Databases
        #
        #     from_db:  state_index --> states from which it is entered.
        #     to_db:    state_index --> states which it enters
        #
        self._to_db   = SM.get_to_db()
        self._from_db = SM.get_from_db()

        # (*) Prepare FSM_State Objects
        self.__state_db.update(
            (state_index, self.prepare_state(state, state_index, OnBeforeEntry))
            for state_index, state in sorted(SM.states.iteritems(), key=itemgetter(0))
        )

        self.__mega_state_list          = []
        self.__non_mega_state_index_set = set(state_index for state_index in SM.states.iterkeys())

    def add_mega_states(self, MegaStateList):
        """Add MegaState-s into the analyzer and remove the states which are 
        represented by them.
        """
        for mega_state in MegaStateList:
            state_index_set = mega_state.implemented_state_index_set()
            for state_index in state_index_set:
                self.remove_state(state_index)

        self.__mega_state_list          = MegaStateList
        self.__non_mega_state_index_set = set(self.__state_db.iterkeys())

        self.__state_db.update(
           (mega_state.index, mega_state) for mega_state in MegaStateList
        )

    def remove_state(self, StateIndex):
        if StateIndex in self.__non_mega_state_index_set:
            self.__non_mega_state_index_set.remove(StateIndex)
        self.__state_db.pop(StateIndex)

    @property
    def mega_state_list(self):             return self.__mega_state_list
    @property
    def non_mega_state_index_set(self):    return self.__non_mega_state_index_set
    @property
    def trace_db_for_printing(self):       return self.__trace_db_for_printing
    @property
    def state_brief_db_for_printing(self): return self._state_brief_db_for_printing
    @property
    def state_db(self):                    return self.__state_db
    @property
    def init_state_index(self):            return self.__init_state_index
    @property
    def position_register_map(self):       return self._position_register_map
    @property
    def state_machine_id(self):            return self.__state_machine_id
    @property
    def engine_type(self):                 return self.__engine_type
    @property
    def to_db(self):
        """Map: state_index --> list of states which can be reached starting from state_index."""
        return self._to_db
    @property
    def from_db(self):
        """Map: state_index --> list of states which which lie on a path to state_index."""
        return self._from_db

    def iterable_target_state_indices(self, StateIndex):
        for i in sorted(self.__state_db[StateIndex].map_target_index_to_character_set.iterkeys()):
            yield i
        yield None

    @typed(OnBeforeEntry=OpList)
    def prepare_state(self, OldState, StateIndex, OnBeforeEntry):
        """Prepares states to increment the input/read pointer and dereferences it
        to access the lexatom for the state transition triggering.
        
        REQUIRES: 'self.init_state_forward_f', 'self.engine_type', 'self._from_db'.
        """
        state = FSM_State.from_State(OldState, StateIndex, self.engine_type, 
                                     self.dial_db)

        cmd_list = []
        if self.engine_type.is_BACKWARD_PRE_CONTEXT():
            cmd_list.extend(
                 Op.PreContextOK(cmd.acceptance_id()) 
                 for cmd in OldState.single_entry.get_iterable(SeAccept)
            )

        if self.engine_type.is_FORWARD(): cmd_list.append(Op.Increment(E_R.InputP))
        else:                             cmd_list.append(Op.Decrement(E_R.InputP))

        if state.transition_map is None and False: 
            # NOTE: We need a way to disable this exception for PathWalkerState-s(!)
            #       It's safe, not to allow it, in general.
            #------------------------------------------------------------------------
            # If the state has no further transitions then the input character does 
            # not have to be read. This is so, since without a transition map, the 
            # state immediately drops out. The drop out transits to a terminal. 
            # Then, the next action will happen from the init state where we work
            # on the same position. If required the reload happens at that moment,
            # NOT before the empty transition block.
            #
            # This is not true for Path Walker States, so we offer the option 
            # 'ForceInputDereferencingF'
            assert StateIndex != self.init_state_index # Empty state machine! --> impossible

        else:
            cmd_list.append(Op.InputPDereference())

        ta = TransitionAction(OpList.from_iterable(cmd_list))

        # NOTE: The 'from reload transition' is implemented by 'prepare_for_reload()'
        for source_state_index in self._from_db[StateIndex]: 
            assert source_state_index != E_StateIndices.BEFORE_ENTRY
            state.entry.enter(StateIndex, source_state_index, ta.clone())

        if StateIndex == self.init_state_index:
            if self.engine_type.is_FORWARD():
                on_entry_op_list = OnBeforeEntry.clone()
                on_entry_op_list.append(Op.InputPDereference())
                ta = TransitionAction(on_entry_op_list)
            state.entry.enter_state_machine_entry(self.__state_machine_id, 
                                                  StateIndex, ta)

        return state

    def prepare_DoorIDs(self):
        """Assign DoorID-s to transition actions and relate transitions to DoorID-s.
        """
        for si, state in sorted(self.__state_db.iteritems(), key=itemgetter(0)):
            state.entry.categorize(state.index)

        self.drop_out.entry.categorize(E_StateIndices.DROP_OUT)

        for si, state in sorted(self.__state_db.iteritems(), key=itemgetter(0)):
            assert state.transition_map is not None
            state.transition_map = state.transition_map.relate_to_DoorIDs(self, state.index)

        return 

    def drop_out_DoorID(self, StateIndex):
        """RETURNS: DoorID of the drop-out catcher for the state of the given
                    'StateIndex'
                    None -- if there is no drop out for the given state.
        """
        drop_out_door_id = self.drop_out.entry.get_door_id(E_StateIndices.DROP_OUT, StateIndex)
        #assert drop_out_door_id is not None
        return drop_out_door_id
                                      
    def init_state(self):
        return self.state_db[self.init_state_index]

    def get_depth_db(self):
        """Determine a database which tells about the minimum distance to the initial state.

            map: state_index ---> min. number of transitions from the initial state.

        """
        depth_db = { self.__init_state_index: 0, }

        work_set   = set(self.__state_db.keys())
        work_set.remove(self.__init_state_index)
        last_level = set([ self.__init_state_index ])
        level_it   = itertools.count(start=1)
        while len(work_set):
            level_i    = next(level_it)
            len_before = len(work_set)
            this_level = set()
            for state_index in last_level:
                for i in self.iterable_target_state_indices(state_index):
                    if   i not in work_set: continue
                    elif i in depth_db:     continue 
                    depth_db[i] = level_i
                    this_level.add(i)
                    work_set.remove(i)
            assert len_before != len(work_set), "There are orphaned states!" 
            last_level = this_level

        return depth_db

    def last_acceptance_variable_required(self):
        """If one entry stores the last_acceptance, then the 
           correspondent variable is required to be defined.
        """
        if not self.__engine_type.is_FORWARD(): 
            return False
        for entry in itertools.imap(lambda x: x.entry, self.__state_db.itervalues()):
            if entry.has_command(E_Op.Accepter): return True
        return False

    def is_init_state_forward(self, StateIndex):
        return StateIndex == self.init_state_index and self.engine_type.is_FORWARD()     
                
    def __iter__(self):
        for x in self.__state_db.values():
            yield x

    def __repr__(self):
        # Provide some type of order that is oriented towards the content of the states.
        # This helps to compare analyzers where the state identifiers differ, but the
        # states should be the same.
        def order(X):
            side_info = 0
            if len(X.transition_map) != 0: 
                side_info = max(trigger_set.size() for trigger_set, t in X.transition_map)
            return (len(X.transition_map), side_info, X.index)

        txt = [ repr(state) for state in sorted(self.__state_db.itervalues(), key=order) ]
        return "".join(txt)

def _prepare(SmOrSmList, StateMachineId, ReverseF, AlllowInitStateAcceptF, CutF):
    def treat(sm, ReverseF):
        backup_id = sm.get_id()
        ok_f, sm = Setup.buffer_encoding.do_state_machine(sm) 
        if not ok_f:
            error.warning("Pattern contains elements not found in engine codec '%s'.\n" % Setup.buffer_encoding.name \
                          + "(Buffer element size is %s [byte])" % Setup.lexatom.size_in_byte,
                          sm.sr)

        if ReverseF:
            sm = reverse.do(sm, EnsureDFA_f=True)
        sm.set_id(backup_id)
        return sm

    if type(SmOrSmList) != list:
        SM = treat(SmOrSmList, ReverseF)
    else:
        assert SmOrSmList
        sm_list = [ treat(sm, ReverseF) for sm in SmOrSmList ]
        SM = combination.do(sm_list, FilterDominatedOriginsF=False, 
                            AlllowInitStateAcceptF=AlllowInitStateAcceptF)
        SM.sr = sm_list[0].sr

    if StateMachineId is not None:
        SM.set_id(StateMachineId)

    if CutF:
        error_name = SM.delete_named_number_list(signal_lexatoms(Setup)) 
        if error_name:
            error.log("Pattern is empty after deletion of signal lexatom '%s'" % error_name,
                      SM.sr)

    return SM

