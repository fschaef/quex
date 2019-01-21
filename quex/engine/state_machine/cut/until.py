import quex.engine.state_machine.algebra.intersection as intersection
import quex.engine.state_machine.construction.repeat  as repeat
import quex.engine.state_machine.algorithm.beautifier as beautifier
from   quex.engine.state_machine.core                 import DFA
import quex.engine.state_machine.index                as     state_index
from   quex.engine.misc.interval_handling             import NumberSet_All


def do(dfa):
    """RETURNS:DFA that matches until something matches something
               which is matched by 'dfa'. It holds

                \End{\Until{dfa}} = \Empty

    That is, the result does not end with something that matches 'dfa'.

    The operation only works properly on non-recursive DFAs
    """
    dfa_list = [
        beautifier.do(
            repeat.do(
                DFA.from_path_list([
                    _deviate_at(path, i) for i in range(1, len(path))
                ])
            )
        )
        for path in dfa.iterable_paths(1)
    ]


    return beautifier.do(
        intersection.do(dfa_list)
    )

def _deviate_at(Path, I):
    """Generate a path that is the same as 'Path' until index 'I-1',
    but then matches the inverse of path[I].
    """
    return   Path[:I] \
           + [(state_index.get(), Path[I][1].get_complement(NumberSet_All()))]


    
