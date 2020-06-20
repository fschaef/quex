Unary Graph Operations
======================

Elementary compositions only operated by plugging ε-transitions in the original
DFAs and did not process their graphs. This section is dedicated to operations
on a single DFAs graph.

Reversible Unary Graph Operations
---------------------------------

An modification is reversible, if for all possible operands ``A`` it is
possible to find a procedure that re-generates the original ``A`` from its
modification. There are two reversible graph operations, namely *reversion*
and *complement*.

.. describe:: \R{ RE }

    Reversion: Matches any lexeme that can be described as a reversed lexeme 
    matched by ``RE``.
    
    For example, ``\R{World}`` is equivalent to ``dlroW``.  This feature is
    useful for definitions of patterns of right-to-left writing systems such as
    Arabic, Binti and Hebrew. While in left-to-right mode, the words can be written
    in their original sequence. The reversion operator reorders the characters so
    that they match in reverse direction. Twofold reversion is equivalent to
    identity, for any DFA ``P`` it holds::

           \R{\R{P}} == P

.. describe:: \Not{ RE }

    Complement: Matches any lexeme not matched by ``RE``. The complement of the
    complement is equivalent to identity, namely for any DFA ``P``, it holds::

           \Not{\Not{P}} == P

Irreversible Unary Graph Operations
-----------------------------------

.. describe:: \\AccInv{R}

   Makes all non-acceptance states in ``R`` acceptance states and all
   acceptance states non-acceptance states.

.. describe:: \\AccFlush{R}

   Makes all states in ``R`` acceptance states.

.. describe:: \\InvDev{R}

   Matches the *infimum deviation* of ``R``. This expression accepts when the
   first character appears that wards off ``R`` from matching. 

.. describe:: \\Stem{R}

   Generates a DFA with a graph consisting of paths which stop at the
   first reached acceptance state of ``R``.

.. describe:: \\Crown{R}

   Generates a DFA with a graph consisting of paths starting from 
   first acceptance states of ``R``.

Sanity
------

Regular expressions may, actually, describe dysfunctional patterns.  A
*dysfunctional* pattern has, at least, one of the following properties.

    * It matches the zero-length lexeme. This would make the lexer accept
      without consuming any further lexatom from  the input stream, if no
      other pattern matches. The lexer would *stall in the loop of 
      accepting nothing and not progressing*.

    * There exists a state from where it matches on arbitrary repetitions of 
      any lexatom. If this state is reached the complete input stream would
      be consumed. Since the matching pattern is longer than any other,
      *all other patterns were outrun and dominated*.

The singular DFAs ``\Nothing`` and ``\Universal`` from
:numref:`sec:re-singular` are the prime example for dysfunctional patterns.
``\Nothing`` directly implements the first condition. ``\Universal`` implements
the second condition.  Notably, ``\Empty`` is not dysfunctional. It does not
accept the empty lexeme and does not consume an arbitrary number of arbitrary
lexatoms. It does what it is expected to do: it never ever matches.
Dysfunctionality can be healed by the ``\Sanitize`` command.

.. describe:: \\Sanitize{P}

   Sanitizes a pattern with regards to two issues. It removes a possible
   acceptance of the zero-length lexeme. It removes any possible acceptance of
   of arbitrary repetitions of arbirtrary lexatoms. 

The ``\Sanitize`` command is an irreversible unary operation. It leaves
``\Empty`` unchanged and transforms ``\Nothing`` and ``\Universal`` into
``\Empty``. The operation on singular DFAs is displayed in
:numref:`tab:syntax-modifications-sanity`.  

.. _tab:syntax-modifications-sanity:

