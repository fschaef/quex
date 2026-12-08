..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2023 Frank-Rene Schaefer; 
..

Skipping
========

An input stream contains sequences of *relevance* and those of *irrelevance*
with respect to meaning.  Comments in program code, for example,  may carry
crucial information  for the human reader, but are irrelevant for the execution
of programs. They are therefore, skipped by lexical analysis. It is also
assumed that large amounts of DNA are actually dysfunctional :cite:`Rands2014`.
The special mode tags, ``skip``, ``skip_range``, and ``skip_nested_range`` are
designed to specify the skipping of content which is irrelevant for lexical
analysis. 


.. data:: <skip: character-set>

    Skips any character mentioned in the regular expression ``character-set``.

``<skip: ...>`` skips over sequences that act as elastic *glue* between
lexemes. The 'glue' can be any non-zero number of repetions of a specified
character set. In the following, the mode ``EXAMPLE`` skips over spaces `` ``,
tabulators ``\t``, carriage return ``\r``, and newline ``\n``.

.. code-block:: cpp

   mode EXAMPLE : <skip: [ \t\r\n]> { ...  }

The regular expressions defining the character set to be skipped can be defined
freely, but must result in a DFA with a single transition.  As can be seen
below, macro expansion is also allowed. 

.. code-block:: cpp

   define       { WHITESPACE " "|"\t"|"\r"|"\n" }
   mode EXAMPLE : <skip: {WHITESPACE}> { ...  }

Pattern matching and skipping interact.  If during pattern matching a pattern
'eats' into a region that is to be skipped, then it may happen that the
skipping is missed out. For example, the following mode matches on letters
followed by an arbitrary number of colons.

.. code-block:: cpp

   mode EXAMPLE : <skip ":"> {
       [a-z]+"::"?  => QUEX_TKN_LETTERS_AND_COLONS(Lexeme);
   }

That, if the input stream starts with ``foo::bar``, then no skipping is
involved, because ``[a-z]+"::"?`` eats ``foo::`` at the first step and ``bar``
at the second step. The second type of skipping is based on markers around
the irrelevant range in the input stream.

.. data:: <skip_range: opener closer [suppressor]>

   Skips lexatoms in between lexemes matching ``opener`` and ``closer``.
   The ``closer``, though only closes the range if it is not preceeded by
   ``supressor``.

.. data:: <skip_nested_range: opener closer [closer-suppressor [opener-suppressor]]>

   Skips lexatoms in between lexemes matching ``opener`` and ``closer`` at
   the moment when the number of closers equals the number of preceeding
   openers.  Technically, the ``opener`` icrements the nested-range-count and
   the ``closer`` decrements it. When the count becomes zero, the range closes
   and skipping terminates. The ``opener`` inside the range only increments the
   count, if it is not preceeded by a ``opener-suppressor``. The ``closer``,
   only decrements the count if it is not preceeded by ``closer-supressor``.

   The ``closer-suppressor`` and the ``opener-suppressor`` are optional.
   If only the ``opener-suppressor`` needs to be specified, then the closer
   must be ``\Empty``.

By means of skip-range expressions, comments may be skipped, as they have been
popularized by C, C++, Java, etc. Examples are *block-comments* ``/*`` ...  ``*/`` 
in the C-language, or *until-newline comments* ``//`` ... ``\n`` in C++.
Using skippers, these types of regions are ignored as follows.

.. code-block:: cpp

      mode EXAMPLE : 
      <skip_range:  "/*" "*/"> 
      <skip_range:  "//" "\n" "\\"[ \t]*> {
          ...
      }

The suppressor used in the second skip range, namely ``"\\"[ \t]*`` means that a
comment does not end with a newline if it is preceded by a backslash with
arbitrary space between the backslash and the newline.  Below is an example
region skipped by the C++ comment. Let ``<nl>`` denote the position of the
newline character.::

  .. code-block:: cpp

       // Here \ is a \    <newline>
          multi-line \<newline>
          comment

The ``\`` after ``Here`` has no effect at all, since it does not appear in
front of newline.  The suppressor definition has a certain elegance with
respect to the equivalent regular-expression for skipping the C++
until-newline comment, as shown below::

             "//"([^\n]|(\\[ \t]*\n))*\n  
   
A ``<skip_nested_range: ...>`` facilitates to comment out regions that already
contain a comment. Consider, for example the following code in C.

.. code-block:: cpp

     while( true ) {
         foo(); /* bar */ 
     }

To comment out these line is not easily possible by putting a ``/*`` and ``*/``
around it as shown below.

.. code-block:: cpp

     /*
     while( true ) {
         foo(); /* bar */ 
     }
     */
   
In that case the comment region starts with the first ``/*`` steps over ``*/``
and stops at ``*/`` after ``bar``. The ``*/`` is detected as a syntax error.
A language, that is trying to fix this might use the ``<skip_nested_range: ...>``
expression.

.. code-block:: cpp

      mode EXAMPLE : <skip_nested_range:  "/*" "*/"> { ... }

With this definition, the aforementioned nested comment can be skipped. Now, 
the opener ``/*`` opens a nested range, which closes with ``*/`` after ``bar``.
The utmost range only closes with the second occurence of ``*/``. 

.. warning:: 

  Nested range skipping may be tempting. When developing a lexer for an already
  existing language, however, it must be ensured, that such a behavior is
  compliant to the language's standard.  Suppressed newline is a
  speciality of C++ comments. Many, if not most, other languages with a until-newline
  comments do not have such a feature (e.g.  *Python*, *bash*, *Tex*, etc.).  

When an opening delimiter occurs, a skipper remains skipping until it hits the
according closing delimiter. If the end-of-stream, though, occurs before the
closing delimiter, an error event handler is executed, namely:
``on_skip_range_open`` (as explained in :ref:`sec:event-handlers-skippers`).

Skippers have the potential to run faster than equivalent implementations with
patterns. They reduce the requirements on buffer size, because they do not need
to maintain the lexeme's start inside the buffer. From a logical viewpoint,
skippers support the separation of relevant and irrelevant input stream
regions.  Relevant regions are treated by pattern action pairs and irrelevant
regions are skipped by skippers which are defined outside a mode's curly
brackets.


