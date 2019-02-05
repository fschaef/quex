..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

Brief Command: Token Sending
----------------------------

A ``=>`` following a regular expression initiates the definition of a brief
command. The most essential task, namely *token sending* is done as follows.
Directly what follows the ``=>`` designates the token id. A token id can be
specified as a plain number (section :ref:`sec_number_specification`) or by
name.  The following triggers a sending of tokens with the ids 27, 4096,
302, and 34469 as reaction to detected keywords ``Z``, ``honey``, ``butter``,
and ``bread``.

.. code-block:: cpp

    Z      => 27;
    honey  => 0x1000;             // decimal: 4096
    butter => 0o456;              // decimal: 302   hex: 12E
    bread  => 0b1000011010100101; // decimal: 34469 hex: 86A5

Token ids can also be specified in terms of their unicode code point. This can
be done by specifying a character in single quotes, such as ``'a'`` for the
code point 97, or with complete Unicode names. An example can be seen below.

.. code-block:: cpp

    "+"        => '+';
    "-"        => '-';
    ε          => 'ε';
    ∞|infinity => '∞';
    \U010455   => UC SHAVIAN_LETTER_MEASURE;
    \x23       => UC NUMBER_SIGN;

The way that plus and minus operators are passed comes handy in the context of
parser generators such as Yacc :cite:`Johnson1975yacc`, Bison
:cite:`Donnelly2000bison`, Lemon :cite:`HippSqLiteLemon:2019`, or ANTLR
:cite:`parr2013definitive`.  A more explicit way to specify token ids is by
named token-ids. Names to be used should be defined in a top-level ``token``
section :ref:`sec_top_level_token`. As a token sender their full name must be
specified , i.e. including the token prefix. By default, the token prefix is
``QUEX_TKN_``. So, some of the above pattern action pairs could be specified
as::

.. code-block:: cpp
    token{ PLUS; MINUS; EPSILON; INFINITY; }

    mode EXAMPLE {
       "+"        => QUEX_TKN_PLUS;
       "-"        => QUEX_TKN_MINUS;
       ε          => QUEX_TKN_EPSILON;
       ∞|infinity => QUEX_TKN_INFINITY;
    }

Alongside the named token-id, more content of the token object may be assigned.
When the token-id name is followed by brackets ``(`` ... ``)`` a list of comma
separated arguments act similar to constructor arguments.  For example,::

   [a-zA-Z_]+  => QUEX_TKN_VARIABLE(Lexeme);

sends a token with the id ``QUEX_TKN_VARIABLE`` and the ``text`` member
set to a copy of the lexeme that matched ``[a-zA-Z_]+``. Members of the 
token class can also be set explicitly. For example,::

     [0-9]+    => QUEX_TKN_NUMBER(number=(size_t)atoi((char*)Lexeme), text=LexemeNull);

matches an integer number and assigns its numeric interpretation, using
``atoi()``, to the member ``number`` in the token object to be sent. Details of
token class definition and token construction are discussed in chapter
:ref:`sec_token_classes`.

.. warning::

   Token sending does not really call the token constructor! Only those members
   are initialized which are set explicitly. Tokens are heavily reused during
   the process of lexical analysis. Anything which is not explicitly set
   remains as it was when it was last used.  An appropriate analogy for token
   objects are *ships*. They are constructed before and desctructed only after
   the complete analysis processs. They quickly ship token information from the
   lexer to the user (parser). However, the process of token construction shall
   not slow down the analysis itself.
   
Argument names may be omitted, if only the ``text`` member is to be set, as
long as the token class provides setting it [#f3]_.

.. cfunction::  QUEX_TKN_EXAMPLE(L)

   If there is only one single unnamed parameter ``L``, it must either be
   ``Lexeme`` or ``LexemeNull``. The token class shall absorb the lexatom based
   on the assumption that the lexatom is zero-terminated.
   
.. cfunction:: QUEX_TKN_EXAMPLE(Begin, End)

   ``Begin`` points to the first lexatom of the text to be absorbed.
   ``End`` points to the first lexatom after the text to be absorbed. 

.. rubric:: Footnotes

.. [#f3] In later chapters it is discussed how token classes can be customized.
         The ``text`` member can only be set during token sending, if the token
         class provides the ``take_text`` function.

