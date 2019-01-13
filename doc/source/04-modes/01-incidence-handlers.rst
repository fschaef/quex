Event Handlers
==============

The process of lexical analysis is subject to events that occur inside lexical
analyzer and the input stream. From a more general perspective, even pattern
matches, as discussed in earlier sections are only a type of event.  In this
section, event handling is discussed beyond the plain  pattern matching. Event
handlers are defined inside mode definitions and follow the scheme ``on_`` +
event name.  For example, the event handler for buffer overflow is specified as

.. code-block:: cpp

    mode EXAMPLE {
        ... 
        on_buffer_overflow /* Arguments are implicit */ {
            /* user code */ 
        }
    }

The following subsections group the explanations of event handlers by subject.
Arguments to event handler are passed *implicitly*, in the same way as ``Lexeme``
is passed to match actions.  All arguments are passed implicitly with a
specific *name* and *type*. They are explained alongside their event handlers
as follows. 

.. function:: on_event: (This, That)

means, that the event handler ``on_event`` receives two implicit arguments,
namely ``This`` and ``That``. The types of all implicitly passed arguments are
listed in the enumeration below. 

.. variable:: QUEX_TYPE_ANALYZER self

   Reference to the lexer object.

.. variable:: QUEX_NAME(Mode)*   FromModeP, ToModeP

   Pointers to the mode that is exited and to what mode is entered.

.. variable:: QUEX_TYPE_LEXATOM* Lexeme

   Pointer to a zero-terminated string that carries the matching lexeme. 

.. variable:: size_t             LexemeL

   Length of the matching lexeme.

.. variable:: QUEX_TYPE_LEXATOM* LexemeBegin

   Pointer to the begin of the lexeme which is not necessarily zero-terminated.

.. variable:: QUEX_TYPE_LEXATOM* LexemeEnd

   Pointer to the first lexatom after the last lexatom in the lexeme.

The default behavior of any unspecified handler is to *do nothing*, or to
*raise an error flag* if analysis must be assumed to be flawed beyond any
repair. Then, it sends the token ``TERMINATION`` and immediately exits the
analysis state machine. The token receiver can check the lexer's member
``.error_code`` against ``E_Error_None`` in order to determine whether to stop
the token reception.

.. note::

   Setting and releasing error code is an essential part in event handling.
   While the detailed API is explained later, it may be useful to know here
   that the member functions to access the lexer's error core are:
   ``error_code_clear()``, ``error_code_is_void()``, ``error_code_set_void()``,
   and ``error_code_set_if_first(E_Error)``. The lexer in C
   implements them as function pointers where the first argument needs to
   be a pointer to the lexer itself.
    

Pattern Matching Adornments
^^^^^^^^^^^^^^^^^^^^^^^^^^^

Whenever a pattern matches on a lexeme in the input stream, the following sequence
of actions is performed.

  #. Count line and column number, if required.

  #. Call indentation handler, if *off-side rule* is enabled.

  #. Storage of last character, if required for 'begin of line' pre-context.

  #. Storage of the terminating zero, if the ``Lexeme`` is required as a 
     zero-terminated string.

  #. ``on_match`` event handler.

  #. pattern-match action

  #. ``on_after_match`` event handler.

With the handlers ``on_match`` and ``on_after_match`` it is possible to 
define actions which are to be performed at any match without writing it
in every pattern action.

.. function:: on_match: (Lexeme, LexemeBegin, LexemeEnd, LexemeL)

    Is executed on every match *before* the pattern's action is executed.  

.. function:: on_after_match: (Lexeme, LexemeBegin, LexemeEnd, LexemeL)

    Is executed on every match *after* the pattern's action is executed.  

To make sure that the ``on_after_match`` handler is always executed, it is
essential that the ``return`` statement is never used in any pattern action
directly.  Immediate return can be triggered with the ``FLUSH`` command. For an
immediate continuation of analysis, ``CONTINUE`` must be used. 

.. note::

   The ``on_failure`` handler, or the ``<<FAIL>>`` pattern handle actually
   'mismatches'.  Consequently, the ``on_match`` and ``on_after_match`` are not
   executed in that case.


