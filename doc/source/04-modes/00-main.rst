..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

Modes
*****

Lexers does everything they do in a mode [#f1]_. A mode distinctly determines a
lexer's behavior for a given point in time. Behavior can be understood as a
specific relationship between *cause and effect*.  A *cause* consists of
matching patterns in the input stream and events that occur in the lexer
itself. An *effect* is defined by the customized reactions related to them.
Cause and effect are associated in terms of *pattern-action pairs* and *event
handlers*.  Both are specified in mode's main section surrounded by curly
brackets.  The following is a trivial example of a mode matching on lowercase
words of less than 65 letters, skipping whitespace, and reacting on the
end-of-stream event.

.. code-block:: cpp

    mode EXAMPLE : <skip: [ \t\n]> 
    {
       on_end_of_stream => QUEX_TKN_TERMINATION();
       [a-z]{,64}       => QUEX_TKN_IDENTIFIER(Lexeme);
    }

The particularities of this definition are explained in the following
subsections. Patter-action pairs are the first subject to be elaborated before
the skipping of irrelevant content is explained. Then an explanation of line
and column number counting lays down the groundwork for the discussion of
indentation based parsing, i.e. the so called *off-side rule*
:cite:`hutton1990parsing`. 

The second major category of cause and effect relationships are events and
their handlers. It is discussed what events may occur and how their handling
may be customized. In this section, also the concept of an *error code* is
introduced which allows for an immediate safe abortion of the lexing process.
After all characteristics of a mode have been described, it is depicted how
these characteristics may be inherited from one mode to another.  A section on
pattern priorization completes the main discussion on modes. A final section
pinpoints some pitfalls related to regular expression definitions and event
handlers.

.. toctree::

   actions/00-main.rst 
   event-handlers.rst
   event-handlers.rst
   indentation-counting.rst
   tags.rst
   inheritance.rst
   pitfalls/main.rst


.. rubric:: Footnotes

.. [#f1] *Start conditions* in lex/flex :cite:`Paxson1995flex` are similar 
         to modes in a sense that they conditionally activate pattern matching 
         rules. However, lex does not provide a means to model inheritance 
         relationships between modes. The 'inclusiveness' of a mode in lex is 
         only related to rules without any start condition. 


