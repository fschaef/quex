..
Documentation for Quex; http://quex.sourceforge.net
Documentation License: Creative Commons BY-NC-ND
(C) 2005-2019 Frank-Rene Schaefer; 
..

Modes
*****

A lexer does everything it does in a mode. A mode distinctly determines its
behavior for a given point in time. A mode's behavior is specified in terms of
*cause and effect* relationships. Causes, or *events*, are matching patterns in
the input stream and events that occur in the lexer itself. The main section of
a mode is given in curly brackets. It contains pattern-action pairs to describe
matching behavior and event handler code. The following is a trivial example of
a mode matching on lowercase words of less than 65 letters, skipping
whitespace, and reacting on the end-of-stream event.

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
may be customized. In this section, also the concept of the *error code* is
introduced which allows for an immediate safe abortion of the lexing process.


explaining the skipping of irrelevant content, the
topic of indentation-based parsing, the so called off-set rule, is handled.
Line and column number counter

The details of action definitions are shown immediately in the first section of
this chapter. The list of event handlers to-be-defined in introduced in the
second section.

A third section deals with the derivation of complex modes from common base
modes [#f1]_.  Another section deals with skipping of text and how such
skipping is specified. Then, a section handles line and column counting. A
larger subsection of mode tags deals with the *off-side rule*, i.e. indentation
based scope lexical analysis.  Eventually, some light is shone on areas where
vigilance is appropriate in order to avoid unexpected behavior.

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

   actions/00-main.rst 
   event-handlers.rst
   tags.rst
   inheritance.rst
   pitfalls/main.rst


.. rubric:: Footnotes

.. [#f1] *Start conditions* in lex/flex :cite:`Paxson1995flex` are similar 
         to modes in a sense that they conditionally activate pattern matching 
         rules. However, lex does not provide a means to model inheritance 
         relationships between modes. The 'inclusiveness' of a mode in lex is 
         only related to rules without any start condition. 


