.. _sec:usage-sending-tokens:

Pattern-Action Pairs
====================

Patterns are specified as a regular expression :ref:`sec_regular_expression`.
Reactions to matches are specified as *source code* in curly brackets ``{`` ...
``}`` or as *brief commands* following a ``=>`` and terminated with ``;``.
Brief commands are shorthands for actions solely related to token sending and
mode transitions. A pattern is separated from its associated action by
whitespace. The following shows a mode with three examples of pattern-action
pairs.::

    mode EXAMPLE {
        "keyword"  => QUEX_TKN_KEYWORD;
        [a-z]+     => QUEX_TKN_IDENTIFIER(Lexeme);
        "<"        { self.count_opening_tag++; }
    }

The first pattern-action pair specifies that a token is sent with the token-id
``QUEX_TKN_KEYWORD`` as soon as the string ``keyword`` is detected. Second,
when a sequence of lowercase letters is found, it is considered as an
identifier and a token with the id ``QUEX_TKN_IDENTIFIER`` is sent. The text
that it carries is the content of the lexeme that matched. Finally, when a
``<`` is found, some source code is executed that increments an internal
counter of tags.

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

The more explicit way to send tokens with specific token-ids is by the means of
named token-ids as defined in the ``token`` section. However, it must be
specified with its full name, i.e. including the token prefix. By default, the
token-prefix is ``QUEX_TKN_``, so some of the above pattern action pairs could
be specified as::

.. code-block:: cpp

    "+"        => QUEX_TKN_PLUS;
    "-"        => QUEX_TKN_MINUS;
    ε          => QUEX_TKN_EPSILON;
    ∞|infinity => QUEX_TKN_INFINITY;

Alongside the named token-id, actual content of the token object may be
assigned. When the token-id name is followed by brackets ``(`` ... ``)``
the list of comma separated arguments act as arguments to the constructor
of the token to be sent. For example,::

   [a-zA-Z_]+  => QUEX_TKN_VARIABLE(Lexeme);

sends a token with the id ``QUEX_TKN_VARIABLE`` and the ``text`` member
set to a copy of the lexeme that matched ``[a-zA-Z_]+``. Members of the 
token class can also be set explicitly. For example,::

     [0-9]+    => QUEX_TKN_NUMBER(number=(size_t)atoi((char*)Lexeme), text=LexemeNull);

matches an integer number and assigns its numeric interpretation, using
``atoi()``, to the member ``number`` in the token object to be sent. Details of
token construction are discussed in chapter :ref:`sec_token_classes`.

The variable ``Lexeme`` used above is not the only special variable provided
for brief commands.  Figure :ref:`` shows all variables provided alongside
brief commands as they are explained below.

.. _fig-lexeme-variables:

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

``brief`` and ``keywords``
--------------------------

The token sending can be done even more concisely relying on specific
subsections tagged with ``brief`` and ``keywords``. In these sections no ``=>``
operator is required.  A ``brief`` section, contains pattern action pairs
given by regular expressions on brief token names. Further, the homogeneous
construction of token objects is specified in terms of flags.
That is a lengthy section of operators such as

.. code-block:: cpp

    ...
    "="  => QUEX_TKN_OP_ASSIGNMENT(LexemeNull);
    "+"  => QUEX_TKN_OP_PLUS(LexemeNull);
    "-"  => QUEX_TKN_OP_MINUS(LexemeNull);
    "*"  => QUEX_TKN_OP_MULT(LexemeNull);
    "/"  => QUEX_TKN_OP_DIV(LexemeNull);
    ...

is provided more concisely as

.. code-block:: cpp

    brief (N) OP_ {
        "=" ASSIGNMENT; "+" PLUS; "-" MINUS; "*" MULT; "/" DIV;
    }

A precise definition of the ``brief`` subsection is given below.

