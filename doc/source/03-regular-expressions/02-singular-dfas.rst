
.. _sec:re-singular:

Singular DFAs
=============

There are three DFAs which exist primarily as arithmetic or algebraic
constructs without any primary practical application.  They are the following:

.. describe:: \\Nothing

   matches solely the lexeme of zero-length. If one of a lexer's patterns 
   is ``\Nothing``, then it will inavitably *stall* as soon as no other
   pattern matches: it accepts nothing without proceeding in the input stream.

.. describe:: \\Empty

   matches never at all. A lexer containing nothing but this pattern will 
   inavitably trigger a *match failure*.

.. describe:: \\Universal

   matches all possible lexemes, even the lexeme of zero length. A lexer with
   this pattern will *consume the complete input stream* at once and ignore any
   other pattern.

Figure :ref:`fig:syntax-singular-dfas` displays the three singular DFAs.

.. _fig:syntax-singular-dfas:

.. figure:: ../figures/state-machine-singular-dfas.svg
   :scale: 60%
   :align: center
   
   Elementary DFAs consisting of an initial state and an acceptance states. 

Singular DFAs have special properties with respect to elementary compositions.

Concatenation
^^^^^^^^^^^^^

``\Nothing`` accept the zero-length lexeme. It is the neutral element with
respect to *concatenation* i.e.::

    (\Nothing)R == R
    R(\Nothing) == R

``\Empty`` cannot be applied to concatenation, since it has no acceptance
states and therefore, no place to dock a subsequent DFA. Concatenating
``\Universal`` with other DFA results in an expression that accepts 
anything starting or ending with the other DFA, i.e.::

    (\Universal)R = matches anything ending with 'R'
    R(\Universal) = matches anything beginning with 'R'

Concatenations of ``\Nothing`` and ``\Universal`` are subject to the 
following rules::

    \Nothing\Nothing     == \Nothing
    \Universal\Universal == \Universal

    \Nothing\Universal   == \Universal
    \Universal\Nothing   == \Universal

Union
^^^^^

The alternative/union of something with ``\Nothing`` and anything is equivalent
to an *option*, i.e.:: 

   \Nothing|R = matches if R is there, or if there is nothing.

``\Empty``, failing always to match, is the neutral element with respect to the
*union* operation, i.e.::

    \Emtpy|R == R

The union of ``\Universal`` with any other DFA is ``\Universal``, i.e.::

    \Universal|R == \Universal

Unions of ``\Nothing`` and ``\Universal`` are subject to the following rules::

       \Nothing|\Nothing       == \Nothing
       \Universal|\Universal   == \Universal

       \Nothing|\Universal     == \Universal
       \Universal|\Nothing     == \Universal


Arbitrary Repetition
^^^^^^^^^^^^^^^^^^^^

All singular DFAs are immune against arbitrary repetition, i.e.

   \Nothing*   ==  \Nothing
   \Empty*     ==  \Empty
   \Universal* ==  \Universal

``\Nothing*`` matches an arbitrary number of concatenations of the zero length
lexeme.  The length of the result is of length zero, i.e. ``\Nothing*`` is
equivalent to ``\Nothing``. ``\Empty`` always fails to match. Failing always
an arbitrary amount of times means not more than failing always and ``\Empty*`` is 
equivalent to ``\Empty``. Any repetition of a lexeme that matches ``\Universal``
is a lexeme and therefore element of ``\Universal``. Therefore ``\Universal*``
is equivalent to ``\Universal``.
