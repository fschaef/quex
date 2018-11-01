from   quex.engine.misc.tools         import typed
from   quex.output.syntax_elements    import Argument
from   quex.input.code.base           import SourceRef
from   quex.engine.state_machine.core import DFA

from   copy import deepcopy

class MacroCall:
    @typed(ArgumentList=[Argument], SourceTxt=(unicode, str))
    def __init__(self, ArgumentList, SourceTxt, SourceReference=None):
        self.argument_list = ArgumentList
        self.source_txt    = SourceTxt

class PatternShorthand:
    def __init__(self, Name="", Value=None, SourceReference=None, RE=""):
        """A NumberSet is represented as 'DFA'. Only upon evaluation it can
        be seen whether the DFA can be represented as NumberSet.
        """
        self.name    = Name
        self.__value = Value
        if SourceReference is None: SourceReference = SourceRef()
        self.sr                 = SourceReference
        self.regular_expression = RE

    def get_DFA(self):
        if not isinstance(self.__value, DFA): return None
        return self.__value.clone()

    def get_NumberSet(self):
        if not isinstance(self.__value, DFA): return None
        result = self.__value.get_number_set()
        if result is None: return None
        else:              result.clone()

    def get_MacroCall(self):
        if not isinstance(self.__value, MacroCall): return None
        else:                                       return self.__value

    def get_integer(self):
        if isinstance(self.__value, ("int", "long")): return None
        else:                                         return self.__value

