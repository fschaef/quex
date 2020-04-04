..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

Leave-Cutting
-------------

.. describe:: \\LeaveBegin{P Q}

   For an lexeme of ``P`` only the sub-lexeme remain which match ``Q`` at the *beginning*. 
   
.. describe:: \\LeaveEnd{P Q}

   For an lexeme of ``P`` only the sub-lexeme remain which match ``Q`` at the *end*. 


Figure :ref:`fig:leave-in` displays the effect of the ``\LeaveIn`` operation
applied on the pattern ``"fun"|"for"|"sun"`` leave by ``"o"|"un"``. No path
matching containing an ``"o"`` or ``"un"`` is left in the result. The
operations seem to be trivial enough to perform manually. However, consider the
case where general DNA patterns given by ``[ATD]+`` are to be matched that do
not contain a certain sequence ``"ATAT"`` as shown in Figure
:ref:`fig-dna-cut-in`. The ``CutIn`` operation results in a massively 
modified state machine.




lexeme set modification vs. lexeme modification

    \Begin{friedhelm|otto fried}       -> "friedhelm"
    \LeaveBegin{friedhelm|otto fried}  -> "fried"


\Empty as cutter

       \LeaveBegin{P \Empty} --> inadmissible
       \LeaveEnd{P \Empty}   --> inadmissible

\Empty as chunk

       \LeaveBegin{\Empty Q} --> inadmissible
       \LeaveEnd{\Empty Q}   --> inadmissible

``\Universal`` as a chunk or a cutter in leave-cutting results in an identity
for its counterpart.

   \LeaveBegin{P \Universal} = P
   \LeaveEnd{P \Universal}   = P
   \LeaveBegin{\Universal Q} = Q
   \LeaveEnd{\Universal Q}   = Q

Neutral Element

The neutral element of leave-cutting is ``\Universal``

         \LeaveBegin{P \Universal} = P
         \LeaveEnd{P \Universal} = P
         \LeaveBegin{\Universal P} = P
         \LeaveEnd{\Universal P} = P
         \Leavebegin{P P} = P
         \LeaveEnd{P P}   = P