.. describe:: brief ['(' flags ')'] [brief-prefix] '{' list of(re identifier ';') '}'
    
   Definition of a list of pattern-action pairs by a list of pairs of regular
   expressions ``re`` and  brief token identifiers. The related token identifier
   is contructed by the concatenation of the token id prefix, the *brief prefix*,
   and the brief token identifier. That is, with a given token id prefix ``QUEX_TKN_``,
   the following ``brief`` subsection

   .. code-block:: cpp

      brief IDENTIFIER_ { "something"  SOME; }

   is equivalent to a line
    
      "something" => QUEX_TKN_IDENTIFIER_SOME;

   The flags in optional brackets, namely ``L``, ``N``, or ``ì`` are 
   explained below.

   .. describe:: L

      lets the ``Lexeme`` be passed to each token constructor. That is,
      a pattern-action pair ``[a-z]+ => QUEX_TKN_WORD(Lexeme);`` can be 
      expressed as

      .. code-block:: cpp
       
         brief (L) { [a-z]+   WORD; }

   .. describe:: N

      lets the ``LexemeNull`` be passed to each token constructor. The
      expression ``"hello"|"bonjour" => QUEX_TKN_GREETING(Lexeme);`` can be 

      expressed as

       .. code-block:: cpp

         brief (L) { "hello"|"bonjour"  GREETING; }

   .. describe:: i

      defines token identifies implicitly, such that they do not need to
      be mentioned in the ``token`` definition section.


   The *brief prefix* may optionally be used to define a string to be pasted
   at front of the token identifier, such as in 

   .. code-block:: cpp

         brief TYPE_ { int INT; float FLOAT; }

   is equivalent to 

       .. code-block:: cpp

          "int"   => QUEX_TKN_TYPE_INT;
          "float" => QUEX_TKN_TYPE_FLOAT;

The convenience of ``brief`` sections becomes obvious when many simple patterns
need to be defined.  When regular expressions are plain strings and the related
token-id can be designated accordingly, the even more convenient ``keyewords``
section may be used.  For example, the bank of patterns for some keywords as
show below

.. code-block:: cpp

   "for"      => QUEX_TKN_KEYWORD_FOR(LexemeNull);
   "while"    => QUEX_TKN_KEYWORD_WHILE(LexemeNull);
   "until"    => QUEX_TKN_KEYWORD_UNTIL(LexemeNull);
   "break"    => QUEX_TKN_KEYWORD_BREAK(LexemeNull);
   "continue" => QUEX_TKN_KEYWORD_BREAK(LexemeNull);

is equivalent to 

.. code-block:: cpp

   keywords (uN) KEYWORD_ { 
      "for"; "while"; "until"; "break"; "continue"; 
   }

The precise definition of the ``keywords`` section follows.

.. describe:: keywords ['(' flags ')'] [brief-prefix] '{' list of (identifier ';') '}'

   Definition of a list of pattern-action pairs solely by a list of semi-colon
   separated keywords.  The regular expression for a keyword is taken as the
   last element of the token identifier name. For example,::
   
      keywords { word; } 

   is equivalent to

   .. code-block:: cpp

      word => QUEX_TKN_word;

   The optional flags ``u``, ``l``, ``L``, ``N``, and ``ì`` modify the token
   sending as follows.

   .. describe:: u

      lets the according token identifier be specified in uppercase letters
      of the original. That is, a keyword `key` is then reported as `QUEX_TKN_KEY`.

   .. describe:: l

      lets the according token identifier by specified in lowercase of the
      original. That is, a keyword `Key` is then reported as `QUEX_TKN_key`.

   .. describe:: L

      lets the `Lexeme` be passed to the token's constructor. That is,
      the according pattern-action pair is

       .. code-block:: cpp

          key => QUEX_TKN_key(Lexeme);

   .. describe:: N

      lets the `LexemeNull` be passed to the token's constructor. That is,
      the according pattern-action pair is

       .. code-block:: cpp

          key => QUEX_TKN_key(LexemeNull);

   .. describe:: i

      defines token identifies implicitly, such that they do not need to
      be mentioned in the ``token`` definition section.

   The optional *brief prefix* works in exact the same way as in ``brief``.


Brief Command: Mode Transition
------------------------------

