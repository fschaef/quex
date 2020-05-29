..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

_sec:syntax-re-elementary-regular-expressions:

Elementary Regular Expressions
------------------------------

An elementary regular expression describes an elementary DFA. An elementary DFA
consisting of an initial state, an acceptance state and a condition for which
the state transits from the former to the latter. Defining a transition
condition as *lexatom equals value* results in a DFA such as on the left side
of figure :numref:`fig:syntax-re-single-transition`.  A condition of the form
*lexatom is element of set* permits one to combine the transitions of the right
DFA of :numref:`fig:syntax-re-single-transition` into a single transition
[#f1b].  The first subsection introduces syntactic means to express conditions
of *lexatom equals value*. The second part shows how to express conditions of
*lexatoms is element of set*.

.. _fig:syntax-re-single-transition:

.. figure:: ../../figures/state-machine-two-states.svg
   :scale: 60%
   :align: center
   
   Elementary DFAs consisting of an initial state and an acceptance states. 

Regular expressions describe DFAs in terms of characters and not in terms of
lexatoms. The last subsection discusses how elemetary regular expressions may
result in non-trivial DFAs when a character cannot be mapped one-to-one into
a lexatom. 

Single Character Transition DFAs
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The syntax elements to specify a DFA consisting of a single transition
triggered by a single character are the following. 

.. describe:: x (a character in its UTF8 encoding)

   matches the character 'x', i.e. the code point that it represents.
   Characters which are syntactic operators--such as ``.``, ``[``, and  ``]`` 
   cannot be specified that way. 

   The input encoding of lexical analyzer description files is UTF8. Something
   referred here as a character must appear in the raw file as the according
   UTF8 byte sequence.

.. describe:: \\a \\b \\f \\n \\r \\t \\v \\\\ \\"

   ANSI-C escape characters as show in table :ref:`syntax-re-ansi-escape-characters`.

.. _tab:syntax-re-ansi-escape-characters:

.. table:: ANSI-C Escape Characters

    ===================  ====================  ======================================
     Escape Sequence      Value (hex)           Meaning
    ===================  ====================  ======================================
     ``\a``               0x07                  Bell
     ``\b``               0x08                  Backspace
     ``\f``               0x0C                  Formfeed Page Break
     ``\n``               0x0A                  Line Feed
     ``\r``               0x0D                  Carriage Return
     ``\t``               0x09                  Horizontal Tab
     ``\v``               0x0B                  Vertical Tab
    ===================  ====================  ======================================

.. describe:: \\+ \\* \\? \\/ \\: \\| \\$ \\^ \\- \\. \\[ \\] \\( \\) \\{ \\} 

   The characters ``+``, ``*``, ``?``, ``/``, ``:``, ``|``, ``$``, ``^``,
   ``-``, ``.``, ``[``, ``]``, ``(``, ``)``, ``{``, and ``}`` act as syntactic
   operators. To represent their original meaning, they must be preceeded by a
   backslash.  For example ``\\+`` represents a ``+`` and does not trigger a
   syntax operation.

.. note::

   A space character (code point 32) can only be specified in quote or range
   boundaries (e.g. as ``" "`` or ``[ ]``).  Outside these boundaries it
   is the delimiter to terminates the regular expression. 

   The backslash does not suppress newline. A pattern must be completely
   specified in a single line. Large expression can be avoided by a hierarchic
   composition of macros defined in the ``define`` section
   :ref:`sec:syntax-behavior-define`.

.. describe:: \\U11A0FF 

   A ``\U`` followed by *six* or less hexadecimal digits specify the
   according numeric value. The expression above specifies 0x11A0FF. A
   maximum of *six* hexadecimal digits can be specified.  Hexadecimal numbers
   with less than six digits must either be followed by a non-hex-digit or
   specified with leading zeroes (i.e. use \\U00071F, for hexadecimal 71F).
   Hexadecimal numbers may can contain be uppercase or lowercase letters from A
   to F.

.. describe:: \\X7A27 

   A ``\X`` followed by *four* or less hexadecimal digits specifies the
   according numeric value.  The number format is analogous to `\U`. 

.. describe:: \\x27 

   A ``\x`` followed by *two* or less hexadecimal digits specifies the
   according numeric value.  The number format is analogous to `\U`. 

.. describe:: \\123 

   the character with octal value 123, a maximum of three digits (from 0 to 7)
   can follow the backslash. The delimiting rules are analogous to those of `\U`.

.. describe:: \\0 

   a NULL character (ASCII/Unicode code point 0). This is to be used with
   *caution*.  The NULL character is also used a buffer delimiter.  Section
   :ref:`sec:formal-command-line-options` shows how to specify a different
   value for the buffer limit code.
    
.. describe:: \\N{ unicode character name }

   the code point of the character with the given Unicode character name. For
   possible settings of this character see :cite:`Unicode2015` on the ``Name``
   property. For example,::

                        \N{MUSICAL SYMBOL G CLEF}

   represents the value 0x1D11E representing the musical symbol 𝄞.

Character Set Transition DFAs
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

To this point, only those elementary DFAs have been describe with a transition
condition of the form *lexatom equals value*. This section describes regular
expressions matching any lexatom of a set. That is, the according elementary
DFA has transition conditions of the form *lexatom is element of set*. Character
sets can be specified in the following ways.

    * Syntactic operator, namely ``.``\ .

    * Definitions bracketed in ``[`` and ``]``.

    * Queries such as in ``\G{...}``.

    * Operations bracketed in ``[:`` and ``:]``.


The ``.`` defines a character set consisting of all characters except newline 
(code point 0x0A). This operator is rooted in tradition of lex/flex. Since its
appearance does not suggest what it actually does, it is probably better avoided
in favor of explicit definitions.

Sets can be described in terms of a list of their elements inside a 
range in square brackets.

.. describe:: [xyz]

   a set of characters consisting of the listed characters. In this example,
   the pattern matches either an ``x``, a ``y``, or a ``z``. Any elementary
   single character expression may be used inside the brackets.

.. describe:: [j-o]

   matches a character set given by a range between the code points of two
   characters left and right to the ``-`` sign.  The character set is
   equivalent to the list of (integer) code points between the Unicode code
   points of the first and the last character--both borders included.  Sorting
   orders are therefore irrelevant.  ``j-o`` is equivalent to ``jklmno``. 

Lists of characters and ranges may occur together and multiple times inside
one square bracket pair. For example, the expression ``[A-Za-z0-9_]`` matches all lower and
uppercase letters, all numbers and the underscore ``_``.

.. describe:: [^ ...]

   matches a negated character set, i.e. any character but those specified.
   The ``^`` signalizes *negation* in this context.  For example ``[^ \t\n]``
   matches anything but space, tabulator, and newline.  

Character sets can also be defined as the result of queries. During the
discussion of single character DFAs, the ``\N{...}`` has been introduced
which provided the single character of a given name from the Unicode
database. Further, properties and encodings may be queried by the following
means.

.. describe:: \\P{ Unicode Property Expression }

   the set of characters for which the `Unicode Property Expression` holds.

Property expressions have the form ``property-name=value``. For example,::

   \P{Name=MUSICAL SYMBOL G CLEF}

delivers a set of characters containing the single element 𝄞. The operation
``\N{}``, as mentioned before, is actually a shorthand for quering the property
``Name``,

.. describe:: \\G{ X }

   the set of characters withing a specific Unicode *General Category*. This is 
   a shortcut for ``\P{General_Category=X}``. 

Possible settings for ``\P{}`` and ``\G{}`` are provided in section
:ref:`sec-formal-unicode-properties`. 

.. describe:: \\E{ Encoding Name }

  the subset of Unicode characters which is covered by the given encoding.

Using this is particularly helpful to filter characters from a specific
encoding. ``\E{iso8859_9}``, for example consists of all characters provided
by ISO8859-9 (8bit encoding for Turkish). None of the query expressions
can be used in quotes, since they result in character sets and not in characters.

Queries are a special type of operation. In general, character set operations
are bracketted by ``[:`` and ``:]``.

.. describe:: [: OP :]

   matches a set of characters that result from a character set operation
   ``OP``. 
   
Character set operations query, select, filter or combine character sets.
The character set expression ``[:alpha:]``, for example, matches
all Latin letters, i.e.  all Unicode code points from from `a` (0x61) to `z`
(0x7a) and `A` (0x41) to `Z` (0x5A). It is part of the set of POSIX bracket
expressions :ref:`Burns2001real` which are listed in
:numref:`tab:syntax-re-bracket-expressions`.  

.. _tab:syntax-re-bracket-expressions:

.. table::

    ==============  =================================  =====================================
    Expression      Meaning                            Related Regular Expression
    ==============  =================================  =====================================
    ``[:alnum:]``    Alphanumeric characters           ``[A-Za-z0-9]``                          
    ``[:alpha:]``    Alphabetic characters             ``[A-Za-z]``                             
    ``[:blank:]``    Space and tab                     ``[ \t]``                                
    ``[:cntrl:]``    Control characters                ``[\x00-\x1F\x7F]``                      
    ``[:digit:]``    Digits                            ``[0-9]``                                
    ``[:graph:]``    Visible characters                ``[\x21-\x7E]``                          
    ``[:lower:]``    Lowercase letters                 ``[a-z]``                                
    ``[:print:]``    Visible characters and spaces     ``[\x20-\x7E]``                          
    ``[:punct:]``    Punctuation characters            ``[!"#$%&'()*+,-./:;?@[\\\]_`{|}~]`` 
    ``[:space:]``    White space characters            ``[ \t\r\n\v\f]``                        
    ``[:upper:]``    Uppercase letters                 ``[A-Z]``                                
    ``[:xdigit:]``   Hexadecimal digits                ``[A-Fa-f0-9]``                          
    ==============  =================================  =====================================

POSIX bracket expressions are only concerned with the ASCII subset of Unicode
code points. This makes them impractical for a usage beyond the context of
English. The query expressions ``\P{}`` and ``\G{}``, in contrast, provide 
general solutions [#f1]_. 

Bracket operations can also contain set algebraic expressions
:cite:`Quine1969set` in terms of the operations ``union``, ``intersection``,
and ``complement``, as well as the derived operation ``difference``.
Together with ``\Empty`` as the empty set and ``\Any`` as the universe set
they constitute a set agebraic structure maintaining all fundamental laws
of algebra: Commutativity, Associativity, Distributivity. For intersections
and unions with the empty set and the universe set the rules of Identity
and Complement apply.  The set algebraic syntax is shown table
:ref:`tab:syntax-re-character-set-operations`. 

.. _tab:syntax-re-character-set-operations:

.. table::

    ===============================  =====================================================
    Syntax                           Example
    ===============================  =====================================================
    ``union(A0, A1, ...)``            ``union([a-z], [A-Z]) = [a-zA-Z]``
    ``intersection(A0, A1, ...)``     ``intersection([0-9], [4-5]) = [4-5]`` 
    ``complement(A0, A1, ...)``       ``complement([\x40-\5A]) = [\x00-\x3F\x5B-\U12FFFF]`` 
    ``difference(A, B0, B1, ...)``    ``difference([0-9], [4-5]) = [0-36-9]``
    ===============================  =====================================================

A ``union`` expression generates the union of all sets mentioned inside the
brackets.  An ``intersection`` expression results in the intersection of all
sets mentioned. The ``complement`` builds the complementary set of the union of
all mentioned sets. That is, the result is a set of characters which do not
occur in any the given set.  The difference between one set and another can be
computed via the ``difference`` function. Contrary to the ``union`` and
``intersection`` expressions, the arguments to ``difference`` may not be listed
arbitrarily-- ``difference(A, B)`` is not equal to ``difference(B, A)``.  The
``difference`` determines the difference between the first mentioned set and
all following arguments. 

At first glance, it seems unnatural to allow argument lists of arbitrary length
as arguments to ``complement`` and ``difference``. This choice, though, has
been made for the sake of convenience, to spare the user a ``union``
expression, in case that multiple sets are concerned.

A similar functionality to the character set algebra is provided by algebraic
functions on DFAs, as shown later in :ref:`sec_dfa_algebra` [#f2]_. The latter
are much more powerful than the character set related functions. However, they
relate to operations on sets of lexemes which are much more difficult to 
reflect on than the simple functions related algebra on numerical sets.

.. note::

    The ``difference`` and ``intersection`` operation can be used conveniently
    for filtering. For example

    .. code-block:: cpp

      [: difference(\P{Script=Greek}, \G{Nd}, \G{Lowercase_Letter}) :]

    results in the set of Greek characters except the digits and except the
    lowercase letters. To allow only the numbers from the Arabic code block
    ``intersection`` can be used as follows:

    .. code-block:: cpp

      [: intersection(\P{Block=Arabic}, \G{Nd}) :]

The result of character set expressions is not always easy to foresee. Using
Quex's command line functionality to display the results of regular expressions
may provide more insight into the result of an operation. For example, the
following command line displays what characters remain if the numbers and
lowercase letters are taken out of the set of Greek letters.

.. code-block:: bash

   > quex --set-by-expression 'difference(\P{Script=Greek}, \G{Nd}, \G{Lowercase_Letter})'

The command line query feature is discussed in chapter
:ref:`sec:command-line-queries`.  

Encoding
^^^^^^^^

That is,
they are defined independently of how they are coded.  
When
such an elementary DFA is translated into a specific encoding, the result might
actually be a DFA with more than two states.
:numref:`fig:syntax-re-pure-and-encoded` shows a DFA for matching an Arabic
number on character level (left) and encoded in UTF8, on lexatom level (right).


By default, lexatoms consist of unicode numeric values corresponding to the
given characters. This is appropriate as long as the data source is provided in
Unicode (or ASCII), or if a converting lexatom loader is applied to convert
towards unicode. On the other hand, the command line option ``--encoding``
followed by an encoding name instructs Quex to generate a DFA that runs on
numeric codes of a specific encoding. The list of possible encodings is
listed with the command line option ``--encoding-list``.


Summary
^^^^^^^

An elementary regular expression related to a state transition in a pattern
matching DFA. It is the basic building block of any regular expression.
With concatenation, alternatives, and repetition DFAs can be designed that
circumscribe sets of lexemes to be matched. To this point, match conditions are
concerned solely with the lexeme that they match.  Dependencies on conditions
before or after the lexeme are now discussed in the following section. Later
sections will further introduce sophisticated operations on DFAs as they are
*cut arithmetic* and *DFA algebra*.

.. rubric:: Footnotes

   [#f1b] The form *lexatom is element of set* can be interpreted as the
          results of an *alternative* (logical or) composition of multiple *lexatom
          equals value* conditions. This seems to be more complex, at first sight. 
          However, *lexatom equals value* consists of one comparison operation of a 
          *lexatom* with a *value*. In the the same way, *lexatom is element of set* 
          requires one is-element operation of a *lexatom* with a *lexatom set*.
          On an operational level, the complexity is the same. The latter, though,
          has expressive advantages.

   [#f1] In particular, the following expressions are preferable over the POSIX
         expressions in practical applications of a broader range: 
         ``\P{ID_Start}`` for the character set with which identifiers start, 
         ``\P{ID_Continue}`` for the character set on that identifiers continue, 
         ``\P{Hex_Digit}`` for hexadecimal digits, ``\P{White_Space}`` for all 
         kinds of whitespace, and ``\G{Nd}`` for numbers.

   [#f2] The algebra on character sets can be considered as a projection of
         the algebra on DFAs, which is discussed in section :ref:`sec_dfa_algebra`.
         That is, assume the subset of DFAs that consist solely of an initial state 
         and an acceptance state reached by a character set. Applying DFA operations 
         of union, intersection, difference, and complementation delivers a DFA 
         with a state transition on a character set that is equal to the character 
         set produced algebraic operations.
.. [#f1] In such cases, the ``\Not`` operator, as explained in
         :ref:`sec_dfa_algebra`, comes handy to define ``\Not{(\r\n)|(\n\r)|\n}``.

.. [#f2] When the buffer runs on an encoding where a character is represented
         by more than one code unit, there might actually be multiple intermediate
         states between the source and the target state.

.. [#f3] Given a language ``X`` with *N* letters, the set of matched
         lexemes by ``X*`` may be divided into *N* volumes according to the first letter. 
         Assumably, each volume's size should be the *N*'ths of the size of the complete set. 
         Since the first letter in each volume is the same, it is redundant
         and may be spared. However, when the first letter is cut in each volume, 
         what remains is the complet set of lexemes matched by ``X*``. Each 
         volume has the size of the complete set. These considerations relate
         to continuum theory and the cardinality of the set of real numbers 
         :cite:`Cohen2008set`.


.. |NH2| replace:: NH\ :sub:`2`
