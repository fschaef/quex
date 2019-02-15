..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

Event Handlers
==============

A mode is an association between events and the reaction which are caused by
them. Pattern matches, as discussed in earlier sections, are events related to
the input stream.  In this section, event handling is discussed beyond the
plain pattern matching.  Event handlers are defined inside mode definitions and
follow the scheme ``on_`` + *event name*.  For example, the event handler for
buffer overflow inside a mode ``EXAMPLE`` is specified as

.. code-block:: cpp

    mode EXAMPLE {
        on_buffer_overflow /* Arguments are implicit */ {
            /* user code */ 
        }
    }

The following subsections correspond to different aspects of events related to
the analysis process.  Arguments to event handler are passed *implicitly*, in
the same way as ``Lexeme`` is passed to match actions.  All arguments are
passed implicitly with a specific *name* and *type*. They are explained
alongside their event handlers as follows. 

.. function:: on_event: (This, That)

means, that the event handler ``on_event`` receives two implicit arguments,
namely ``This`` and ``That``. Lexeme-related variables are typed as mentioned
in :ref:`table_variables_implicit_lexemes`. Further implicit variables are 
shown in ref:`table_more_implicit_variables`.

.. _table_more_implicit_variables:

.. table:: Implicit variables and their type, if they occur.

   ==============    ===================  ======================================
   name              type                 meanining
   ==============    ===================  ======================================
   self              LEXER                lexical analyser
   FromModeP         pointer(MODE)        starting mode of transition
   ToModeP           pointer(MODE)        terminal mode of transition
   BufferSize        SIZE                 size of the current buffer
   BufferBegin       pointer(LEXATOM)     begin of current buffer
   BufferEnd         pointer(LEXATOM)     end of current buffer
   BadLexatom        LEXATOM              lexatom non-compliant to encoding
   ==============    ===================  ======================================

The default behavior of any unspecified handler is to *do nothing*, or to
*raise an error flag* if analysis must be assumed to be flawed beyond any
repair. Then, it sends the token ``TERMINATION`` and immediately exits the
analysis state machine. The token receiver can check the lexer's member
``.error_code`` against ``E_Error_None`` in order to determine whether to stop
the token reception. The event handlers an the error codes which are set
immediately upon the occurence of an event are listed in
:ref:`tab_events_and_error_codes`.

.. _tab_events_and_error_codes:

.. table:: Event handlers and implicitly set error codes.

    ==============================  ===========================================
     event handler                   error code 
    ==============================  ===========================================
     on_bad_lexatom                  ``E_Error_OnBadLexatom``     
     on_failure                      ``E_Error_OnFailure``       
     on_indentation_bad              ``E_Error_OnIndentationBad`` 
     on_indentation_misfit           ``E_Error_OnIndentationMisfit``
     on_load_failure                 ``E_Error_OnLoadFailure``    
     on_skip_range_open              ``E_Error_OnSkipRangeOpen``  
    ==============================  ===========================================

Setting and releasing an error code is an essential part in event handling.
Prefetching later explanations, two useful functions to operate on the current
error code are.

.. function:: error_code_set_if_first(ErrorCode)

   Sets the error code, if it is the first error code that appeared. A
   sequence of calls to this function leaves the error code with the
   error code of the first call and does not overwrite it with the 
   code of *aftereffects*. 

.. function:: error_code_clear_this(ErrorCode)

   Clears the current error code if it is equal to ``ErrorCode``. In 
   cooperation with ``error_code_set_if_first()`` it removes the
   error flag, if ``ÈrrorCode`` happens to be the first error being
   recorded.

