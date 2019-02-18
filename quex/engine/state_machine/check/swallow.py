from quex.engine.state_machine.state.target_map_ops import get_intersection_line_up

def do(A, B):
    """RETURNS: True, if 'A' swallows something that can be matched by 'B'.
                False, else.

    If there is a lexeme matched by 'B' which could be run-over by 'A' than 
    this function returns True. 

    EXAMPLE:

        A: "elfrieda" B: "frieda": The lexeme 'frieda' can walk in 'A'
        starting after 'el'. So, the function returns 'True'.

        A: "friedhelm", B: "frieda": The lexeme 'frieda' is not present
        in 'A'. So, the function returns 'False'.
    """
    return any(_walk_together(A, si, B) for si in A.states)

def _walk_together(A, A_StartIdx, B):
    """RETURNS: True, if starting from A and B can walk together along their
                      graphs on the same character sets until 'B' reaches an 
                      acceptance state.
                False, else.
    """
    work_list = [(A_StartIdx, B.init_state_index)]
    a_done_set = set()
    b_done_set = set()
    while work_list:
        A_si, B_si = work_list.pop()

        A_state = A.states[A_si]
        B_state = B.states[B_si]

        # If 'B' reaches any acceptance state, then at least one
        # lexeme completely walks inside of 'A'
        if B_state.is_acceptance(): return True

        # Follow the path of common trigger sets
        line_up = get_intersection_line_up((A_state.target_map, B_state.target_map))
        for target_state_setup, trigger_set in line_up.iteritems():
            A_target_si, B_target_si = target_state_setup
            if A_target_si in a_done_set and B_target_si in b_done_set: continue

            work_list.append((A_target_si, B_target_si))

        a_done_set.add(A_si)
        b_done_set.add(B_si)

    return False
