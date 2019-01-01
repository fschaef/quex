Source Code Reactions
---------------------

When brief commands for token sending and mode transitions are not enough to
specify a lexer's behavior, reactions to pattern matches can be given in curly
brackets ``{`` ...  ``}`` as source code. As with brief commands, the implicit
variables ``Lexeme``, ``LexemeBegin``, ``LexemeEnd``, and ``LexemeL`` as shown
in ref:`fig_lexeme_variables` are available. Second, the lexical analyzer
object is available via the variable ``self``. Code is explained for C and C++.
The member functions for token sending in C++ are:

.. code-block:: cpp

    void send(QUEX_TYPE_TOKEN_ID Id);
    void send_n(QUEX_TYPE_TOKEN_ID Id, 
                size_t             RepetitionN);
    bool send_text(QUEX_TYPE_TOKEN_ID Id, 
                   QUEX_TYPE_LEXATOM* BeginP, 
                   QUEX_TYPE_LEXATOM* EndP);
    bool send_string(QUEX_TYPE_TOKEN_ID Id, 
                     QUEX_TYPE_LEXATOM* ZeroTerminatedString);

In C, member functions are function pointers where the object is passed as
first argument.
 
.. code-block:: cpp

    void (*send)(QUEX_TYPE_ANALYZER* me, 
                 QUEX_TYPE_TOKEN_ID Id);
    void (*send_n)(QUEX_TYPE_ANALYZER* me, 
                   QUEX_TYPE_TOKEN_ID  Id, 
                   size_t              RepetitionN);
    bool (*send_text)(QUEX_TYPE_ANALYZER* me, 
                      QUEX_TYPE_TOKEN_ID Id, 
                      QUEX_TYPE_LEXATOM* BeginP, 
                      QUEX_TYPE_LEXATOM* EndP);
    bool (*send_string)(QUEX_TYPE_ANALYZER* me, 
                        QUEX_TYPE_TOKEN_ID Id, 
                        QUEX_TYPE_LEXATOM* ZeroTerminatedString);

Accordingly, a token with the current lexeme as ``text`` content and the
token id ``QUEX_TKN_SOMETHING`` is sent in C++ by

.. code-block:: cpp

    self.send(QUEX_TKN_SOMETHING, Lexeme);

and in C by

.. code-block:: cpp

    self.send(&self, QUEX_TKN_SOMETHING, Lexeme);

.. warning::  

   If the the identifier ``Lexeme`` is not specified inside a code fragment,
   then quex does not necessarily set the terminating zero.  That despite
   its being well established common practice, the terminating zero approach is
   almost never the most efficient approach for string handling!

Tokens can be prepared before actually be sent. Safe access to the next token
to-be-sent out is possible via the member function ``token_p()`` provides safe
access to the next token to-be-sent, i.e.  in C++

.. code-block:: cpp
    
   self.token_p()->number = 4711;
   self.send(QUEX_TKN_INTEGER);

sets the member ``number`` in the to-be-sent token to 4711. The same is 
accomplished in C by

.. code-block:: cpp
    
   self.token_p(&self)->number = 4711;
   self.send(&self, QUEX_TKN_INTEGER);

Once, the token is prepared, a call to a ``send`` function puts the token into
the internal token queue. Mode transitions are controlled via the member
functions

.. code-block:: cpp

    const QUEX_NAME_Mode_*  mode();

    void                    enter_mode(const Mode* TargetModeP);
    void                    push_mode(Mode* TargetModeP);
    void                    pop_mode();
    void                    pop_drop_mode();

In C, the according function pointers take the analyzer object as first
argument.  The current mode is delivered by ``mode()``.  A transition into a
mode is triggered by ``enter_mode(TargetModeP)``, where ``TargetModeP`` is a
pointer to the desired target mode.  This corresponds to the ``GOTO`` command,
as mentioned before. ``GOSUB`` and ``RETURN`` is implemented via the member
functions ``push_mode(TargetModeP)`` and ``pop_mode()``.  Inside the source code
sections, all mode pointers are available via their mode name, i.e.  ``STRING``
would be a pointer to the ``STRING`` mode. In C++ a transition to this mode is
triggered by

.. code-block:: cpp

   self.enter_mode(STRING);

There are two special commands for source code sections:

.. describe:: FLUSH

   terminates the source code section and stops the filling of the token
   queue until it has been emptied completely.
   

.. describe:: CONTINUE

   terminates the source code section, but does not necesarrily return
   from the analyzer function.

Both commands ensure that the ``on_after_match`` handler is executed, if
present. The top-level sections ``header``, ``body``, ``constructor``, etc.
(section :ref:`sec_top_level`) enable the management of customized member
variables of the lexer. Once properly setup, they can equally be references as
members of ``self``.

.. note::

   A token id signalizes a detected pattern and it tells *what content*
   (object members) of the token are relevant for further analysis. 
   It may make sense to indicate the relevant content by brief markes 
   in the token id's name, such as ``N_`` for member ``number`` and ``T_``
   for member ``text``.

   token {
       N_NUMBER;   // Prefix 'N_' for 'token.number' being used.
       T_VARIABLE; // Prefix 'T_' for 'token.text' being used.
       T_KEYWORD;
       MINUS;    
       PLUS;
   }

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