Mode Transitions
^^^^^^^^^^^^^^^^

Upon a mode transition, the event handlers ``on_entry`` and ``on_exit`` are
executed. 

.. function:: on_entry: (self, FromModeP)

   Handles the event of entering the current mode. The ``FromMode``
   determines the mode from where this mode is entered.

.. function:: on_exit: (self, ToModeP)

   Handles the event of exeting the current mode. The ``ToMode``
   determines the mode from where this mode is entered.

``on_exit`` is called before the mode transition is accomplished. ``on_entry``
is called when the new mode has been set. Tokens may be sent from inside the
entry/exit handlers. However, the lexical analyzer cannot ``FLUSH`` or
``CONTINUE`` immediately as it can upon pattern match. Tokens which are sent
from inside these handlers are stacked in the token queue. 

Buffer Handling
^^^^^^^^^^^^^^^

.. function:: on_buffer_overflow: (self, LexemeBegin, LexemeEnd, BufferSize, BufferBegin, BufferEnd)

   When new content is about to be loaded into the lexer's buffer, there must
   be enough free space. If there is not enough, it is tried to move content
   towards the beginning.  If this fails, because the current lexeme spans the
   complete buffer, the event ``on_buffer_overflow`` is triggered.  The
   corresponding default handler tries to extend the current buffer, or copy it
   to a different location. 

   .. note::
   
       The default on-buffer-overlow strategy for extending is the following.
       It starts with the attempt to allocate memory of a target size `s` as
       the double of the current size. If that fails a new size `s` is tried
       which is the average between the current size and the previous size `s`.
       This procedure is repeated until the allocation succeeds or `s` becomes
       equal to the current size *+ 2 x B + F* where ``B`` is the number of
       border lexatoms on each border (usually 1), and ``F`` is the required
       fallback region' size.
   
   .. note::

       In any case, if the overflow handler does not end with a buffer that
       contains free space, the error ``E_Error_Buffer_Overflow_LexemeTooLong``
       is set.

   A customized ``on_buffer_overlow`` handler becomes mandatory, when the user
   applies his own buffer memory management.  In embedded systems where dynamic
   allocation is forbidden, a user defined handler might be required. Then, 
   error code might be sufficient and an empty handler might do.

   .. block:: cpp

      on_buffer_overflow {
          // Empty handler:
          // => re-allocation is prevented.
          // => after overflow, still free space == 0.
          // => 'E_Error_Buffer_Overflow_LexemeTooLong'.                      
      }

   Inside the handler, the current buffer is available via ``self.buffer``. In
   particular the following two functions assign new memory or to extend it.

   .. function:: bool QUEX_NAME(Buffer_nested_extend)(QUEX_NAME(Buffer)*  me, 
                                                      ptrdiff_t           SizeAdd)

      Attempts to allocate new memory for the buffer and migrates the 
      current buffer content to the new memory. Returns ``false`` if and only
      if that attempt fails.

   .. function:: bool QUEX_NAME(Buffer_nested_migrate)(QUEX_NAME(Buffer)*  me,
                                QUEX_TYPE_LEXATOM*  memory,
                                const size_t        MemoryLexatomN,
                                E_Ownership         Ownership) 

      Migrates the current buffer's content to the specified memory chunk.
      Returns ``false`` if and only if that attempt fails.

    Operations on the buffer's setup are very sensitive.  Besides the two
    mentioned functions, it is advised not to tamper with the current buffer.
    The two functions operate on the ``root`` of nested buffers. This accounts
    for the fact that a buffer may be potentially nested into an *including*
    buffer due to an include operation. When applied to a nested buffer, the
    extension and migration concerns the root nesting buffer.

.. function:: on_buffer_before_change: (self, BufferBegin, BufferEnd)

   For performance reasons, it is conceivable, that users relate to buffer
   content via pointers, instead of copying lexemes to other places. For 
   these scenarios, the handler ``on_buffer_before_change`` offers the
   possibility to copy referred content away before the buffer's content
   changes and the references become invalid.
   
