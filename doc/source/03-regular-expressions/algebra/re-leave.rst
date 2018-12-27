Leave-Cutting
-------------

.. describe:: \\LeaveBegin{P Q}

   For an lexeme of ``P`` only the sub-lexeme remain which match ``Q`` at the *beginning*. 
   
.. describe:: \\LeaveEnd{P Q}

   For an lexeme of ``P`` only the sub-lexeme remain which match ``Q`` at the *end*. 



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

