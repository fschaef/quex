..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

.. _sec:pattern-pitfalls:

Pattern Matching
-----------------

The following paragraphs explore phenomena with the potential of surprise. The
issue is subdivided into three possible origins of confusion.

.. describe:: Wrong assumptions matching lexemes.

.. describe:: Confusion of matching length and progress of input position.
   
.. describe:: Usage of buffer sentinels.

In the following discussion, matching runs are displayed in the same format as
produced by the ``\run`` command in the ``define``. That is, an ``A`` indicates
the position of acceptance, and therefore the position of the subsequent
analysis step.  ``^`` indicates the furthersest position of treated input.  The
symbol ``␣`` is occasionally used to indicate 'space' when it supports clarity.
Let the code below be an attempt to define a lexer, that produces a
``NEGATION`` token when ``Not`` occurs and an ``IDENTIFIER`` when other words
occur. 

.. code-block:: cpp

     mode EXAMPLE : <skip: [ ]> {
         "Not"     => QUEX_TKN_NEGATION();
         [A-Za-z]+ => QUEX_TKN_IDENTIFIER(Lexeme);
     }

A potential problem might be unawareness that the analysis step does not
necessarily stop after ``Not``. Given the input ``NotSomething␣`` the pattern
``[A-Za-z]+`` runs::

     |N|o|t|S|o|m|e|t|h|i|n|g|␣|
                             A ^

but ``"Not"`` runs only::

     |N|o|t|S|o|m|e|t|h|i|n|g|␣|
           A ^

Thus, the former wins. Instead of ``NEGATION`` + ``IDENTIFIER("Something")``,
the lexer produces the single token ``IDENTIFIER("NotSomething")``.  In an
inadvert design, a pattern may 'eat' into a lexeme which is the concern of
another pattern.  One way to deal with that is by incorporating
*delimiters* in a language design, such as space and punctuation in human
scriptures.  If this is not an option, ``\NotBegin{}`` and ``\NotEnd{}`` may be
applied. 

Below, the macro ``FILTER`` generates lexemes that match all lexemes which
are matched by ``X`` but do not start or end with ``OUT``. On that account,
``{IDENTIFIER}`` will never eat something at the beginning or the end
that is matched by one of the keywords in ``{KEYWORDS}``.

