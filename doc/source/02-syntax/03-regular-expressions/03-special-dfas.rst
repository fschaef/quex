*Special DFAs*

There are four DFAs which exist primarily as arithmetic or algebraic
constructs. They are not necessarily considered to be useful for direct
application.  They are the following:

.. describe:: \\Nothing

   matches solely the lexeme of zero-length. A lexer containing this pattern
   will inavitably *stall* as it accepts without proceeding in the input stream.

.. describe:: \\Empty

   matches no lexeme at all. It does not accept any lexatom. A lexer containing
   only this pattern will inavitably trigger a *match failure*.

.. describe:: \\Universal

   matches all possible lexemes, even the lexeme of zero length. A lexer with
   this pattern will *consume the complete input stream* at once and ignore any
   other pattern.

.. describe:: \\Any

   matches any possible lexatoms.

Figure :ref:`fig-special-dfas` displays the state machines according to the 
four DFAs.


*Sanity*

The previous paragraphs elaborated on the basic construction of DFAs. The
result may be *admissible* and *inadmissible* for lexical analysis.  An
*inadmissible* pattern has one ore more of the following properties.

    * It matches the zero-length lexeme. This would make the lexer accept
      without consuming any further lexatom from  the input stream, if no
      other pattern matches. The lexer would *stall in the loop of 
      accepting nothing*.

    * There exists a state from where it matches on arbitrary repetitions of 
      any lexatom. If this state is reached the complete input stream would
      be consumed. Since the matching pattern is longer than any other,
      *all other patterns were outrun and dominated*.

Both issues would result in a unacceptable misbehavior. The former issue stops
the consummation of the input stream and the program hangs. The latter results
in the consummation of the complete input stream without producing anything
meaningful.

Any pattern which is not *inadmissible* in the above sense is *admissible* and
vice versa.  Whenever an inadmissible pattern is detected, an error is
reported.  To transform a pattern into a *sane* pattern the following command
may be used.

.. describe:: \\Sanitize{P}

   Sanitizes a pattern with regards to two issues. First, it removes
   acceptance of the zero-length lexeme. Second, it removes acceptance of
   tails of infinite length and arbirtrary lexatoms. 
     
The command line option ``--language dot`` allows to print state machine
graphs. It is advisable to print graphs for the sanitized state machine in
order to see whether it conforms the expectations.

Notably, the ``\Sanitize`` command cannot sanitize the two extremes of
``\Nothing`` and ``\Universal``.  The former remains ``\Nothing`` and
the later becomes ``\Nothing`` when the described removal of acceptances is
performed. ``\Nothing`` is by definition inadmissible.