Failures and End of Stream
^^^^^^^^^^^^^^^^^^^^^^^^^^

Whenever it is impossible to match at a given position, whenever a lexatom
appears that is unknown to the current encoding, and whenever the input stream
terminates, then the lexer is in a state where it cannot proceed. To handle
these cases, the following incidence handlers may be provided.

.. data:: on_end_of_stream

   Incidence handler for the case that the end of file, or end of stream is reached.
   By means of this handler the termination of lexical analysis, or the return
   to an including file can be handled. This is equivalent to the ``<<EOF>>`` 
   pattern.

.. data:: on_failure (raises: ``E_Error_OnFailure``)

   This handler is executed when for the given starting position in the stream
   none of the specified patterns in a mode matches.  This is equivalent to the
   ``<<FAIL>>`` pattern in the 'lex' family of lexical analyzer generators.
   ``on_failure``, though, eats one character. The lexical analyzer may retry
   matching from what follows.

``on_failure`` catches unexpected lexemes--lexemes where there is no
foresought pattern. This may be due to a syntax error in the data stream, or
due to an incomplete mode definition. In the first case, failure handling
helps the user to reflect on what it feeds into the interpreter. In the
second case, it helps the developer of the interpreter to debug its
specification. Anywaz, it is always a good idea to implement this handler.

The ``on_match`` and ``on_after_match`` handlers are *not* executed before and
after the ``on_failure``. ``on_failure`` signals that nothing matched which
contradicts the condition under which the two handlers operate.

The event of match failure raises the error flag ``E_Error_OnFailure``, if
this is not desired, it must be reset explicitly, i.e.

.. code-block:: cpp

   on_failure { 
       self.error_code_clear_this(E_Error_OnFailure); 
       self.send_string(QUEX_TKN_ERROR, Lexeme); 
   }

in C++, or accordingly in C

.. code-block:: cpp

   on_failure { 
       self.error_code_clear_this(&self, E_Error_OnFailure); 
       self.send_string(&self, QUEX_TKN_ERROR, Lexeme); 
   }

It is not admissble to specify patterns which accept nothing.  Actions, such
as mode changes on the event of 'nothing has matched' can be implemented
by ``on_failure`` and ``undo()`` as

.. code-block:: cpp

  on_failure { 
      self.error_code_clear_this(E_Error_OnFailure); 
      self.undo(); 
      self.enter_mode(NEW_MODE); 
  }

With ``undo()`` the ``NEW_MODE`` gets a chance to swallow what the current
mode was not able to swallow. Care has to be taken, though, that at some
point the current position is continued and the lexer does not iterate in
infinite ``on_failure``, ``undo()``, mode transition cycles.

Alternatively, the ``on_failure`` handler may be used to react on lexemes which
are unknown at the point in time when the mode has been written. This may be
used to count strands of DNA, for example, which are not identified as a
sequence motif :cite:`TODO`. Also, the error flag must be cancelled, since
otherwise the lexer may break up analysis.

.. code-block:: cpp

    on_failure {
        self.error_code_clear_this(E_Error_OnFailure); 
        self.send_string(&self, QUEX_TKN_NO_MOTIF, Lexeme); 
        self.undo_n(LexemeL-1); // continue analysis at next nucleotide
    }

.. note::

    Singalizing an actual error by sending a ``FAILURE`` token instead of an
    error flag has a significant disadvantage.  An error flag immediately stops
    the reception loop. A ``FAILURE`` token is stacked in the token queue.  The
    momement when the token is popped from the queue might be so much delayed,
    that the circumstances of failure may no longer be apparent.

.. data:: on_load_failure

   Buffer loading failed for some unspecific reason. Under 'normal' conditions,
   this error must never occurr. However, it may occurr for example if a file
   is changed in the background, or someone inadvertedly tempered with the
   analyzers data structures, or if a defective low-level file system driver is
   used. The default behavior is to set an error flag, send ``TERMINATION`` and
   exit the analysis state machine.

