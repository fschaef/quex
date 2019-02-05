..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

Subsets Pruning
################

Operations introduced in this section prune the *set of lexeme* matched by a
given DFA.  Only those lexemes of the given DFA remain which match or mismatch
a second DFA at the *beginning*, at the *end*, or *inside*.  Let ``P`` be the
DFA of which a subset is to be constructed. Let ``Q`` be the DFA used to define
the restriction. The following commands, show the commands to construct a DFA
that matches a pruned subset of the lexemes matched by ``P``.  Possitive
constraints are 

.. describe:: ``\Begin{P Q}``: 

      Only those lexemes that match ``P`` which *begin* with something
      that matches ``Q``.  The corresponding regular expression is::

          \Intersection{P Q(\Universal)}  

.. describe:: ``\End{P Q}`` 

      Only those lexemes that match ``P`` which *end* with something
      that matches ``Q``.  The corresponding regular expression is::

          \Intersection{P (\Universal)Q}  

.. describe:: ``\In{P Q}`` 

      Only lexemes that match ``P`` which *contain* a subsequence 
      that matches ``Q``.  The corresponding regular expression is::

          \Intersection{P (\Universal)Q(\Universal)}  

Negative constraints are 

.. describe:: ``\NotBegin{P Q}``: 

      All lexemes that match ``P``, except for those that *begin* with something
      that matches ``Q``.  The corresponding regular expression is::

          \Diff{P Q(\Universal)}  

      TODO: Explore: \NotBegin{\Universal X} = \Diff{\Universal X(\Universal)} = \Not{X}

          

.. describe:: ``\NotEnd{P Q}`` 

      All lexemes that match ``P``, except for those that *end* with something
      that matches ``Q``.  The corresponding regular expression is::

          \Diff{P (\Universal)Q}  

.. describe:: ``\NotIn{P Q}`` 

      All lexemes that match ``P``, except for those that *contain* a subsequence 
      that matches ``Q``.  The corresponding regular expression is::

          \Diff{P (\Universal)Q(\Universal)}  

In the last section the derived operations ``\Begin``, ``\In``, ``\End``, 
``\NotBegin``, ``\NotIn``, and ``\NotEnd`` were introduced that prune the
set of matching lexemes based another 'pruning pattern'. The next section
introduces operations that cut the lexemes of the set of matching lexemes
itself.

Rules
=====

With respect to possitive conditions, ``\Universal`` is the neutral element 
and ``\Empty`` has the zero property, i.e.::

    \Begin{P \Universal} = P
    \End{P   \Universal} = P
    \In{P    \Universal} = P
    \Begin{P \Empty}     = \Empty
    \End{P   \Empty}     = \Empty
    \In{P    \Empty}     = \Empty

With respect to negative conditions, ``\Universal`` has the zero property
and ``\Empty`` is the neutral element.::

    \NotBegin{P \Empty}     = P
    \NotEnd{P   \Empty}     = P
    \NotIn{P    \Empty}     = P
    \NotBegin{P \Universal} = \Empty
    \NotEnd{P   \Universal} = \Empty
    \NotIn{P    \Universal} = \Empty

Possitive and negative conditions are complementary, i.e.::

    \Intersection{\Begin{P Q} \NotBegin{P Q}} = \Empty
    \Intersection{\End{P Q}   \NotEnd{P Q}}   = \Empty
    \Intersection{\In{P Q}    \NotIn{P Q}}    = \Empty

and::

    \Union{\Begin{P Q} \NotBegin{P Q}} = P
    \Union{\End{P Q}   \NotEnd{P Q}}   = P
    \Union{\In{P Q}    \NotIn{P Q}}    = P

The reversion operator allows to transform Begin into End conditions::

    \R{\End{\R{P} \R{Q}}}      = \Begin{P Q}
    \R{\NotEnd{\R{P} \R{Q}}}   = \NotBegin{P Q}
    \R{\Begin{\R{P} \R{Q}}}    = \End{P Q}
    \R{\NotBegin{\R{P} \R{Q}}} = \NotEnd{P Q}

It transforms the *inside* condition on itself::

    \R{\In{\R{P} \R{Q}}}    = \In{P Q}
    \R{\NotIn{\R{P} \R{Q}}} = \NotIn{P Q}

Operations applied on ``\Universal`` result in concatenations of
``\Universal`` to the original or complementory DFA.::
    
    \Begin{\Universal Q}    = Q(\Universal)
    \End{\Universal Q}      = (\Universal)Q
    \In{\Universal Q}       = (\Universal)Q(\Universal)
    \NotBegin{\Universal Q} = \Not{Q}(\Universal)
    \NotEnd{\Universal Q}   = (\Universal)\Not{Q}
    \NotIn{\Universal Q}    = (\Universal)\Not{Q}(\Universal)

Any operation applied on ``\Empty`` results in ``\Empty``.::

    \Begin{\Empty Q}    = \Empty
    \End{\Empty Q}      = \Empty
    \In{\Empty Q}       = \Empty
    \NotBegin{\Empty Q} = \Empty
    \NotEnd{\Empty Q}   = \Empty
    \NotIn{\Empty Q}    = \Empty

The same holds for ``\Nothing``::

    \Begin{\Nothing Q}    = \Empty
    \End{\Nothing Q}      = \Empty
    \In{\Nothing Q}       = \Empty
    \NotBegin{\Nothing Q} = \Empty
    \NotEnd{\Nothing Q}   = \Empty
    \NotIn{\Nothing Q}    = \Empty

