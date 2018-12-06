
# special states:
def clear():
    global __internal_state_index_counter
    global __map_state_machine_id_to_state_machine
    global __internal_state_machine_id_counter
    __internal_state_index_counter = long(-1)
    __map_state_machine_id_to_state_machine = {}    
    __internal_state_machine_id_counter = long(-1)

#     The index is chosen to be globally unique, even though, there is a constraint
#     that all target indices of a state machine must be also start indices. For connecting
#     state machines though, it is much easier to rely on a globaly unique state index.
#
#     NOTE: The index is stored in a 'long' variable. If this variable flows over, then
#           we are likely not be able to implement our state machine due to memory shortage
#           anyway.
__internal_state_index_counter = long(-1)
def get():
    """Returns a unique state index."""
    global __internal_state_index_counter
    __internal_state_index_counter += long(1)
    return __internal_state_index_counter

__internal_state_machine_id_counter = long(-1)
def get_state_machine_id():
    """Produces a unique id for the state machine. This function is only to be called
       from inside the constructor of class DFA."""
    global __internal_state_machine_id_counter
    # import sys
    # try:    
    #    for i in xrange(10000):
    #        frame = sys._getframe(i).f_code
    #        print "## called by: %s: %s" % (frame.co_name, frame.co_filename)
    # except: 
    #    print "## => ", __internal_state_machine_id_counter + 1
    #    print "##----------------------------------"
    __internal_state_machine_id_counter += long(1)
    return __internal_state_machine_id_counter 

