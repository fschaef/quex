_sec:re-context-free:

Context Free Regular Expressions
==================================

Context free regular expressions match  against an input independent on the
context of what precedes or follows it.  Pre- and post-context dependent
pattern matching is explained in the subsequent section.  The syntax of Quex's
regular expressions is in many aspects identical to that of the popular tools
'lex' and 'flex' :cite:`Lesk1975lex`. The input file encoding of all Quex files
is UTF8. Explanations are kept partly formal and partly exemplary to facilitate
comprehension.

Character/Lexatom Specification
###############################

The syntax elements to specify a single character are the following.

.. describe:: x (a character in its UTF8 encoding)

    matches the character 'x', i.e. the code point that they represent.
    Exceptions are characters which are used as syntactic operators--such as
    ``.``, ``[``, and  ``]``. 

.. describe:: \\a \\b \\f \\n \\r \\t \\v \\\\ \\"

    the ANSI-C escape characters.

.. describe:: \\+ \\* \\? \\/ \\: \\| \\$ \\^ \\- \\. \\[ \\] \\( \\) \\{ \\} 

    that is, backslashed syntactic operators represent the syntactic operator's
    character itself. For example `\\+` represents a '+' and does not trigger a
    syntax operation.

.. describe:: \\U11A0FF 

     the character with hexadecimal value 11A0FF. A maximum of *six*
     hexadecimal digits can be specified.  Hexadecimal numbers with less than
     six digits must either be followed by a non-hex-digit, a delimiter such as
     ``"``, ``[``, or ``(``, or specified with leading zeroes (i.e. use
     \\U00071F, for hexadecimal 71F). The latter choice is probably the best
     candidate for an 'established habit'. Hexadecimal may can contain be
     uppercase or lowercase letters from A to F.

.. describe:: \\X7A27 

     the character with hexadecimal value 7A27. A maximum of *four* hexadecimal
     digits can be specified. The delimiting rules are are analogous to the
     rules for `\U`. 

.. describe:: \\x27 

    the character with hexadecimal value 27. A maximum of *two* hexadecimal
    digits can be specified. The delimiting rules are are analogous to the
    rules for `\U`. 

.. describe:: \\123 

    the character with octal value 123, a maximum of three digits less than 8
    can follow the backslash. The delimiting rules are analogous to the rules
    for `\U`. 

.. describe:: \\0 

     a NULL character (ASCII/Unicode code point 0). This is to be used with
     *caution*!  The NULL character is also used a buffer delimiter!
     See section :ref:`sec:formal-command-line-options` for specifying a different
     value for the buffer limit code.

Two special expressions are exist for historic reasons, due to the tradition of
lex/flex, namely the signals for *failure* and *end of input stream*.

.. describe:: <<EOF>> 

    the incidence of an end-of-file (end of data-stream) it is a synonym for
    the incidence handler ``on_end_of_stream``. 

.. describe:: <<FAIL>> 

    the incidence of failure, i.e. no single pattern matched. It is a synonym
    for ``on_failure``.

In Quex's terminology they are actually event handlers.  The corresponding
event handlers ``on_end_of_stream`` and ``on_failure`` are explained in section
:ref:`sec:incidence-handlers`.

.. note::

   The space character (UCS code point 32) is not allowed except in quotes or
   in range boundaries. In fact, it is supposed to separate the pattern from
   subsequent tokens such as ``=>``. Also, it cannot be backslash-ed.
   
   The backslash also does not suppress newline. A pattern must be completely
   specified in a single line. The ``define`` section may be used to break
   down patterns into smaller ones and combine them by expansion.

When the lexer's engine runs on Unicode a character corresponds directly to a
lexatom, a character corresponds to the triggering condition for a state
transition. If the engine runs on UTF8, for example, a character corresponds to
the sequence of byte lexatoms that represent the character in UTF8. The 
values specified by the syntax elements below are characters. If a buffer
encoding is specified, the values are translated accordingly.

Character Sets
##############

Set of alternative characters may be specified by set expressions. 

.. describe:: . 

   matches any character until the occurrence of 0x0A for newline. This still
   works on systems where newline is coded as the sequence 0x0D, 0x0A. However,
   it fails where newline is encoded as 0x0A, 0x0D. In such cases,
   ``\Not{(\r\n)|(\n\r)|\n}`` might be used as explained later. (TODO: clearer!
   avoid forward references).

.. describe:: [xyz]

   a set of characters. In this example, the pattern matches either an ``x``, a
   ``y``, or a ``z``.  Character sets specify an *alternative* expression for a
   single character.  For the specification syntactic operators in their original
   meaning backslashes have to be prefixed.

.. describe:: [:expression:]

   matches a set of characters that result from a character set expression
   `expression`. Section :ref:`sec:re-character-sets` discusses this feature
   in detail.  In particular ``[:alnum:]``, ``[:alpha:]`` and the like are
   the character sets as defined as POSIX bracket expressions.

