..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

Precedence Rules 
----------------

Precise interpretation requires a distinct relation between information and its
representation :cite:`Sproat2000computational`. Consequently, an input stream
must relate to a *distinct* stream of tokens. A pattern match generates
*tokens* and also determines the *progress of the read position* in the input
stream. By induction, it can be concluded, that if the pattern match is 
distinct for any input that may occur, then the stream of tokens is distinct.

When a mode is active, multiple patterns are lurking to match the given input
stream. Since the sets of lexemes matched by patterns may intersect, it is
conceivable, that two pattern match starting from the same input position.
Only through formal rules of prioritization of concurrent patterns a
determinism can be achieved.  In other words, there must be rules that
determine a *winner* when there is more than one pattern as match candidate.
The *match precedence rules* are based on two attributes: the *length of the
matched lexeme* and *the predence position of the pattern*. They translate
into the principles of *longest match* and *precedence position* as explained
here.

  1. *Longest Match*: The pattern that matches the longest lexeme wins. 

    Example: A mode with two patterns ``"for"`` and ``"forest"``.

    .. code-block:: cpp
     
       mode EXAMPLE {
           "for"     => QUEX_TKN_KEYWORD_FOR();
           "forest"  => QUEX_TKN_NOUN_FOREST();
       }

    If the lexer is exposed to the input stream ``forester``, then the pattern
    ``"forest"`` wins because it matches six letters and ``for`` only the first
    three. The next analysis step starts with ``er``.  The same is true for
    post-contexts.  If the patterns ``"for"`` and ``"for"/"est"`` were lurking,
    then ``"for"/"est"`` would win with the matching lexeme ``forester``. Since
    ``"est"`` is a post-context, the next analysis step starts after ``"for"``
    with ``ester``.

  2. *Precedence Position*: The pattern that was specified first wins.
                     
    Assume two patterns defined in a mode as below

    .. code-block:: cpp
     
       mode EXAMPLE {
           [a-z]+   => QUEX_TKN_IDENTIFIER(Lexeme);
           "print"  => QUEX_TKN_COMMAND_PRINT();
       }

    If a lexer is exposed to the input ``print``, then both pattern match the
    exact same lexeme. However, ``[a-z]+`` wins, because it is specified before 
    ``"print"``. 
    
For prioritization, first rule 1 is applied. If more than one pattern match the
same length, then rule 2 is applied. Since every pattern has a unique
precedence position, the result is a distinct winning pattern. Applying rule 1
before rule 2 supports the *greedy match* approach as ruling principle.
However, it implies that a derived mode's pattern may outrun a base mode's 
pattern with its higher precedence by the length of the match. This,
again, opposes the ideal of inheritance as *is-a* relationship.

Precedence Modifications
^^^^^^^^^^^^^^^^^^^^^^^^

The precedence criteria *length of the matching lexeme*  is determined at
run-time. It cannot be subject to precedence modifications. The *precedence
position*, however, can be modified at coding time. Inheritance implies that
pattern-action pairs of a base mode are pasted in front of the derived mode's
patterns.  In order to circumvent undesirable effects for the derived mode,
there are the commands ``DEMOTION`` and ``DELETION``

.. data:: <pattern> DEMOTION

    This construct *resets* the precedence of any higher ranked pattern action pair 
    with a pattern equal to ``<pattern>`` to the precedence of the position where
    it occurs.
    
The following example illustrates its usage with an identifier-keyword problem.
Mode ``BASE`` defines how to match an identifier without considering possible
interferences with keyword definitions, such as the keyword ``print`` in
``DERIVED``.

.. code-block:: cpp

    mode BASE           { [a-z]+  => QUEX_TKN_IDENTIFIER(Lexeme); }
    mode DERIVED : BASE { "print" => QUEX_TKN_KW_PRINT(); }

With this setup, the IDENTIFIER pattern always matches, even when ``print``
appears in the input stream. This is so, because ``[a-z]+`` and ``"print"`` both
match the same length (rule 1 is not decisive), but ``[a-z]+`` has a higher
precedence position than ``"print"`` (rule 2).

Using ``DEMOTION`` the priority of the identifier pattern may be
moved behind that of the keyword, so that ``"print"`` can match and the
identifier pattern's action is executed for all remaining identifiers. The
usage is shown below.

.. code-block:: cpp

    mode BASE {
      [a-z]+  => QUEX_TKN_IDENTIFIER(Lexeme); 
    }
    mode DERIVED : BASE {
      "print" => QUEX_TKN_KW_PRINT();
      [a-z]+  DEMOTION;
    }

.. data:: <pattern> DELETION

    This construct *deletes* any higher ranked pattern action pair with a
    pattern matches ``<pattern>``.
   
In the following code fragment it is demonstrated how ``DELETION`` may be
applied to solve the identifier-keyword problem.

.. code-block:: cpp

   mode BASE {
       [a-z]+  => TKN_IDENTIFIER(Lexeme);
   }
   mode B : A {
       [a-z]+  DELETION; 
       print   => TKN_KW_PRINT(); 
   }

``DEMOTION`` and ``DELETION`` re-prioritize or delete only those patterns that
have higher precedence and match exactly the *same set of lexemes* as the
pattern for which they are specified. The do not affect patterns that match a
subset or a superset.  Precedence modifications oppose the idea of inheritance
as an *is-a* relationship. When applied, a derived mode's matching behavior
differs from the matching behavior of its base mode on its very own patterns.
The application of ``DEMOTION`` and ``DELETION`` may constitute a practical
temporary solution. But, in particular ``DELETION`` always expresses the need
for redesign of a mode hierarchy.

