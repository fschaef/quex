import quex.engine.analyzer.door_id_address_label  as     dial
from   quex.input.regular_expression.pattern       import Pattern_Prep
import quex.engine.loop.skip_nested_range          as     skip_nested_range
from   quex.engine.counter                         import CountActionMap
from   quex.engine.misc.tools                      import typed
import quex.engine.loop.core                       as     loop
from   quex.blackboard                             import Lng, E_IncidenceIDs


@typed(CaMap=CountActionMap)
def do(ModeName, CaMap, CloserPattern, CloserSuppressorPattern, DoorIdExit, ReloadState, dial_db):
    return skip_nested_range.do(ModeName, CaMap, 
                                OpenerPattern           = Pattern_Prep.Empty(),
                                CloserPattern           = CloserPattern, 
                                OpenerSuppressorPattern = Pattern_Prep.Empty(),
                                CloserSuppressorPattern = CloserSuppressorPattern,
                                DoorIdExit              = DoorIdExit, 
                                ReloadState             = ReloadState, 
                                dial_db                 = dial_db, 
                                NestedF                 = False)