.. code-block:: cpp
   :emphasize: 2,3

   define {
       \macro FILTER(dfa X, dfa OUT):
              \NotBegin{\NotEnd{{X} {OUT}} {OUT}}

       KEYWORDS    "Not"|"Except"|"With"
       IDENTIFIER  {FILTER [A-Za-z0-9_]+ {KEYWORDS}
   }

   mode EXAMPLE {
       {KEYWORDS}   => QUEX_TKN_NEGATION();
       {IDENTIFIER} => QUEX_TKN_IDENTIFIER(Lexeme);
   }

It is particularly a bad idea to incorporate delimiters inside a pattern.
Below, the pattern for ``COMPOSITE`` matches any number of words separated
by whitespace. The keyword ``"fish"`` would be detected as ``FISH`` if only
single words were concerned. However, since the ``COMPOSITE`` can match
multiple words, a lexeme ``fish`` in a sequence ``fish stock`` might
actually slip through and end up inside a token ``COMPOSITE("fish stock")``.

.. code-block:: cpp

     mode EXAMPLE <skip: [ \t]+> {
         "fish"                => QUEX_TKN_FISH();
         [a-z]+([ \t]+[a-z]+)* => QUEX_TKN_COMPOSITE(Lexeme);
     }

Delimiters separate elementary chunks of meaning, i.e. tokens. A lexer produces
tokens without deriving meaning from the sequence of tokens.  This is
rather the task of syntactic analysis and grammar.  Delimiters inside
patterns indicate a lack of separation between lexical analysis and
parsing.

In some cases, the limits, however, might be fuzzy. A lexer that interpretes
trivialized XML code containing only plain tags without attributes, it may be
tempting to define a pattern for matching XML tags as shown below.

.. code-block:: cpp

   define { P_XML_TAG   <\/?[A-Za-z!][^>]*> }

That is, it matches anything that starts with ``<`` and ends with ``>`` and
contains some letters. This case, de facto, was reported to the author 
as an issue, when the generated lexer choked on a text that contained
``<`` as text content, namely

   ... interi non negativi e "p" una probabilità (0<p<1). La funzione  ...

The occurence of ``<`` in ``(0<p<1)`` was considered as opening of an XML tag
from where the lexer searched for the closing ``>``. Anything between the
lesser sign and the next following greater sign was erroneously interpreted as
XML tag.  To cope with this situations such plain text regions must be
protected from a lurking ``P_XML_TAG`` patterns by interpreting them in a
dedicated mode.  Alternatively, assuming that XML files are well-formed
documents :cite:`Bray1998extensible` and do not contain newline, the following
definition might already do better. 

.. code-block:: cpp

   define { P_XML_TAG   ^[ \t]*<\/?[A-Za-z!][^\n>]*> }

This, however, can only be considered a workaround or a solution for a very
restricted and observed application domain.

Patterns conditioned by *begin-of-line* or *end-of-line* have the appearance of
absoluteness.  A whenever a ``^`` or ``$`` appears in a pattern, it appeals to
match *always* when it occurs at the beginning or the end of a line.  The
appearance is deceiving, though, if surrounding matches eat over the line
borders.

.. code-block:: cpp

    mode EXAMPLE {
        ^[ ]*hello => QUEX_TKN_HELLO_AT_BEGIN();
        hello      => QUEX_TKN_HELLO();
        [ \n]+     {}
    }

Here, the pattern ``[ \n]+`` eats newline and all spaces at the beginning of
the subsequent line. Thus, it does not stop immediately after newline and
the next analysis step does not comply to 'begin-of-line'. Consequently, in a
line that starts with whitespace, the ``HELLO`` token is produced and not
``HELLO_AT_BEGIN``.  Even though, the ``HELLO_AT_BEGIN`` pattern starts with ``^[
]*`` which should consume whitespace at the beginning of a line, it is
never in a position to do so.

The second cause of confusion raises from the fact that *matching length* is
not the same as *input position progress*. It only occurs regarding
post-contexts, since the length of the post-context adds to matching length.
Let the pattern ``"sun"/[a-z]+`` match anytime where ``sun`` appears in
sun-related words such as ``sunset``, ``sunburn``, or ``sunray``. Words
unrelated to sun shall be exempted such as, for example, ``sunken``.

.. code-block:: cpp

   mode EXAMPLE {
       "sun"/[a-z]+ => QUEX_TKN_PREFIX_SUN;
       "sunken"     => QUEX_TKN_VERB(Lexeme);
       [a-z]+       => QUEX_TKN_WORD(Lexeme);
   }

When the post context matches, the input position returns to the position 
right after where the core context matched. Thus, the pattern ``"sun"/[a-z]+``
runs its match on ``sunken␣`` as follows [#f1]_::

     |s|u|n|k|e|n|␣|
           A       ^      

That is, it walks until it reaches whitespace, but returns to the position
right after the ``n`` of ``sun``. When pattern ``"sunken"`` matches, it
progresses the input pointer further, namely after the last ``n`` of
``sunken``, as can be seen here.::

     |s|u|n|k|e|n|␣|
                 A ^

The more advanced progress of the input position may raise the wrong
expectation that ``"sunken"`` wins over ``"sun"/[a-z]+``. Actually, since the
post-context is included into the matching length, the matching length is the
same in both cases. The pattern ``"sun"/[a-z]`` wins, because it has higher
precedence. Instead of the probably expected single token ``VERB("sunken")``,
the lexer produces the sequence is ``PREFIX_SUN`` + ``WORD("ken")``.

Another pitfall is related to sentinels, i.e. character codes that the lexer
applies to indicate the *buffer-limit*. The values for those codes are chosen
to be out of the range for sound regular expressions parsing human written text
which are 0x0 for buffer-limit and 0x1 for path termination.  If these values
are supposed to occur inside patterns, then alternative values need to be 
specified, as shown in :ref:`sec:command-line`.

Summarizing, surprises in pattern mathing are due to an inprecise understanding
of matching borders. The result of an analysis step depends on the starting
position in the input stream.  That starting position depends on where the
previous match stopped, i.e. it depends on what pattern previously matched and
what it consumed. The end position depends on what pattern matches the
furtherst.  Prevention of surprises requires awareness of these aspects.

.. rubric:: Footnotes

   [#f1] The code fragment ``define { \run "sun"/[a-z]+ "sunken␣" }`` 
         in a Quex-source file produces the displayed result.