.. data:: on_bad_lexatom

   Implicit Arguments: ``BadLexatom``

   ``BadLexatom`` contains the lexatom beyond what is admissible according to
   the specified character encoding. If an input converter is specified, then
   the error is triggered during conversion and depends on the specified input
   encoding. If no input converter is specified, the specified encoding of the
   engine itself determines whether a lexatom is admissible or not.  The
   default behavior is to set an error flag, send ``TERMINATION`` and exit the
   analysis state machine.

   The bad lexatom detection can be disabled by the command line options
   ``--no-bad-lexatom-detection`` or ``--nbld``.
   
The ``on_bad_lexatom`` has always precedence over ``on_failure``. That is, if
'--encoding ASCII' is specified as engine encoding and a value greater than 0x7F
appears, and encoding error is issued even if at the same time no pattern
matches. ``on_bad_lexatom`` also detects non-compliant buffer loads--a little
late, however. 


Skippers
^^^^^^^^

Lexers may be setup to skip range from an opening to a closing delimiter.
This comes handy, for example, to skip a C-style comment from ``/*``
to ``*/``. If it happens that the closing ``*/`` is missing, an 
event handler is called.

.. data:: on_skip_range_open

   This handler is called when a range skipper was started upon the 
   occurrence of an opening delimiter, but the closing delimiter never
   occurred. This may occurr with ``skip_range`` and ``skip_nested_range``.
   For a nested range skipper the ``Counter`` argument notifies additionally
   about the nesting level, i.e. the number of missing closing delimiters.


Indentation Based Scopes
^^^^^^^^^^^^^^^^^^^^^^^^
      
The default indentation handler already sends ``INDENT``, ``DEDENT`` and
``NODENT`` tokens as soon as it is activated by the mode tag
``<indentation:>``.  If the behavior needs to be controlled in more detail, the
following incidence handlers may be used. 

.. data:: on_indent: (Indentation)

   If an opening indentation incidence occurs. The ``Indentation`` tells about
   the level of indentation. Usually, it is enough to send an ``INDENT`` token.

.. data:: on_dedent: (First, Indentation)

   If an closing indentation incidence occurs. If a line closes
   multiple indentation blocks, the handler is called *multiple*
   times. The argument ``First`` tells whether the first level of 
   indentation is reached. Sending a ``DEDENT`` token, should be enough.

.. data:: on_n_dedent: (ClosedN, Indentation)

   If an closing indentation incidence occurs. If a line closes multiple
   indentation blocks, the handler is called only *once* with the number of
   closed domains. ``ClosedN`` tells about the number of levels that have been
   closed.

   The handler should send ``ClosedN`` of ``DEDENT`` tokens. If repeated
   tokens are enabled, ``send.self_n(QUEX_TKN_DEDENT, ClosedN)`` might be used to 
   communicate several closings in a single token.

.. data:: on_nodent: (Indentation)

   This handler is executed in case that the previous line had the same
   indentation as the current line.

.. data:: on_indentation_error: (``IndentationStackSize``, ``IndentationStack(I)``, 
                       ``IndentationUpper``, ``IndentationLower``, ``ClosedN``)

   Handler for the incidence that an indentation block was closed, but did not
   fit any open indentation domains. ``IndentationStackSize`` tells about
   the total size of the indentation stack. ``IndentationStack(I)`` delivers
   the indentation on level ``I``, ``IndentationUpper`` delivers the highest
   indentation and ``IndentationLower`` the lowest.

   Before this handler is called, the error flag
   'E_Error_Indentation_DedentNotOnIndentationBorder' is set.  If this is not
   desired, it must be deliberately reset. 

There is a general argument about spaces vs. tabulators in particular when
it comes to indentation based scopes (the *off-side rule*). It may be
in the interest of a language designer to forbid one or the other and define
it as ``bad``.  

.. data:: on_indentation_bad: (BadCharacter)

   This handler treats the event that a character occurred in the indentation
   which was specified as being *bad*. ``BadCharacter`` contains the
   inadmissible indentation character.

