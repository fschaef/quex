import quex.engine.state_machine.algebra.complement        as     complement
import quex.engine.state_machine.construction.repeat       as     repeat
import quex.engine.state_machine.algorithm.beautifier      as     beautifier


def do(dfa):
    """RETURN: Match/eat lexatoms until something is reached that matches 'dfa'.
    """
    return beautifier.do(
        repeat.do(complement.do_tersest_not(dfa))
    )