.. table:: ``\Sanitize`` applied on singular DFAs.

  +-----------------+------------------------+---------------------------+
  |                 | Singular DFA           | Result of ``\Sanitize``   |
  +=================+========================+===========================+
  | functional      | ``\Empty``             | ``\Empty``                |
  +-----------------+------------------------+---------------------------+
  | dysfunctional   | ``\Nothing``           | ``\Emtpy``                |
  |                 +------------------------+---------------------------+
  |                 | ``\Universal``         | ``\Empty``                |
  +-----------------+------------------------+---------------------------+

Since the complement operation on a functional DFA is, by definition,
dysfunctional (it matches the zero-length lexeme), there is a shorthand
for a sanitized complement, namely:

.. describe:: \A{ R }

   Matches anything not matching ``R`` but not the zero-length lexeme.
  
.. note::  

    When sanitization is applied, instead of a propper definition, it is
    advisable to review the resulting DFA. This can be done within the
    ``define`` section with the ``\plot`` command. For example,::

       define {
           ...
           RAW_IDENTIFIER  {LETTER}{MORE}*
           IDENTIFIER      \Sanitize{RAW_IDENTIFIER}
           \plot (fh)      raw.dot       {RAW_IDENTIFIER}
           \plot (fh)      sanitized.dot {IDENTIFIER}
       }

    creates state machine graphs for the raw and the sanitized implementation
    of ``IDENTIFIER`` in the files ``raw.dot`` and ``sanitized.dot``. With the
    graphviz package, the commands::

       > dot -Tpdf raw.dot       -o raw.pdf
       > dot -Tpdf sanitized.dot -o sanitized.pdf

Auxiliary Unary Graph Operations
--------------------------------

.. describe:: \\DNA{ RE }

   Verifies that the content is a nucletoid sequence and expands shorthands.

The ``\DNA{}`` modifier checks the regular expression specified in brackets for that it contains only
the ``GATC`` nucleotide symbols plus the shorthands ``R``, ``Y``, ``M``,
``K``, ``S``, ``W``, ``H``, ``B``, ``V``, ``D``, ``N`` following the
nomenclature for incompletely specified bases
:cite:`Cornish1985nomenclature`. The shorthands are expanded to alternative
nucleotides as shown in table :ref:`tab:expanded_letter_code`.

.. describe:: \\RNA{ ... }

   Works respectively to ``\DNA`` only that thymin ``T`` is replaced by uracil 
   ``U``. 

.. _tab:expanded_letter_code:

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

   
.. describe:: \\C{ RE } 

.. describe:: \\C(flags){ RE }

    Case folding for the given regular expression ``RE``.

The ``\C{}`` operator multiple representations of the same characters. In
particular, it supports the definition of upper and lower case patterns. For
example::

       \C{select} 

matches:: 

       "SELECT", "select", "sElEcT", ...

The case folding operation produces a result of the same type as its argument.
If the input is a DFA, then the output is a DFA.  If the case folding is
applied in a character set expression, then its input must be a character set
expression, i.e.::

           [:\C{[a-z]]}:]   // correct!

``[a-z]`` is a character set and the result is a character set which can 
be used in a character set expression in ``[:`` ``:]`` brackets.
However, ``\C{[a-z]+]}`` results in a DFA and cannot be used in character set
expressions, i.e.::

           [:\C{[a-z]+}:]  // error!

The algorithm for case folding follows Unicode Standard Annex #21 "CASE
MAPPINGS", Section 1.3 :cite:`Unicode2015`. For example, the character 'k' is
not only folded to 'k' (0x6B) and 'K' (0x4B) but also to 'K' (0x212A).
Additionally, Unicode defines case foldings to multi character sequences, such
as::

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

.. table:: Flags passed to ``\C(flags){}`` case folding.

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

Some case mappings may be surprising and trigger unexpected notifications.  For
example the case mapping for '\C{s}' consists not only of the letters 's'
(0x53) and 'S' (0x73) but also of 'ſ' (0x17F for Unicode 'LATIN SMALL LETTER
LONG S').  So if '\C{s}' is used while the lexatom size is setup to one byte,
Quex might warn about the violation of numerical limits.



