import quex.engine.misc.error                  as     error
from   quex.engine.misc.file_in                import skip_whitespace, \
                                                      check, \
                                                      snap_until, \
                                                      read_identifier
import quex.input.regular_expression.core      as     regular_expression
from   quex.engine.state_machine.core          import DFA
from   quex.input.code.base                    import SourceRef
from   quex.input.regular_expression.exception import RegularExpressionException

from copy import deepcopy

class PatternShorthand:
    def __init__(self, Name="", DFA="", SourceReference=None, RE=""):
        assert DFA.__class__.__name__ == "DFA"

        self.name               = Name
        self.__state_machine    = DFA
        if SourceReference is None: SourceReference = SourceRef()
        self.sr                 = SourceReference
        self.regular_expression = RE

    def get_state_machine(self):
        return self.__state_machine.clone()

    def get_character_set(self):
        result = self.__state_machine.get_number_set()
        if result is None: return None
        else:              result.clone()
