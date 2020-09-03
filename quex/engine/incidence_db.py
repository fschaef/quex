# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
from   quex.engine.misc.tools                import typed
from   quex.engine.analyzer.terminal.factory import TerminalFactory
import quex.engine.misc.error                as     error
from   quex.input.code.base                  import CodeFragment, \
                                                    SourceRef_DEFAULT
from   quex.input.code.core                  import CodeTerminal
from   quex.input.setup                      import NotificationDB
from   quex.blackboard import standard_incidence_db, \
                              standard_incidence_db_is_mandatory, \
                              standard_incidence_db_get_terminal_type, \
                              E_IncidenceIDs, \
                              Lng

class IncidenceDB(dict):
    """Database of CodeFragments related to 'incidences'.
    ---------------------------------------------------------------------------

                      incidence_id --> [ CodeFragment ]

    If the 'mode_option_info_db[option_name]' mentions that there can be 
    no multiple definitions or if the options can be overwritten than the 
    list of OptionSetting-s must be of length '1' or the list does not exist.

    ---------------------------------------------------------------------------
    """
    @staticmethod
    def from_iterable(iterable):
        result = IncidenceDB()
        result.update(iterable)
        return result

    @staticmethod
    def from_BaseModeSequence(BaseModeSequence):
        """Collects the content of the 'incidence_db' member of this mode and
        its base modes. Incidence handlers can only defined ONCE in a mode
        hierarchy.

        RETURNS:      map:    incidence_id --> [ CodeFragment ]
        """
        assert BaseModeSequence

        def find_in_mode_hierarchy(BaseModeSequence, incidence_name):
            """Find incidence handler in the mode hierarchy. An incidence handler
            can only be defined once. If none is found 'None' is returned.
            """
            found      = None # Note on style: 'for-else' does not make sense,
            #                 # because multi-definitions need to be detected.
            found_mode = None
            for mode_descr in BaseModeSequence:
                code_fragment = mode_descr.incidence_db.get(incidence_name)
                if code_fragment is None:         
                    continue
                elif found is not None:
                    error.warning("Handler '%s' in mode '%s' overwrites previous in mode '%s'." \
                                  % (incidence_name, mode_descr.name, found_mode), code_fragment.sr,
                                  SuppressCode=NotificationDB.warning_incidence_handler_overwrite)
                found      = code_fragment
                found_mode = mode_descr.name
            return found

        def ensure_mandatory_handlers(code, IncidenceId, mode_name):
            if   code is not None:                                   
                return code
            elif IncidenceId == E_IncidenceIDs.INDENTATION_HANDLER:  
                return code
            else:
                return CodeFragment(Lng.default_event_db[IncidenceId](Lng), 
                                    SourceRef_DEFAULT)

        def insert_prechecks(IncidenceId, code_fragment, mode_name):
            """Modifies 'code_fragment' so that the error flag is always raised, even
               if the user might have missed to set it.
            """
            txt = code_fragment.get_pure_code()
            if   IncidenceId == E_IncidenceIDs.END_OF_STREAM: 
                pass
            elif IncidenceId == E_IncidenceIDs.MODE_ENTRY:
                txt.insert(0,
                    Lng.CALL_MODE_HAS_ENTRY_FROM(mode_name)
                )
            elif IncidenceId == E_IncidenceIDs.MODE_EXIT:
                txt.insert(0,
                    Lng.CALL_MODE_HAS_EXIT_TO(mode_name)
                )
            elif IncidenceId in Lng.error_code_db:        
                txt.insert(0,
                    Lng.RAISE_ERROR_FLAG(Lng.error_code_db[IncidenceId])
                )
            return code_fragment

        mode_name = BaseModeSequence[-1].name
        
        # Collect event handlers from base modes
        #
        user_defined_code_list = [
            # info[0]: incidence id related to 'incidence_name'
            (incidence_name, info[0], find_in_mode_hierarchy(BaseModeSequence, incidence_name))
            for incidence_name, info in standard_incidence_db.items()
        ]

        # Implement default event handlers for missing handlers
        #
        code_db = dict(
            (incidence_id, ensure_mandatory_handlers(code, incidence_id, mode_name))
            for incidence_name, incidence_id, code in user_defined_code_list
        )

        # Provide an entry for each existing handler
        #
        return IncidenceDB.from_iterable(
            (incidence_id, insert_prechecks(incidence_id, code, mode_name))
            for incidence_id, code in code_db.items()
            if code is not None
        )

    def __setitem__(self, Key, Value):
        dict.__setitem__(self, Key, Value)

    @typed(factory=TerminalFactory)
    def extract_terminal_db(self, factory, ReloadRequiredF):
        """SpecialTerminals: END_OF_STREAM
                             FAILURE
                             BAD_LEXATOM
                             ...
        """
        result = {}
        for incidence_id, code_fragment in self.items():
            terminal_type = standard_incidence_db_get_terminal_type(incidence_id)
            if terminal_type is None:
                continue
            elif     incidence_id == E_IncidenceIDs.END_OF_STREAM \
                 and not ReloadRequiredF:
                continue
            code_terminal = CodeTerminal.from_CodeFragment(code_fragment)
            assert terminal_type not in result
            terminal = factory.do(terminal_type, code_terminal)
            terminal.set_incidence_id(incidence_id)
            result[incidence_id] = terminal

        return result

    def get_CodeTerminal(self, IncidenceId):
        """TODO: RETURN [0] code
                        [1] LexemeBeginF required
                        [2] LexemeTerminatingZeroF required
        """

        if IncidenceId not in self: return CodeTerminal([""])

        return CodeTerminal.from_CodeFragment(self[IncidenceId]) 

    def get_text(self, IncidenceId):
        code_fragment = self.get(IncidenceId)
        if code_fragment is None: return ""
        else:                     return "".join(code_fragment.get_code())