.. describe:: [abj-oZ]

   matches a character set with a range in it. The example matches an ``a``, a
   ``b``, any letter from ``j`` through ``o``, and a ``Z``. The minus ``-`` is
   used to specify a range. The character to its left is the first character in
   the range.  The character to its right part is the last character of the
   range. Thus, ``j-o`` is equivalent to ``jklmno``. 

.. describe:: [^A-Z\\n]

   matches a negated character set, i.e., any character but those specified.
   The ``^`` character indicates *negation* at this point.  The example
   expression matches any character *except* any latin uppercase letter or
   newline.

.. describe:: \\P{ Unicode Property Expression }

   the set of characters for which the `Unicode Property Expression` holds.
   Note, that these expressions cannot be used inside quoted strings.

.. describe:: \\N{ UNICODE CHARACTER NAME }

     the code of the character with the given Unicode character name. This is 
     a shortcut for ``\P{Name=UNICODE CHARACTER NAME}``. For possible
     settings of this character see :cite:`Unicode2015`.

.. describe:: \\G{ X }

     the code of the character with the given *General Category*. This is 
     a shortcut for ``\P{General_Category=X}``. Note, that these expressions 
     cannot be used inside quoted strings. For possible settings of the 
     ``General_Category`` property, see section :ref:`sec-formal-unicode-properties`.

.. describe:: \\E{ Codec Name }

     the subset of Unicode characters which is covered by the given encoding.
     Using this is particularly helpful to cut out uncovered characters when a
     encoding engine is used (see :ref:`sec:engine-encoding`).

For details about Unicode code tables consider the standard :ref:`Unicode50`.
Section :ref:`sec:ucs-properties` gives an overview over the Unicode property
system.

Repetition, Concatenation, and Alternatives
###########################################

