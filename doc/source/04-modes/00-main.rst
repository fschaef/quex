Modes
*****

A lexer does everything it does in a mode which distinctly determines its
behavior for a given point in time. A mode's behavior determines its way of
interpreting the input stream and is described by *cause and effect*
relationships. Causes to which a lexer reacts are 

.. describe:: *pattern matches*, and
.. describe:: *events* that occur in the input stream or the lexer itself.

Patterns are specified by means of regular expressions and events by their
names prefixed by ``on_``.  Inside a the curly brackets of a mode definition,
*pattern-action pairs* and *event-action pairs* are simply listed one after
another separated by whitespace as shown below.

.. code-block:: cpp

    mode EXAMPLE {
       [a-z]{,64}       => QUEX_TKN_IDENTIFIER(Lexeme);
       on_end_of_stream => QUEX_TKN_TERMINATION();
        "<"             { self.count_opening_tag++; }
    }

The details of action definitions are shown immediately in the first section of
this chapter. The list of event handlers to-be-defined in introduced in the
second section.

The third section deals with the derivation of complex
modes from common base modes [#f1]_.  Then, a discussion on event handlers,
such as end-of-file, follows. Further, mode tags (``<skip ...>``, ...) ...>``,
...) are explained for skipping, line and column counting. A larger subsection
of mode tags deals with the *off-side rule*, i.e. indentation based lexical
analysis as specified with the ``indentation``.  Eventually, some light is
shone on areas where vigilance is appropriate in order to avoid unexpected
behavior.

A mode determines a lexer's behavior,
i.e. how it reacts on events in the input stream, mainly, in terms of *token
production* and *mode transitions*.  A mode specifies the *interpretation* of
an input stream but also influences the *efficiency of interpretation*. 
 #. pattern-matching

 #. transitions

 #. inheritance -> hierarchie
    <inheritable: ...>

 #. match precedence:
     #. length, pattern position, pattern position by base mode
     #. PRIORITY-MARK, DELETION-MARK
 
 #. incidence handlers

 #. tags
     #. <inheritable: >
     #. <exit >
     #. <entry >
     #. <skip, skip_range, skip_nested_range>
     #. <counter>
     #. <indentation>

 #. pitfalls
     #. regular expression pitfalls
     #. incidence handlers

.. toctree::

   matching/main.rst 
   transitions.rst
   inheritance.rst
   incidence-handlers.rst
   tags.rst
   pitfalls/main.rst


.. rubric:: Footnotes

.. [#f1] The *start conditions* in lex/flex :cite:`Paxson1995flex` are similar 
         to modes in a sense that they conditionally activate pattern matching 
         rules. However, lex does not provide a means to model inheritance 
         relationships between modes. The 'inclusiveness' of a mode in lex is 
         only related to rules without any start condition. 


