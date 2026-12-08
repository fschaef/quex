..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2023 Frank-Rene Schaefer; 
..

Stem and Crown
==============

This section defines two operations which are particularly useful in later
sections of arithmetic and post context specifications. The two operations cut
DFAs into pieces according at the first acceptance state which is reached.
The two operations are

.. describe:: \\Stem{R}

   The result of this operations is a DFA that matches only those lexemes which
   are matched by the graph from the initial state to the first acceptance
   state. For example, ``\Stem{x+}`` matches only "x", because with "x" the
   first acceptance state is reached.  In other words, the result matches the
   smallest subset of ``R``'s matching lexemes so that all other lexemes of ``R``
   start with one of them.  Figure :ref:`fig-heads-and-tails` graphically
   displays the ``\Stem`` operation for ``x+``.

.. describe:: \\Crown{R}

   The result of this operation is a list of DFAs. Each DFA contains the graph
   starting from an acceptance state in ``R`` to the next reachable acceptance
   state in ``R``.  For example, ``\Crown{x+}`` contains only ``x*``. 

   The result can be considered as the DFA that matches those lexeme parts
   which come after the 'mandatory' first part. Figure
   :ref:`fig-heads-and-tails`b graphically displays the ``\Crown`` operation
   for ``x+``. Note, that the ``\Crown`` operation provides a list of DFAs.

   A tail always accepts the zero-length lexeme and is therefore always
   inadmissible on its own.

          for any T in \Crown{R}: T is inadmissible

Using ``\Stem`` the sanity condition on *matching the zero-lexeme* can be
formalized.

      \Stem{R} = \Nothing   --> insane

      \CutBegin{P \Stem{P}}
      \End{P \Any+} != \Empty

For any DFA unequal to ``\Empty``, there exists a head, even if it is
equivalent to ``\Nothing``.  This is so, since it must contain at least one
acceptance state which becomes the front acceptance state. Also, every DFA
unequal to ``\Empty`` must have at least one tail, even if it is equivalent to
``\Nothing``. This is so, because the front acceptance state is overtaken into
the tail, even if there are no further transitions.

.. note:: 

   The ``\Stem`` and ``\Crown`` operations for ``\Empty`` are undefined.

The head's and tail's pruning operations are not reversible in general.
Consider, for example the expression ``ab*|cd*``. The head of the expression is
``a|b`` and the tails are ``b*`` and ``d*``. Plain concatenation cannot produce
the original pattern again.

The concept of stems and branches is applied, for example, for context based
analysis. A post-context is fullfilled as soon as a the first acceptance state
is reached. It cannot be falsified by later states. Thus, without any loss of
generality, it can be stated that::

                  P/Q  == P/\Stem{Q}

Similarly, when matching backwards to verify a pre-context, it is enough to
stop when the first acceptance state is reached. Instead of moving backwards
along a whole pre-context ``P``, it is enough to consider the ``\Stem{\R{P}}``,
i.e.::

                  Q/P/  == \R{\Stem{\R{Q}}}/P/
