Brief Command: Token Sending
----------------------------

A ``=>`` following a regular expression initiates the definition of a brief
command. The most essential task, namely *token sending* is done as follows.
Directly what follows the ``=>`` is the something that specifies the token
identifier. A token id can be specified by a plain number as described in
:ref:`sec_number_specification`. The followin defines how tokens can be sent
with ids 27, 4096, 302, and 34469 as reactions to detected keywords ``Z``,
``honey``, ``butter``, and ``bread``.

.. code-block:: cpp

    Z      => 27;
    honey  => 0x1000;             // decimal: 4096
    butter => 0o456;              // decimal: 302 hex: 12E
    bread  => 0b1000011010100101; // decimal: 34469 hex: 86A5

Token ids can also be specified in terms of their unicode code point. This can
be done by specifying a character in single quotes, such as ``'a'`` for the
code point 97, or with complete Unicode names such as in the following example.

.. code-block:: cpp

    "+"        => '+';
    "-"        => '-';
    ε          => 'ε';
    ∞|infinity => '∞';
    \U010455   => UC SHAVIAN_LETTER_MEASURE;
    \x23       => UC NUMBER_SIGN;

The way that plus and minus operators are passed comes handy in the context of
parser generators such as yacc :cite:`Johnson1975yacc` or bison
:cite:`Donnelly2000bison`.  The more explicit way to send tokens is by the
means of named token-ids as defined in the ``token`` section with their full
name, i.e. including the token prefix. By default, the token prefix is
``QUEX_TKN_``, so some of the above pattern action pairs could be specified
as::

.. code-block:: cpp

    "+"        => QUEX_TKN_PLUS;
    "-"        => QUEX_TKN_MINUS;
    ε          => QUEX_TKN_EPSILON;
    ∞|infinity => QUEX_TKN_INFINITY;

Alongside the named token-id, actual content of the token object may be
assigned. When the token-id name is followed by brackets ``(`` ... ``)``
the list of comma separated arguments act similar to constructor arguments 
of the token to be sent. For example,::

   [a-zA-Z_]+  => QUEX_TKN_VARIABLE(Lexeme);

sends a token with the id ``QUEX_TKN_VARIABLE`` and the ``text`` member
set to a copy of the lexeme that matched ``[a-zA-Z_]+``. Members of the 
token class can also be set explicitly. For example,::

     [0-9]+    => QUEX_TKN_NUMBER(number=(size_t)atoi((char*)Lexeme), text=LexemeNull);

matches an integer number and assigns its numeric interpretation, using
``atoi()``, to the member ``number`` in the token object to be sent. Details of
token construction are discussed in chapter :ref:`sec_token_classes`.

.. warning::

   Token sending does not really call the token constructor! Only those
   members are initialized which are set explicitly. Tokens are heavily
   reused, so anything not initialized remains as it was when it was last used.
   An appropriate analogy for token objects are *ships*. They are constructed
   before and desctructed only after the complete analysis processs. They ship
   token information from the lexer to the user (parser). But, the construction
   process is not supposed to slow down the analysis itself.
   
The variable ``Lexeme`` used above is not the only special variable provided
for brief commands.  Figure :ref:`fig_lexeme_variables` shows all variables
provided alongside brief commands as they are explained below.

.. _fig_lexeme_variables:

.. figure:: ../../figures/lexeme-variables.*

   Lexeme description variables.

.. data:: Lexeme

   A pointer to the first lexatom of the matched lexeme. The lexeme itself is
   temporarily zero-terminated for during the pattern action. 
   
.. data:: LexemeBegin

   This is identical to ``Lexeme``, except that no terminating zero is guaranteed.

.. data:: LexemeEnd

   A pointer to the first character after the lexeme which matches the current pattern.

.. warning:: ``Lexeme``, ``LexemeBegin``, and ``LexemeEnd`` point  into 
        the lexer's buffer. ``Lexeme`` can only be assumed to be zero-terminated 
        at the time when the related pattern matches. Further, it can only be 
        assumed to be at its position until the event of *buffer change*.

        It is the default's token class behavior to copy the lexeme. An
        alternative would be to store its length or the end of lexeme
        alongside. In that case, however, it must be guaranteed that
        the handler ``on_buffer_change`` updates the pointers properly.

.. data:: LexemeL

   The length of the lexeme.

.. data:: LexemeNull

   A globally constant object pointing to a lexeme of length zero. It is 
   useful in cases where it is required to set some string inside a token[#f2]_.

Arguments to the token send command can be specified without named assignments
of token object members. In that case, they set the solely the ``text`` member,
if the class provides it [#f3]_.

.. cfunction::  QUEX_TKN_EXAMPLE(L)

   If there is only one single unnamed parameter ``L``, it must either be
   ``Lexeme`` or ``LexemeNull``. The token class shall absorb the lexatom based
   on the assumption that the lexatom is zero-terminated.
   
.. cfunction:: QUEX_TKN_EXAMPLE(Begin, End)

   ``Begin`` points to the first lexatom of the text to be absorbed.
   ``End`` points to the first lexatom after the text to be absorbed. 
