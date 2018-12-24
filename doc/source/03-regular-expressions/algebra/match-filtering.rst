Matching Subsets
################

This section elaborates on the construction of DFAs that match only a subset
the matched lexemes of a first DFA. The subset is determined by a second DFA
and the specific relation that its lexemes take with respect to the first DFA's
lexemes. Let ``P`` be the first DFA of which a subset is to be constructed. Let
``Q`` be the second DFA that defines the restriction. With the following
commands, DFAs can be constructed, that match anything that matches ``P`` under
the with conditions on the *beginning*, the *content*, or the *end* of the
lexemes expressed by ``Q``. Namely, those lexemes are

.. describe:: ``\NotBegin{P Q}``: 

      All lexemes that match `P`, except for those that *begin* with something
      that matches `Q`.  The corresponding regular expression is::

          \Diff{P (\Universal)Q}  

.. describe:: ``\NotEnd{P Q}`` 

      All lexemes that match `P`, except for those that *end* with something
      that matches `Q`.  The corresponding regular expression is::

          \Diff{P (\Universal)Q}  

.. describe:: ``\NotIn{P Q}`` 

      All lexemes that match `P`, except for those that *contain* a subsequence 
      that matches `Q`.  The corresponding regular expression is::

          \Diff{P (\Universal)Q(\Universal)}  


The positive cases are:

.. describe:: ``\Begin{P Q}``: 

      Only those lexemes that match `P` which *begin* with something
      that matches `Q`.  The corresponding regular expression is::

          \Intersection{P (\Universal)Q}  

.. describe:: ``\End{P Q}`` 

      Only those lexemes that match `P` which *end* with something
      that matches `Q`.  The corresponding regular expression is::

          \Intersection{P (\Universal)Q}  

.. describe:: ``\In{P Q}`` 

      Only lexemes that match `P` which *contain* a subsequence 
      that matches `Q`.  The corresponding regular expression is::

          \Intersection{P (\Universal)Q(\Universal)}  

In the last section the derived operations ``\Begin``, ``\In``, ``\End``, 
``\NotBegin``, ``\NotIn``, and ``\NotEnd`` were introduced that prune the
set of matching lexemes based another 'pruning pattern'. The next section
introduces operations that cut the lexemes of the set of matching lexemes
itself.