.. describe:: " ... " (a sequence of characters in double quotes)

   Double quotes are used to encode a linear sequence of characters as-is,
   except backslash ``\`` and double quote ``"``, as is. Any character, in
   particular the syntax operators, are coded with their code point. For
   example, a ``[`` stands for code point 91 (hex.  5B), matches against a
   ``[`` and does not mean 'open character set'. 
     
   A backslash is the first character of a special character. The ANSI-C escape
   characters are available via backslash, as they are ``\a``, ``\b``,
   ``\f``, ``\n``, ``\r``, ``\t``, ``\v``. Further, there is ``\\``
   which represents a 'real' backslash and ``\"`` which represents a double
   quote. 
     
   The Unicode property ``\N{...}`` is also available since it results in a
   *single character*. However, other operators such as ``\P{....}`` result
   in *character sets*. They cannot be used inside strings.


Let ``R`` and ``S`` be regular expressions, i.e. a chain of characters
specified in the way mentioned above, or a regular expression as a result from
the operations below.  Much of the syntax is directly based on POSIX extended
regular expressions.
     
.. describe:: RS 

   concatenates two regular expression ``R`` followed by the regular expression
   ``S``. The result matches any lexeme that can be represented by the
   concatenation of a lexeme that matches ``R`` followed by a lexeme that
   matches ``S`.  Concatenation on DFAs together with the *empty DFA* form a
   *monoid* :cite:`Hazewinkel1997`. Section :ref:`sec-cut-concatenate`
   discusses this subject in detail.

.. describe:: R* 

    *zero* or more occurrences of the regular expression ``R``.

.. describe:: R+ 

    *one* or more repetition of the regular expression ``R``.

.. describe:: R? 

    *zero* or *one* ``R``. That means, there maybe an ``R`` or not.

.. describe:: R{2,5} 

    anywhere from two to five repetitions of the regular expressions ``R``.

.. describe:: R{2,} 

    two or more repetitions of the regular expression ``R``.

.. describe:: R{4} 

    exactly four repetitions of the regular expression ``R``.

.. describe:: R|S 

    either an ``R`` or an ``S``, i.e. ``R`` and ``S`` both match. This is usually 
    called an *alternative*. The union is, in fact, a set operation which is 
    discussed in detail in the frame of DFA algebra :ref:`sec-dfa-algebra`.

.. describe:: (R) 

    match an ``R``; parentheses are used to *group* operations, i.e. to
    override precedence, in the same way as the brackets in ``(a + b) * c``
    override the precedence of multiplication over addition in algebraic
    expressions.

Shorthand and Macro Expansion
#############################

.. describe:: {NAME} 

   the expansion of the shorthand "NAME" as defined in the ``define`` section
   (see section :ref:`sec:top-level-configuration`).

.. describe:: {MACRO ARG0 ARG1]

   expands the macro ``MACRO`` and passes ``ARG0`` and ``ARG1`` as argments.

.. note:: 

   The brackets for pattern substituion and the brackets required for framing
   a command are not the same--both need to be specified. E.g.  to reverse
   what has been defined as ``PATTERN`` it needs to to be written::

                      \R{{PATTERN}} 

   which reads from inside to outside: expand the pattern definition,
   then reverse expanded pattern. 

Modifiers
##########

The following modifiers allow to modify a given pattern.
      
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

               [:\C{[:union([a-z], [ﬀİ]):]}:]   // correct
               [:\C{[a-z]}:]                    // correct

    but *not*::

               [:\C{union([a-z], [ﬀİ])}:]       // wrong
               [:\C{a-z}:]                      // wrong

    The algorithm for case folding follows Unicode Standard Annex #21 "CASE
    MAPPINGS", Section 1.3 :cite:`Unicode2015`. That is for example, the
    character 'k' is not only folded to 'k' (0x6B) and 'K' (0x4B) but also to
    'K' (0x212A).  Additionally, Unicode defines case foldings to multi
    character sequences, such as::

            ΐ   (0390) --> ι(03B9)̈(0308)́(0301)
            ŉ   (0149) --> ʼ(02BC)n(006E)
            I   (0049) --> i(0069), İ(0130), ı(0131), i(0069)̇(0307)
            ﬀ   (FB00) --> f(0066)f(0066)
            ﬃ   (FB03) --> f(0066)f(0066)i(0069)
            ﬗ   (FB17) --> մ(0574)խ(056D)

     .. note::

        Some case mappings may be supprising and trigger unexpected
        notifications. For example the case mapping for '\C{s}' consists not
        only of the letters 's' (0x53) and 'S' (0x73) but also of 'ſ' (0x17F).
        So if '\C{s}' is used in a single-byte buffer setup, Quex will 
        warn about the pattern containing elements that are incompatible with
        the buffer specification.

    As a speciality of the Turkish language, the 'i' with and without the dot
    are not the same. That is, a dot-less lowercase 'i' is folded to a dot-less 
    uppercase 'I' and a dotted 'i' is mapped to a dotted uppercase 'İ'. This 
    mapping, though, is mutually exclusive with the 'normal' case folding and 
    is not active by default. The following flags can be set in order to
    control the detailed case folding behavior:

     .. describe:: s

        The *s* flag enables simple case folding disabling the generation 
        of multi-character sequences.

     .. describe:: m

        The *m* flag enables the case folding to multi-character sequences.
        This flag is not available in character set expressions. In this
        case the result must be a set of characters and not a set of character
        sequences.

     .. describe:: t

        By setting the *t* flag, the turkish case mapping is enabled. Whenever
        the turkish case folding is an alternative, it is preferred.
    
    The default behavior corresponds to the flags *s* and *m* (i.e. ``\C{R}``
    ≡ ``\C(sm){R}``) for patterns and *s* (i.e. ``\C{R}`` ≡ ``\C(s){R}``) for
    character sets. Characters that are beyond the scope of the current
    encoding or input character byte width are cut out. 


Any character specified as character code, i.e. using `\`, `\x`, `\X`, or `\U`
is considered to be a Unicode code point. For applications in English spoken
cultures this is identical to the ASCII encoding. 


*Sanity*

The previous section presented a short summary on regular expression syntax.
While the following sections go into more detail, they also provide more
powerful means to model matching behavior. However, with these operations it
becomes more challenging to define the exact desired regular expression.  In
particular, patterns may be *admissible* and *inadmissible*.  An *inadmissible*
pattern has one ore more of the following properties.

    * It matches the zero-length lexeme. This would make the lexeme accept
      without consuming any further lexatom from  the input stream. The 
      lexer would stall.

    * There exists a state from where it matches on arbitrary repetitions of 
      any lexatom. If this state is reached the complete input stream would
      be consumed.

A lexer containing an inadmissible pattern must be considered unstable.
Its functioning cannot be guaranteed.

Any pattern which is not *inadmissible* in the above sense is *admissible* and
vice versa.  Whenever an inadmissible pattern is detected, an error is
reported.  As a shorthand to transform a pattern into a *sane* pattern the
following command may be used.

.. describe:: \\Sanitize{P}

     Sanitizes a pattern with regards to two issues. First, it removes
     acceptance of the zero-length lexeme. Second, it removes acceptance of
     tails of infinite length and arbirtrary lexatoms. 
     
The command line option ``--language dot`` allows to print state machine
graphs. It is advisable to print graphs for the sanitized state machine
in order to see whether it conforms the expectations.

Notably, this command cannot sanitize patterns that do not accept anything or
accept everything. 


*Special DFAs*

There are three DFAs which exist primarily as arithmetic or algebraic
constructs. They are not considered to serve a direct practical purpose for
pattern matching on their own. They are the following:

.. describe:: \\Nothing

   matches solely the lexeme of zero-length. A lexer containing this pattern
   will inavitably stall as it accepts without proceeding in the input stream.

.. describe:: \\Empty

   is a DFA where the associated set of matched lexemes is empty. It does not
   accept any lexatom. A lexer containing only this pattern will inavitably
   trigger a 'match failure'.

.. describe:: \\Any

   Matches absolutely anything, but not the lexeme of zero length.

.. describe:: \\Universal

   is a DFA which matches absolutely everything, even the lexeme of zero 
   length. A lexer with this pattern will consume the complete input stream
   at once and ignore any other pattern.

Figure :ref:`fig-special-dfas` displays the state machines according to the 
three DFAs.