The second essential reaction to pattern matches are mode transitions, i.e.
changes in the way that the input stream is interpreted. The brief commands to
achieve this are ``GOTO`` and ``GOSUB``. The former plainly initiates a
transition. The latter stores the current mode on the *mode stack* before the
transition happens. The counter part to the ``GOSUB`` command is the ``RETURN``
command which transits to the mode from where the last ``GOSUB`` happened. This
corresponds to the elementary implementations of a function call/return
mechanism [#f4]_.

``GOTO`` and ``GOSUB`` take at least one argument, namely the target mode.  The
following implements the transition to and from a ``STRING`` interpretation
mode via ``GOTO`` as a reaction to a ``"``.::

   mode NORMAL { "\"" => GOTO(STRING); }
   mode STRING { "\"" => GOTO(NORMAL); }

In the example above, ``STRING`` needs to know the mode to which it needs to
return.  With ``GOSUB`` and ``RETURN`` the same behavior may be implemented as
follows.::

   mode NORMAL { "\"" => GOSUB(STRING); }
   mode STRING { "\"" => RETURN(); }

The advantage is that ``STRING`` may be entered also from other modes and
returns automatically to the calling mode without actually knowing it.

``GOTO``, ``GOSUB`` and ``RETURN`` may actually also *send* tokens alongside in
terms of a comma separated argument list. The first argument is the token
identifier. The remaining arguments are those passed to the token constructor.
For example, to send ``QUEX_TKN_KEY`` while setting the ``LexemeNull`` alongside
the mode transition, the code looks like::

    "\"" => GOTO(STRING, QUEX_TKN_KEY, LexemeNull);
    "\"" => GOSUB(STRING, QUEX_TKN_KEY, LexemeNull);
    "\"" => RETURN(QUEX_TKN_KEY, LexemeNull);

Source Code Reactions
---------------------

When token sending and mode transitions are not enough to specify a lexer's
behavior, reactions to pattern matches can be given in source code.

.. code-block:: cpp

   mode MINE {
     ...
         "while"  { 
             /* This is some code to send a token manually. */
             self_send(QUEX_TKN_KEYWORD_WHILE); 
         }
     ...
   }

   .. warning::  If the the identifier ``Lexeme`` is not specified inside a code
                 fragment, then quex does not necessarily set the terminating zero.
                 Alternatively the terminating zero may be set manually, i.e.
                
                    .. code-block:: cpp 
                   
                       *LexemeEnd = (QUEX_TYPE_LEXATOM)0;

                 or one might rely on the borders ``LexemeBegin`` and
                 ``LexemeEnd``, or on ``LexemeBegin`` and ``LexemeL`` for
                 further processing. Note, that despite its being well
                 established common practice, the terminating zero approach is
                 almost never the fastest and most efficient approach for
                 string handling!  Quex respects the tradition but leaves the
                 door open for intelligent other solutions.

Now back to the simpler form where token sending is specified by token
identifiers with the ``=>`` operator.  Adding brackets and arguments to the
token identifier configures a token constructor call.  This may happen in the
following way.

.. code-block:: cpp

   mode MINE {
     ...
     [0-9]+  => QUEX_TKN_KEYWORD_NUMBER(number=(size_t)atoi((char*)Lexeme), text=4711);
     [a-z]+  => QUEX_TKN_KEYWORD_WORD(text=Lexeme);
     ...
   }

The list of arguments contains assignments such as ``number = atoi(Lexeme)``.
The assigned attributes are the members of the token class which are set. In
the above example the lexeme's numerical interpretation is assigned to the
member variable ``number`` inside the token, and the Lexeme itself is assigned
directly to the ``text`` member variable. More than one of those assignments may
occur. 

.. _fig-lexeme-variables:

.. figure:: ../../figures/lexeme-variables.*

   Lexeme description variables.

Figure :ref:`Lexeme variables <fig-lexeme-variables>` shows the variables [#f1]_
which are available to access the matched lexeme. However, they are only available,
if Quex detects their names in the source code. If they are subject to some
type of referencing, such as macro expansion, Quex does not detect them for 
the according handler and does not provide it as argument. In detail those
variables are:

Instead of relying on a named constant definition for a token-id, quex can
directly use character codes as token-ids. This comes handy when used
in conjunction with the parser generators like bison or yacc. The syntax
is simply the character written in single quotes. Quex uses UTF-8 as input
coding for the source files. Characters with codes beyond ASCII ranges can 
be specified in the same manner, if your editor is setup in UTF-8 mode. The
following shows an example:

.. code-block:: cpp

    "="          => '=';
    "+"          => '+';
    "-"          => '-';
    ε            => 'ε';
    ∞|infinity   => '∞';

As the last line points out, this type of token-id specification is not
restricted to patterns of length one--they can be any other pattern.  The
character code of the token-id can also be specified numerically. Numeric
specifications of token ids can be done in decimal (without any prefix), 
hexadecimal with a '0x' prefix, octal with a '0o' prefix, or binary with a '0b'
prefix. This is shown in the following example:

.. code-block:: cpp

    Z      => 27;
    honey  => 0x1000;             // decimal: 4096
    butter => 0o456;              // decimal: 302 hex: 12E
    bread  => 0b1000011010100101; // decimal: 34469 hex: 86A5

Finally, the token-id can be specified via the name of a character from the
unicode character by using 'UC' plus white space as a prefix. The unicode
character name must have the spaces inside replaced with underscores. An
example is shown here:

.. code-block:: cpp

.. code-block:: cpp

    "="          => '=';
    "+"          => '+';
    "-"          => '-';
    ε            => 'ε';
    ∞|infinity   => '∞';
    X         => UC LATIN_CAPITAL_LETTER_X;
    \U010455  => UC SHAVIAN_LETTER_MEASURE;
    \x23      => UC NUMBER_SIGN;

.. warning::

   The token is not initialized upon sending! In particular, this means, that
   elements of the token which are not explicitly set during the sending are
   left as they are. Tokens are considered as 'ships' that are constructed
   before the analysis and destructed after the analysis. They ship token
   information from the lexer to the user (parser). But, the construction
   process is not supposed to slow down the lexical analysis.
   
   When a token is 'sent' only the content that is explicitly set is changed,
   old content remains as is.  If a token carries a ``.text`` and a ``.number``
   member, but during sending only ``.text`` is set, then ``.number`` contains
   the value which it has been assigned the last time ``.number`` has used.

The token id accomplishes two functions: It identifies the detected lexeme as
belonging to a certain category and it tells what content (object members) of
the token are relevant for further analysis. There must be an understanding of
what elements of a token may to be considered upon the reception of a token
with a given token id. This information may be coded into the name of the token
id, for example::

        token {
            N_NUMBER;   // Prefix 'N_' for 'token.number' being used.
            T_VARIABLE; // Prefix 'T_' for 'token.text' being used.
            T_KEYWORD;
            S_MINUS;    // Prefix 'S_' for a signal where no member is used.
            S_PLUS;
        }

Then, whenever a token id is used in the program text, it becomes obvious
from the name what members may be safely accessed or what members need to 
be assigned.

'brief' and `keywords`
--------------------------------

Analyzis Continuation
---------------------

If the token policy ``users_token`` is applied the analyzer returns after each
sending of a token. When the token policy ``queue`` is used the analyzer
continues its analysis until it hits the safety border in the queue. An
exception to this is the reaction to the end of file incidence, i.e.
``on_end_of_stream`` or ``<<EOF>>``. By default, the analyzer returns. This is
to prevent sending tokens after the ``TERMINATION`` token.  Without an action
defined for 'end of stream' or 'failure', the analyzer returns a
``TERMINATION`` token, by default.

.. note::

   When using the token policies ``queue`` while the asserts are active, the
   engine **might** throw an exception if the user tries to send a token after
   a ``TERMINATION`` token.  There is a scenario where it cannot detect it: if a
   ``TERMINATION`` is sent, then the queue is cleared, and then new tokens are
   sent. Then the engine has no reference to the last sent token. At the moment
   of token sending it cannot tell whether the last token was a ``TERMINATION``
   token or not.
   
   There are no worries when including other files. The include stack handler
   re-initializes the token queues as soon as the engine returns from
   an included file.

   The behavior is there to help the user, not to bother him. It is to 
   prevent subtle errors where the token queue contains tokens beyond the
   terminating token that signified the end of a file.


Preparing a Token Object
------------------------

Sometimes, it might be necessary to perform some more complicated operations
on a token object, before it can be sent. In this case, on must refer to the
current token pointer. This can be achieved by accessing the current token
directly using the 'write token pointer' as in

   .. code-block:: cpp

        (many)+[letters] {
            self_write_token_p()->number = 4711;
            self_send(QUEX_TKN_SOMETHING);
        }

This approach is safe to work with token policy queue and single. Actions that
are applied on every token, may be accomplished in the ``on_match`` handler which
is executed before the pattern action, e.g. when using a customized token class
that stores end values of the column counters, then

   .. code-block:: cpp
      
       on_match {
            self_write_token_p()->my_end_column_n = self.column_number_at_end();
       }

does the job of 'stamping' the value in each and every token that is going to
be sent.
    

.. rubric:: Footnotes

.. [#f1] They are actually defined as C-preprocessor macros and they are only
         active arround the generated code segments. If they are not used, no
         computation time is consumed.

.. [#f2] For performance reasons, the token objects are not initialized before
         content is written to to them. Thus, if only the token-id is written
         to them the rest of the content inherited from previous usage.

.. [#f3] In later chapters it is discussed how token classes can be customized.
         The ``text`` member can only be set during token sending, if the token
         class provides the ``take_text`` function.

.. [#f4] The commands ``GOTO``, ``GOSUB``, and ``RETURN`` were actually 
         designated due to the author's childhood memories of *Atari Basic* 
         :cite:`Albrecht1985atari`.
