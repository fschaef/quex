..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

Source Code Reactions
---------------------

When brief commands for token sending and mode transitions are not enough to
specify a lexer's behavior, reactions to pattern matches can be given in curly
brackets ``{`` ...  ``}`` as source code. As with brief commands, the implicit
variables ``Lexeme``, ``LexemeBegin``, ``LexemeEnd``, and ``LexemeL`` as shown
in ref:`fig_lexeme_variables` are available. The lexer object is available via
the variable ``self``. The member functions for token sending in C++ are:

.. code-block:: cpp

    void send(QUEX_TYPE_TOKEN_ID Id);
    void send_n(QUEX_TYPE_TOKEN_ID Id, 
                size_t             RepetitionN);
    bool send_text(QUEX_TYPE_TOKEN_ID Id, 
                   QUEX_TYPE_LEXATOM* BeginP, 
                   QUEX_TYPE_LEXATOM* EndP);
    bool send_string(QUEX_TYPE_TOKEN_ID Id, 
                     QUEX_TYPE_LEXATOM* ZeroTerminatedString);

In C, member functions are function pointers where a pointer to the lexer
object is passed as first argument.
 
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
   then Quex does not necessarily set the terminating zero [#f1]_. Thus, when
   referring to ``Lexeme`` by means of some non-obvious macro expansion, the
   produced code may actually not compile.


.. note:: Reflections on Zero-Terminated Strings
  
   According to :cite:`Spolsky2004BackToBasics` it dates back to the PDP-7
   micro, where there was a string type ``ASCIZ`` for zero-terminated ASCII
   string. Possitive points about zero termination are:

   * Only one extra character is used to determine length.
   
   * No extra string type is required--just the pointer to character.

   * A single CPU register is enough to iterate over a string. Instead of
     comparing the iterating pointer against a limit, the character holding 
     register is compared against zero.

   Those arguments, are partly anachronistic and partly carry counter
   arguments with them. The advantage of length or end-pointer terminated
   strings are:

   * A length-terminated string can refer to immutable storage. When referring
     to parts of other strings, this might not only be faster but also use
     less memory.

   * The length can be determined without iterating over the string.

   * An accidentally left out, or overwritten, terminating zero does not
     cause an unbounded iteration.

   * Extra checking might be required if incoming strings contain early
     terminating zeros.

   * Comparisons on equality might happen quicker if lengths can be
     compared beforehand.

   * A string type provides some type safety.

   Depending on a particular application, the decision of zero-termination
   or length termination can have a significant impact on the overall
   performance.

Tokens can be prepared before actually being sent. Safe access to the next token
to-be-sent is given via the member function ``token_p()``, i.e. in C++

.. code-block:: cpp
    
   self.token_p()->number = 4711;
   self.send(QUEX_TKN_INTEGER);

sets the member ``number`` in the token to-be-sent token to 4711. The same is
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

   A token id signalizes a detected pattern and it tells *what content* (object
   members) of the token object is relevant for further analysis.  Providing
   some hint about the relevant content may make the further code more
   transparent. Assume, for example that ``N_`` marks the setting of ``number``
   and ``T_`` the setting of ``text``.

   .. code-block:: cpp

      token { N_PIN; T_VARIABLE; T_KEYWORD; MINUS; PLUS; }

   Then, the code that receives tokens may look like

   .. code-block:: cpp

      switch( token->id ) {
          case QUEX_TKN_T_VARIABLE:
               symbol_db.enter(token->text, value); break;
          ...
          case QUEX_TKN_N_PIN: // obvious error: 'N' and 'text'
               check_pin(current_user, token->text); break;
          ...
      }

   The passage reading ``text`` is quickly determined as propper, since the
   ``T`` indicated that ``text`` is available. Now, when the pin is checked,
   the a misuse of ``text`` becomes obvious. With the above convention, it is
   not set when token is sent with the ``N`` marker. It may be unset or set
   with nonsense values.

