\in = is subset
\dj = is disjoint
\lin = all lexemes start with
\djl = have no common starting lexemes

     \Begin{P Q}  \NotBegin{P Q}  Set Relation  \CutBegin{P Q}   \LeaveBegin{P Q}  LexemeRel
       \Empty          P            P \dj Q           P               \Nothing      P \djl Q 
          P         \Empty          P  =  Q        \Nothing                P        P  = Q
          Q         \Empty          Q \in P        \Nothing              P = Q      P \lin Q
