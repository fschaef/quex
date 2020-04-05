# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
import sys
from random import random
import os
sys.path.insert(0, os.environ["QUEX_PATH"])


from quex.engine.state_machine.index import get_state_machine_by_id, \
                                            state_machine_ranking_db_register
from quex.engine.state_machine.core        import DFA
from quex.engine.state_machine.state.core  import DFA_State, \
                                                  StateOriginInfo

if "--hwut-info" in sys.argv:
    print("Ranking of DFAs: Filter Dominated Origins - Part 2")
    sys.exit(0)

def add_origin(StateMachineIdx, StoreInputPositionF,
               PostConditionedAcceptanceF=False, PreConditionedStateMachineID=-1):              

    sm = get_state_machine_by_id(StateMachineIdx)
     
    si.add_origin(StateOriginInfo(int(StateMachineIdx), int(sm.init_state_index), 
                                  StoreInputPositionF, 
                                  PostConditionedAcceptanceF, 
                                  PreConditionedStateMachineID))

def add_priority(A, B):
    print("priority: %s > %s" % (repr(A), repr(B)))    
    state_machine_ranking_db_register(A, B)

def print_this(Title):    
    print("---------------------------------------------------------------------")
    print("(*) " + Title)    
    print()

    for cmd in si.single_entry:
        acceptance_mark = " "
        if cmd.is_acceptance(): acceptance_mark = "*"
        print(acceptance_mark + repr(cmd))

    print("---------------------------------------------------------------------")

#----------------------------------------------------------------------------------------    
# (*) setup the state machine origins    
#
# -- the function 'filter dominated origins searches for the original acceptance
#    in the state machine => need to create to dummy state machines
DFA(InitStateIndex=0, AcceptanceF=True)
DFA(InitStateIndex=1, AcceptanceF=True)
DFA(InitStateIndex=2, AcceptanceF=True)
DFA(InitStateIndex=3, AcceptanceF=True)
DFA(InitStateIndex=4, AcceptanceF=True)
DFA(InitStateIndex=5, AcceptanceF=True)
DFA(InitStateIndex=6, AcceptanceF=True)
DFA(InitStateIndex=100, AcceptanceF=False)
DFA(InitStateIndex=101, AcceptanceF=False)
DFA(InitStateIndex=102, AcceptanceF=False)
DFA(InitStateIndex=103, AcceptanceF=False)
DFA(InitStateIndex=104, AcceptanceF=False)
DFA(InitStateIndex=105, AcceptanceF=False)
DFA(InitStateIndex=106, AcceptanceF=False)
    
# (*) add priviledges
# add_priority(4L, 0L)   
# add_priority(6L, 3L)   

# (1) only acceptance and non-acceptance states    
si = DFA_State()    
add_origin(1, True)    
add_origin(4, True)    
add_origin(0, True)    
add_origin(5, True)    
add_origin(6, True)    
add_origin(3, True)    
add_origin(2, True)    
add_origin(7, False)    
add_origin(8, False)    
add_origin(9, False)    
add_origin(10, False)    
add_origin(11, False)    
add_origin(12, False)    
add_origin(13, False)    

print_this("Only Acceptance/Non-Acceptance - Before")
si.single_entry.filter_dominated()
print_this("Only Acceptance/Non-Acceptance - After")

# (2) acceptance and pre-conditioned states
si = DFA_State()    
add_origin(1, True, PreConditionedStateMachineID=1)    
add_origin(4, True)    
add_origin(0, True, PreConditionedStateMachineID=1)    
add_origin(5, True)    
add_origin(6, True, PreConditionedStateMachineID=1)    
add_origin(3, True, PreConditionedStateMachineID=1)    
add_origin(2, True, PreConditionedStateMachineID=1)    
add_origin(7, False)    
add_origin(8, False)    
add_origin(9, False)    
add_origin(10, False)    
add_origin(11, False)    
add_origin(12, False)    
add_origin(13, False)    

    

print_this("Acceptance and Pre-Conditioned Acceptance - Before")
si.single_entry.filter_dominated()
print_this("Acceptance and Pre-Conditioned Acceptance - After")

# (3) acceptance and post-conditioned states
si = DFA_State()    
add_origin(1, True, PostConditionedAcceptanceF=1)    
add_origin(4, True)    
add_origin(0, True, PostConditionedAcceptanceF=1)    
add_origin(5, True)    
add_origin(6, True, PostConditionedAcceptanceF=1)    
add_origin(3, True, PostConditionedAcceptanceF=1)    
add_origin(2, True, PostConditionedAcceptanceF=1)    
add_origin(7, False)    
add_origin(8, StoreInputPositionF=True, PostConditionedAcceptanceF=1)    
add_origin(9, False)    
add_origin(10, False)    
add_origin(11, True, PostConditionedAcceptanceF=1)    
add_origin(12, True, PostConditionedAcceptanceF=1)    
add_origin(13, True, PostConditionedAcceptanceF=1)    

print_this("Acceptance and Post-Conditioned Acceptance - Before")
si.single_entry.filter_dominated()
print_this("Acceptance and Post-Conditioned Acceptance - After")

