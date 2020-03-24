# (C) Frank-Rene Schaefer
# License MIT
from enum import Enum
from copy import deepcopy

class QuexEnum(Enum):
    def _generate_next_value_(name, start, count, last_values):
        return count
        
    def __repr__(self):
        return self.name

    def __str__(self):
        return self.name

    def __lt__(self, Other):
        return cmpQuexEnumWithOther(self, Other) == -1

def cmpQuexEnumWithOther(X, Y):
    def cmp(A, B):  # Cannot use 'quex.engine.misc.tools.cmp' to avoid circular inclusion
        return (A>B)-(A<B)
    x_enum_f = isinstance(X, Enum)
    y_enum_f = isinstance(Y, Enum)
    if x_enum_f:
        if y_enum_f: return cmp(X.value, Y.value) # cmp(Enum, Enum) 
        else:        return 1                     # cmp(Enum, other)  -> Enum is bigger (other sorts first)
    else:
        if y_enum_f: return -1                    # cmp(other, Enum)  -> other is lesser (other sorts first)
        else:        return cmp(X, Y)             # cmp(other, other)

def keyQuexEnumWithPositiveInt(X):
    if isinstance(X, Enum): return - X.value
    else:                   return X

def keyQuexEnumWithString(X):
    if isinstance(X, Enum): return str(X.value)
    else:                   return X

def keyQuexEnumWithOther(X):
    if isinstance(X, Enum): return str(X.value)
    else:                   return str(X)