For example, consider the handler ``on_failure``. If a previous error
``E_Error_Something`` is stored as error code, ``error_code_set_if_first()``
cannot not change it anymore upon match failure. In other words,
``.error_code`` carries the code of the current error event, if and only if the
current event is the root issue [#f1]_. Thus ``error_code_clear_this()``
applied on the current error code removes it, if and only if it is the root
issue. The consequent application of the two functions enables an error
reporting while maintaining the root issue.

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
   
       The default on-buffer-overflow strategy for extending is the following.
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

   A customized ``on_buffer_overflow`` handler becomes mandatory, when the user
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

   .. function:: bool QUEX_NAME(Buffer_nested_extend)(QUEX_NAME(Buffer)*  me, ptrdiff_t           SizeAdd)

      Attempts to allocate new memory for the buffer and migrates the 
      current buffer content to the new memory. Returns ``false`` if and only
      if that attempt fails.

   .. function:: bool QUEX_NAME(Buffer_nested_migrate)(QUEX_NAME(Buffer)*  me, QUEX_TYPE_LEXATOM*  memory, const size_t        MemoryLexatomN, E_Ownership         Ownership) 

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

.. function:: on_end_of_stream

   Incidence handler for the case that the end of file, or end of stream is reached.
   By means of this handler the termination of lexical analysis, or the return
   to an including file can be handled. This is equivalent to the ``<<EOF>>`` 
   pattern.

.. function:: on_failure i

   *raises:* ``E_Error_OnFailure``

   This handler is executed when for the given starting position in the stream
   none of the specified patterns in a mode matches.  This is equivalent to the
   ``<<FAIL>>`` pattern in the 'lex' family of lexical analyzer generators.
   ``on_failure``, though, eats one character. The lexical analyzer may retry
   matching from what follows.

``on_failure`` catches unexpected lexemes where there is no foresought pattern.
This may be due to a syntax error in the data stream, or due to an incomplete
mode definition. In the first case, failure handling helps the user to reflect
on what it feeds into the interpreter. In the second case, it helps the
developer of the interpreter to debug its specification. Anyway, it is always a
good idea to implement this handler.

The ``on_match`` and ``on_after_match`` handlers are *not* executed before and
after the ``on_failure``. ``on_failure`` signals that nothing matched which
contradicts the condition under which the two handlers operate. In case,
that ``on_failure`` is deliberately designed to catch exceptions, it may
make sense to remove the ``E_Error_OnFailure`` flag, i.e.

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

It is not admissible to specify patterns which accept nothing.  However,
actions such a *mode change on the event that nothing matched* can be
implemented by ``on_failure`` and ``undo()`` as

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

Also, the ``on_failure`` handler may be used to react on lexemes which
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

.. function:: on_load_failure

   *raises:* ``E_Error_OnLoadFailure``

   Buffer loading failed for some unspecific reason. Under normal conditions,
   this error must never occurr. However, it may occurr for example if a file
   has changed in the background, someone inadvertedly tempered with the
   analyzers data structures, or if a defective low-level file system driver is
   used. The default behavior is to set an error flag, send ``TERMINATION`` and
   exit the analysis state machine.

.. function:: on_bad_lexatom(BadLexatom)

   *raises:* ``E_Error_OnBadLexatom``

   This handler is called upon the occurence of a character which is not present
   in the engine's encoding, or if a converter is used the occurence of a
   conversion error. Only in the former case ``BadLexatom`` carries the value
   that has no correspondance in the engine's encoding. In the latter case,
   the value is hidden inside the converters.

   The default behavior is to set an error flag, send ``TERMINATION`` and exit
   the analysis state machine.  The bad lexatom detection can be disabled by
   the command line options ``--no-bad-lexatom-detection`` or ``--nbld``.
   
The handler ``on_bad_lexatom`` has always precedence over ``on_failure``. That
is, if ``--encoding ASCII`` is specified as engine encoding and a value greater
than 0x7F appears, an encoding error is issued even if at the same time no
pattern matches. ``on_bad_lexatom`` may also detects buffer loads that contain
the border sentinel.

Skippers
^^^^^^^^

Lexers may be setup to skip range from an opening to a closing delimiter.  This
comes handy, for example, to skip a C-style comment from ``/*`` to ``*/``. If
it happens that the closing ``*/`` is missing, an event handler is called.

.. function:: on_skip_range_open

   *raises:* ``E_Error_OnSkipRangeOpen``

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

.. function:: on_indent: (Indentation)

   If an opening indentation incidence occurs. The ``Indentation`` tells about
   the level of indentation. Usually, it is enough to send an ``INDENT`` token.

.. function:: on_dedent: (First, Indentation)

   If an closing indentation incidence occurs. If a line closes
   multiple indentation blocks, the handler is called *multiple*
   times. The argument ``First`` tells whether the first level of 
   indentation is reached. Sending a ``DEDENT`` token, should be enough.

.. function:: on_n_dedent: (ClosedN, Indentation)

   If an closing indentation incidence occurs. If a line closes multiple
   indentation blocks, the handler is called only *once* with the number of
   closed domains. ``ClosedN`` tells about the number of levels that have been
   closed.

   The handler should send ``ClosedN`` of ``DEDENT`` tokens. If repeated
   tokens are enabled, ``send.self_n(QUEX_TKN_DEDENT, ClosedN)`` might be used to 
   communicate several closings in a single token.

.. function:: on_nodent: (Indentation)

   This handler is executed in case that the previous line had the same
   indentation as the current line.

.. function:: on_indentation_misfit: (``IndentationStackSize``, ``IndentationStack(I)``, 
                       ``IndentationUpper``, ``IndentationLower``, ``ClosedN``)

   *raises:* ``E_Error_OnIndentationMisfit``

   Handler for the incidence that an indentation block was closed, but did not
   fit any open indentation domains. ``IndentationStackSize`` tells about
   the total size of the indentation stack. ``IndentationStack(I)`` delivers
   the indentation on level ``I``, ``IndentationUpper`` delivers the highest
   indentation and ``IndentationLower`` the lowest.

There is a general argument about spaces vs. tabulator spaces in particular when
it comes to indentation based scopes (the *off-side rule*). It may be
in the interest of a language designer to forbid one or the other and define
it as ``bad``.  

.. function:: on_indentation_bad: (BadCharacter)

   *raises:* ``E_Error_OnIndentationBad``

   This handler treats the event that a character occurred in the indentation
   which was specified as being *bad*. ``BadCharacter`` contains the
   inadmissible indentation character.

.. rubric:: Footnotes

.. [#f1] Or, if the root error code has been remove by means of 
         ``error_code_clear_this()`` at the time of its occcurence.
