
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

.. describe:: \\Universe

   matches all possible lexemes, even the lexeme of zero length. A lexer with
   this pattern will *consume the complete input stream* at once and ignore any
   other pattern.

.. _fig:syntax-singular-dfas:

.. figure:: ../figures/state-machine-singular-dfas.svg
   :scale: 60%
   :align: center
   
   Elementary DFAs consisting of an initial state and an acceptance states. 

Figure :ref:`fig:syntax-singular-dfas` displays the three singular DFAs. 
``\Universe`` is implemented as an arbitrary repetition of ``\Any``. The range
of ``\Any`` is determined by the number of bytes associated with a lexatom.
``\Universe`` enables the following derived compositions for a given DFA ``R``.

.. describe:: R(\Universe)

    matches anything beginning with a lexeme matched by ``R``.

.. describe:: (\Universe)R

    matches anything ending with a lexeme matched by ``R``.

.. describe:: (\Universe)R(\Universe)

    matches anything containing a lexeme matched by ``R`` as a subsequence.

