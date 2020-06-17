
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

Singular DFAs have special properties with respect to elementary compositions as
they are explained in the next section. Not a DFA, but an important concept
is the ε-transition. 

ε-Transition
    A transition triggering on no lexatom is called an ε-transition.
    As soon as a state machine activates a state with an ε-transition it
    it activates at the same time all target states of all its ε-transitions.

Clearly, adding a single ε-transition to a DFA renders it an NFA, because it
can be potentially in more than one state at a time. Any NFA, though, can be
transformed into equivalent DFA using the powerset construction
:cite:`Rabin:1959:FAD` (with the disadvantage of possibly :math:`2^n` states
in the DFA instead of :math:`n` states in the NFA). 


