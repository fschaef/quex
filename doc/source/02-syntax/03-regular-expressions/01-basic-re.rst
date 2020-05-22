..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

_sec:re-context-free:

Elementary Regular Expressions
------------------------------

The syntax elements to specify a single character are the following. 

.. describe:: x (a character in its UTF8 encoding)

   matches the character 'x', i.e. the code point that it represents.
   Exceptions are characters which are used as syntactic operators--such as
    ``.``, ``[``, and  ``]``. 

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


By default, the lexatoms of a generated DFA consist of unicode numeric values
corresponding to the given characters. This is appropriate as long as the data
source is provided in Unicode (or ASCII), or if a converting lexatom loader is
applied to convert towards unicode. On the other hand, the command line option
``--encoding`` followed by an encoding name instructs Quex to generate a DFA
that runs on character codes of a specific encoding. The list of possible 
encodings is listed with the command line option ``--encoding-list``.

Composition
^^^^^^^^^^^

The following paragraphs describe the composition of regular expressions.
Composition generates new regular expressions from existing ones. Any regular
expression can be reduced to elementary regular expressions and their
composition. Before showing the operations, a shorthand for character
concatenation is presented, namely the *quoted string*.

.. describe:: " ... " (a sequence of characters in double quotes)

   Double quotes are used to encode a linear sequence of single characters
   as-they-are. Any character, in particular the syntax operators, are coded
   with their code point. For example, a ``[`` stands for code point 91 (hex.
   5B), matches against a ``[`` and does not mean 'open character set'. 
     
   There are some exceptional characters which are not represented as they are.
   Any of those starts with a backslash. The ANSI-C escape characters are
   available via ``\a``, ``\b``, ``\f``, ``\n``, ``\r``, ``\t``, ``\v``.
   Further, there is ``\\`` which represents a 'real' backslash and ``\"``
   which represents a double quote. 
     
   The Unicode property ``\N{...}`` is also available since it results in a
   *single character*. However, other operators such as ``\P{....}`` result
   in *character sets*. They cannot be used inside strings.


Let ``R`` and ``S`` be regular expressions, either elementary regular
expressions or results from any kind of composition. The following syntax
describes their composition syntax--much of which is directly based on POSIX
extended regular expressions.
     
.. describe:: RS 

   concatenates two regular expression ``R`` followed by the regular expression
   ``S``. 
   
The result of ``RS`` matches any lexeme that can be built from the
concatenation of a lexeme that matches ``R`` followed by a lexeme that matches
``S``.  Concatenation on DFAs together with the *empty DFA* form a *monoid*
:cite:`Hazewinkel1997`. Section :ref:`sec-cut-concatenate` discusses this
subject in detail.

.. describe:: R* 

    *zero* or any number of occurrences of the regular expression ``R``. This
    is called the *Kleene operator*.


The ``*`` applied to the set of a language's characters is called the *Kleene
closure* :cite:`Hopcroft2006automata` or in the *free monoid construction*
:cite:`Lothaire1997combinatorics`. It represents the set of anything that may
be said in that language, including the empty word. Applied on the set of Latin
characters ``[a-z]+``, it comprises all possible English words including those
that are not yet invented and those that do not make sense.  Applied on the
nucleotide basis ``[GATC]``, it includes any DNA possible, those of all
possibly living things and those beyond.  Indeed, such expressions are
instances of Ian Stewart's 'hyperwebster' :cite:`Wapner2005pea` [#f3]_. It has
commonalities with the concept of infinity in real numbers. Infinity plus or
minus any real number is still infinity. When the lexemes of a hyperwebster are
all pruned at the front or the end by any string of letters, the remaining set
is still the original hyperwebster.

.. describe:: R+ 

    *one* or any number of occurrences of the regular expression ``R``. 
    
    
The ``+`` also called the *Kleene plus operation*. The correspondent set of
lexemes is equal to the Kleene closure without the empty word.  The common
usage of the ``.`` (all characters but newline) together with the ``+``
repetition operator in a regular expression ``.+`` matches everything until
newline.  This also works on systems where newline is coded as the sequence
'carriage return', 'line feed' (0x0D, 0x0A), because the 0x0D is eaten before
the 0x0A arrives.  However, it fails where newline is encoded as 'line feed',
'carriage return' (0x0A, 0x0D) [#f1]_. 

.. describe:: R? 

    *zero* or *one* ``R``, i.e. ``R`` is optional. 

.. describe:: R{2,5} 

    anywhere from two to five repetitions of the regular expressions ``R``.

.. describe:: R{2,} 

    two or more repetitions of the regular expression ``R``.

.. describe:: R{4} 

    exactly four repetitions of the regular expression ``R``.

.. describe:: R|S 

    either an ``R`` or an ``S``, i.e. ``R`` and ``S`` both match. This is
    usually called an *alternative* or *union*. The operation itself
    is discussed in greater detail along with DFA Algebra in section 
    :ref:`sec-dfa-algebra`.

.. describe:: (R) 

    matchs an ``R``; parentheses are used to *group* operations. That is,
    precedence is outruled, in the same way as the brackets in ``(a + b) *
    c`` outrule the precedence of multiplication over addition in algebraic
    expressions.

Modifiers
^^^^^^^^^

Regular expressions can be modified by the following operations.
      
.. describe:: \\R{ ... }

    Reverses the pattern specified in brackets. If for example, it is
    specified::

           \R{dlroW} => QUEX_TKN_WORD(Lexeme)

    then the token ``WORLD`` is sent upon the appearance of 'World' in the
    input stream.  This feature is useful for definitions of patterns of
    right-to-left writing systems such as Arabic, Binti and Hebrew. Chinese,
    Japanese, as well as ancient Greek, ancient Latin, Egyptian, and Etruscan
    can be written in both directions. Twofold reversion is equivalent to
    identity, i.e.::

           \R{\R{P}} = P

    for any pattern ``P``. Reversion plays an important role in the discussion
    of DFA algebra and Cut/Concatenate Arithmetic.

.. describe:: \\DNA{ ... }

   Checks the regular expression specified in brackets for that it contains only
   the ``GATC`` nucleotide symbols plus the shorthands ``R``, ``Y``, ``M``,
   ``K``, ``S``, ``W``, ``H``, ``B``, ``V``, ``D``, ``N`` following the
   nomenclature for incompletely specified bases
   :cite:`Cornish1985nomenclature`. The shorthands are expanded to alternative
   nucleotides as shown in table :ref:`tab_expanded_letter_code`.

.. describe:: \\RNA{ ... }

   Works respectively to ``\DNA`` only that thymin (``T``) is replaced by uracil 
   (``U``). The nomenclature is described in table :ref:`tab_expanded_letter_code`.

.. _tab_expanded_letter_code:

.. table:: Symbols for incompletely specified sequences of DNA/RNA.

   ======   =======================================  =================================
   Symbol   Represented Set                          Mnemonic
   ======   =======================================  =================================
    ``R``   ``G``, ``A``                             pu\ ``R``\ ine
    ``Y``   ``T``\ (≙\ ``U``), ``C``                 p\ ``Y``\ rimidine
    ``W``   ``A``, ``T``                             ``W``\ eak hydrogene bond
    ``S``   ``G``, ``C``                             ``S``\ trong hydrogene bond
    ``M``   ``A``, ``C``                             a\ ``M``\ ino group (|NH2| group)
    ``K``   ``G``, ``T``\  (≙\ ``U``)                ``K``\ etone
    ``H``   ``A``, ``C``, ``T``\  (≙ \``U``)         All but ``G`` (``G`` precedes ``H``)
    ``B``   ``G``, ``T``\  (≙\ ``U``), ``C``         All but ``A`` (``A`` precedes ``B``)
    ``V``   ``G``, ``C``, ``A``                      All but ``U``\ (≙\ ``T``) (``U`` precedes ``V``)
    ``D``   ``G``, ``T``\  (≙\ ``U``), ``A``         All but ``C`` (``C`` precedes ``D``)
    ``N``   ``G``, ``T``\  (≙\ ``U``), ``A``, ``U``  a\ ``N``\ y
   ======   =======================================  =================================

.. describe:: \\C{ R } or \\C(flags){ R }

    Applies case folding for the given regular expression or character set 'R'.


This supports the definition of regular expressions that need to map upper
and lower case patterns, i.e.::

       \C{select} 

matches for example:: 

       "SELECT", "select", "sElEcT", ...

The expression ``R`` passed to the case folding operation needs to fit 
the environment in which it was called. If the case folding is applied
in a character set expression, then its content must be a character
set expression, i.e.::

           [:\C{[a-z]]}:]   // is correct!

but::

           [:\C{[a-z]+)}:]  // is wrong!

This is so, since ``[a-z]`` is a character set and ``\C``, therefore,
produces a character set. ``[a-z]+`` is a state machine and, therefore
``\C`` delivers a state machine which cannot be used in ``[:`` ... ``:]``
set expressions.  The algorithm for case folding follows Unicode Standard
Annex #21 "CASE MAPPINGS", Section 1.3 :cite:`Unicode2015`. For
example, the character 'k' is not only folded to 'k' (0x6B) and 'K' (0x4B)
but also to 'K' (0x212A).  Additionally, Unicode defines case foldings to
multi character sequences, such as::

        ΐ   (0390) --> ι(03B9)̈(0308)́(0301)
        ŉ   (0149) --> ʼ(02BC)n(006E)
        I   (0049) --> i(0069), İ(0130), ı(0131), i(0069)̇(0307)
        ﬀ   (FB00) --> f(0066)f(0066)
        ﬃ   (FB03) --> f(0066)f(0066)i(0069)
        ﬗ   (FB17) --> մ(0574)խ(056D)

As a speciality of the Turkish language, the 'i' with and without the dot are
not the same. That is, a dot-less lowercase 'i' is folded to a dot-less
uppercase 'I' and a dotted 'i' is mapped to a dotted uppercase 'İ'. This
mapping, though, is mutually exclusive with the 'normal' case folding and is
not active by default. Table :ref:`_tab_flags_for_case_folding` describes the
flags to control the detailed case folding behavior:

.. _tab_flags_for_case_folding:

.. table:: Flags passed to ``\C`` case folding.

   ======  =================================================
   Flag    Enables
   ======  =================================================
   ``s``   ``s``\ imple case folding (no multi-characters).
   ``m``   ``m``\ ulti-character sequence generation.
   ``t``   ``t`` urkish case folding. 
   ======  =================================================

By default the flags *s* and *m* are set (i.e. ``\C{R}`` ≡ ``\C(sm){R}``)
for patterns and *s* (i.e. ``\C{R}`` ≡ ``\C(s){R}``) for character sets.
Characters that are beyond the scope of the current encoding or input
character byte width are cut out. 

Some case mappings may be supprising and trigger unexpected notifications.  For
example the case mapping for '\C{s}' consists not only of the letters 's'
(0x53) and 'S' (0x73) but also of 'ſ' (0x17F for Unicode 'LATIN SMALL LETTER
LONG S').  So if '\C{s}' is used while the lexatom size is setup to one byte,
the result will exceed the numerical boundaries.

.. describe:: \\TNot{R}

   Matches the *tersest deviation* of ``R``.  This expression accepts when the
   first character appears that lets wards off ``R`` from matching. 

For example, ``\TNot{abc}`` matches on an incoming ``z`` immediately, because a
lexeme starting with ``z`` may never match ``abc``. When a sequence starts with
``ab``, then ``\TNot{abc}`` matches only, if ``ab`` is followed by something
different from ``c``. So, ``abz`` is a lexeme matched by ``\TNot{abc}``. The
symmetric equivalent to the tersest deviation operator is the *prolix*
operator.

.. describe:: \\Prolix{R}

   Matches the set of all paths that can be walked inside ``R`` starting
   from its initial state.

For example, if ``R`` is ``"abc"``, then ``\\Prolix{R}`` matches ``a``, ``ab``,
and ``abc``, because they are all paths that can be walked inside ``R``
from its initial state without deviating from its graph.


Shorthand and Macro Expansion
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Shorthands and macros can be expanded as follows.

.. describe:: {NAME} 

   the expansion of the shorthand "NAME" as defined in the ``define`` section
   (see section :ref:`sec:top-level-configuration`).

.. describe:: {MACRO ARG0 ARG1}

   expands the macro ``MACRO`` and passes ``ARG0`` and ``ARG1`` as argments.

.. note:: 

   The brackets for pattern substituion and the brackets required for framing
   a command are not the same--both need to be specified. E.g.  to reverse
   what has been defined as ``PATTERN`` it needs to to be written::

                      \R{{PATTERN}} 

   which reads from inside to outside: expand the pattern definition,
   then reverse expanded pattern. 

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

*Summary on Basic Regular Expressions*

An elementary regular expression related to a state transition in a pattern
matching DFA. It is the basic building block of any regular expression.
With concatenation, alternatives, and repetition DFAs can be designed that
circumscribe sets of lexemes to be matched. To this point, match conditions are
concerned solely with the lexeme that they match.  Dependencies on conditions
before or after the lexeme are now discussed in the following section. Later
sections will further introduce sophisticated operations on DFAs as they are
*cut arithmetic* and *DFA algebra*.

.. rubric:: Footnotes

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
