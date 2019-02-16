..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

Modes
*****

Lexers do everything they do in a mode. A mode distinctly determines a
lexer's behavior for a given point in time. Behavior can be understood as a
specific relationship between *cause and effect*.  A *cause* consists of
matching patterns in the input stream and events that occur in the lexer
itself. An *effect* is defined by the customized reactions related to them.
Cause and effect are associated in terms of *pattern-action pairs* and *event
handlers*.  Both are specified in a mode's main section surrounded by curly
brackets.  The following is a trivial example of a mode matching on lowercase
words of less than 65 letters, skipping whitespace, and reacting on the
end-of-stream event.

.. code-block:: cpp

    mode EXAMPLE : <skip: [ \t\n]> 
    {
       on_end_of_stream => QUEX_TKN_TERMINATION();
       [a-z]{,64}       => QUEX_TKN_IDENTIFIER(Lexeme);
    }

The following subsections explain the particularities of this definition.
Preluding, the primary section is about 'patter-action pairs' to analyse
relevant content.  It follows the presentation of 'skippers' which are designed
to ignore irrelevant content. An explanation of line and column number counting
lays down the groundwork for the discussion of indentation based parsing, i.e.
the so called *off-side rule* :cite:`hutton1990parsing`. 

The second major category of cause and effect relationships are events and
their handlers. A dedicated section discusses what events may occur and how to
customize their handling. This section also introduces the concept of an
*error code* which enables an immediate abortion of the analysis process.
After the description of all mode characteristics, a subsection depicts how
modes may inherit these characteristics one mode from another.  With the
awareness of inheritance relationships, it makes sense to discuss pattern
re-prioritization.  A final section pinpoints some pitfalls related to regular
expression definitions and event handlers.

.. toctree::

    01-actions/00-main.rst 
    02-skipping-text.rst
    03-line-and-column-counting.rst
    04-indentation-counting.rst
    05-event-handlers.rst
    05-entry-exit.rst
    06-inheritance.rst
    07-match-precedence.rst
    08-pitfalls/00-main.rst
    99-summary.rst
