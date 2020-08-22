..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

Event Handlers
==============

Pattern matches, as discussed in earlier sections, are events related to
the input stream.  In this section, event handling is discussed beyond
plain pattern matching.  Event handlers are defined inside mode definitions and
follow the scheme ``on_`` + *event name*.  For example, the event handler for
``event`` inside a mode ``EXAMPLE`` is specified as

.. code-block:: cpp

    mode EXAMPLE {
        on_event /* Arguments are implicit */ {
            /* user code */ 
        }
    }

Arguments to event handler are passed *implicitly*, in the same way as
``Lexeme``, ``LexemeNull``, ``LexemeBegin`` etc. are passed to pattern match
actions. The following subsections describe all handlers which can be 
specified as reactions to lexical analysis event. The description of an
event handler follows the scheme below.

.. function:: on_event: (Argument0, Argument1, ...)

     Event description.

     *raises*: Error flag which is raised by the handler.

     *default:* Default behavior.

The name of the event handler is mentioned before the colon, here ``on_event``.
The implicitly passed arguments are specified as a comma-separated list in
brackets.  It follows the description of the event which triggers the handler.
The code after *raises:* is the error code which is assigned to ``.error_code``
before the user's handler is executed. After *default:* the default behavior of
the handler is described, if none is specified by the user.  The list possible
passed implicit variables together with their type are shown in
ref:`table_more_implicit_variables`.  Lexeme-related variables are typed as
mentioned in :ref:`table_variables_implicit_lexemes`.  A brief list of handlers
and their error code is given in :ref:`tab_events_and_error_codes`.


.. _table_more_implicit_variables:

.. table:: Implicit variables and their type, if they occur.

   ==============    ===================  ======================================
   name              type                 meanining
   ==============    ===================  ======================================
   self              LEXER                lexical analyser
   FromModeP         pointer to MODE      starting mode of transition
   ToModeP           pointer to MODE      terminal mode of transition
   BufferSize        SIZE                 size of the current buffer
   BufferBegin       pointer to LEXATOM   begin of current buffer
   BufferEnd         pointer to LEXATOM   end of current buffer
   BadLexatom        LEXATOM              lexatom non-compliant to encoding
   ==============    ===================  ======================================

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

As mentioned in the introductory examples, the ``.error_code`` should be
checked in the token reception loop, so that the analysis process can be
stopped immediately upon the occurrence of an error. Inside the event handlers,
setting and releasing an error code is an essential.  Two useful functions to
operate on the current error code are.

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

  #. (If line/column counting active) Count line and column number.

  #. (If *off-side rule* enabled) Call indentation handler.

  #. (If there is a *begin-of-line* pre-context) Store of last character.

  #. (If ``Lexeme`` appears in action) Store terminating zero at end of lexeme.

  #. Evaluate ``on_match`` event handler.

  #. Evaluate user action

  #. Evaluate ``on_after_match`` event handler.

With the handlers ``on_match`` and ``on_after_match`` it is possible to 
define actions which are to be performed at any match without writing it
in every pattern action.

.. function:: on_match: (Lexeme, LexemeBegin, LexemeEnd, LexemeL)

    Upon pattern match *before* the user's action is executed.  

    *raises:* nothing

    *default:* empty

.. function:: on_after_match: (Lexeme, LexemeBegin, LexemeEnd, LexemeL)

    Upon pattern match *after* the user's action is executed.  

    *raises:* nothing

    *default:* empty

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

   *raises:* Nothing

   *default:* empty


.. function:: on_exit: (self, ToModeP)

   Handles the event of exeting the current mode. The ``ToMode``
   determines the mode from where this mode is entered.

   *raises:* Nothing

   *default:* empty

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

   *raises:* ``E_Error_Buffer_Overflow_LexemeTooLong`` on failure.

   *default:* 

   1. Set the target size of allocation ``s`` to ``s = 2 * c`` and ``c`` is the
      current buffer size.

   2. If allocation is successful, the handler is successful and done.

   3. Set ``s = (s + c) / 2``. 

   3. If ``s == 2 * B + F`` then raise error and quit. ``B`` is the number of
   border lexatoms on each border (usually 1), and ``F`` is the required
   fallback region' size.


A customized ``on_buffer_overflow`` handler becomes mandatory, when the user
applies his own buffer memory management.  In embedded systems where dynamic
allocation is forbidden, a user defined handler might be required. Then, 
error code might be sufficient and an empty, but existing, handler suffices.

.. block:: cpp

     on_buffer_overflow {
         // Empty handler:
         // => re-allocation is prevented.
         // => after overflow, still free space == 0.
         // => 'E_Error_Buffer_Overflow_LexemeTooLong'.                      
     }

If, for any reason, one directly refers with pointers into the content of the
lexical analyzer's buffer, then it is essential to react on the event that the
buffer content changes. 

.. function:: on_buffer_before_change: (self, BufferBegin, BufferEnd)

   This handler is called before any change to the buffer happens so that
   content is no longer at the same position. 
   
   *raises:* Nothing

   *default:* empty

.. note:: The required adaption of pointers inside the lexical analyzer
          are,/ of course, done in any case. They are not overwritten by
          ``on_buffer_before_change``.

After a change in buffer content, it can no longer be assumed that a pointer
into the buffer points to the same content.  If this is the case, the handler
``on_buffer_before_change`` offers the possibility to copy buffer content to a
safe location and change the referring pointers accordingly.

To handle buffer overflow, the following two functions assign new memory or to
extend it. Actually, the two functions below are used internally to allocate
buffer memory for included streams (that's why 'nested' appears in their
names). However, since operations on the buffer's setup are very sensitive,
they are the means of choice to assign new memory to the buffer [#f2]_.

.. function:: bool LEXER_Buffer_nested_extend(Buffer*  me, ptrdiff_t SizeAdd)

    Attempts to allocate new memory for the buffer and migrates the 
    current buffer content to the new memory. Returns ``false`` if and only
    if that attempt fails. 
    
    *calls handler:* ``on_buffer_before_change``.

.. function:: bool LEXER_Buffer_nested_migrate(Buffer*  me, LEXER*  memory, const size_t MemoryLexatomN, E_Ownership         Ownership) 

    Migrates the current buffer's content to the specified memory chunk.
    Returns ``false`` if and only if that attempt fails.

    *calls handler:* ``on_buffer_before_change``.

Since both functions call potentially the event handler ``on_buffer_before_change``,
they cannot be called from inside it without risking infinite recursion.

.. note::

   Inside event handlers, the current lexer buffer is available via 
   ``self.buffer``.
  

Failures and End of Stream
^^^^^^^^^^^^^^^^^^^^^^^^^^

Whenever it is impossible to match at a given position, whenever a lexatom
appears that is unknown to the current encoding, and whenever the input stream
terminates, then the lexer is in a state where it cannot proceed. To handle
these cases, the following incidence handlers may be provided.
        
.. function:: on_end_of_stream

   Handles the event of input stream exhaustion, when no new content can
   be loaded into the buffer and the last lexatom has been consumed.

   *raises:*

   *default:* Send token ``TERMINATION``.

By means of this handler the termination of lexical analysis, or the return to
an including file can be handled. 

.. function:: on_failure 

   This handler is executed when for the given starting position in the stream
   none of the specified patterns in a mode matches.  
   
   *raises:* ``E_Error_OnFailure``

   *default:* Consume one lexatom; enter next analysis step.

``on_failure`` catches unexpected lexemes where there is no forethought pattern.
This may occur due to a syntax error in the data stream, or due to an incomplete
mode definition. In the first case, a failure handler can help the user to reflect
on what it feeds into the interpreter. In the second case, it can help the
developer of the interpreter to debug its specification. Anyway, it is always a
good idea to implement this handler.

.. note::

   To provide compatibility with lex/flex, the marker ``<<FAIL>>`` may be used
   as alternative to ``on_failure`` and ``<<EOF>>`` as an alternative to 
   ``end_of_stream``.
   
The ``on_match`` and ``on_after_match`` handlers are *not* executed before and
after the ``on_failure``. ``on_failure`` signals that nothing matched which
contradicts the condition under which the two handlers operate. In case,
that ``on_failure`` is desired to react normally to failure exceptions, 
the ``E_Error_OnFailure`` flag must be explicitly removed, i.e.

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

Also, the ``on_failure`` handler may be used to react on lexemes which are
still unknown when the lexer is written. This may be used to count strands of
DNA, for example, which are not identified as a sequence motif :cite:`TODO`.
Also, the error flag must be cancelled, since otherwise the lexer may break up
analysis.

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
    moment when the token is popped from the queue might be so much delayed,
    that the circumstances of failure may no longer be apparent.

.. function:: on_load_failure

   Buffer loading failed for some unspecific reason.    

   *raises:* ``E_Error_OnLoadFailure``

   *default:* Set error flag; send token-id ``TERMINATION`` and 
              exit the analysis state machine.

Under normal conditions, this error must never occurr. However, it occurrs
for example if a file has changed in the background, or someone inadvertedly
tempered with the analyzers data structures, or if a defective low-level file
system driver is used. 

.. function:: on_bad_lexatom(BadLexatom)

   This handler is called upon the occurence of a character which is not
   present in the lexer's character encoding. If a converter is used 
   it signalizes the occurence of a conversion error. 

   Only in the former case ``BadLexatom`` carries the value that has no
   correspondance in the lexer's encoding. In the latter case, the reason is
   hidden inside the converters.

   *raises:* ``E_Error_OnBadLexatom``

   *default:* 

   1. Set ``E_Error_OnBadLexatom``.
   2. Send ``TERMINATION`` and exit.

The bad lexatom detection can be disabled by the command line options
``--no-bad-lexatom-detection`` or ``--nbld``.  The handler ``on_bad_lexatom`` 
has always precedence over ``on_failure``. That is, if ``--encoding ASCII`` is 
specified as engine encoding and a value greater than 0x7F appears, an encoding 
error is issued even if at the same time no pattern matches. ``on_bad_lexatom`` 
may also detects buffer loads that contain the border sentinel.

Skippers
^^^^^^^^

Range skippers exempt stream ranges from consideration which lie inside
a defined set of open and closing delimiters. In C, for example, anything
from ``/*`` to ``*/`` is considered a 'comment', that is, it does not
result in any syntactical token. The following event handler signalizes
when a range is not closed.

.. function:: on_skip_range_open: (self, Counter)

   Handles the event, that an opening delimiter occurred, but the according
   closing delimiter did not occurr before the end of stream.

   *raises:* ``E_Error_OnSkipRangeOpen``

   *default:* nothing

This handler is relevant for ``skip_range`` and ``skip_nested_range``.  For a nested
range skipper the ``Counter`` argument notifies additionally about the nesting
level, i.e. the number of missing closing delimiters.


Indentation Based Scopes
^^^^^^^^^^^^^^^^^^^^^^^^
      
The default indentation handler already sends ``INDENT``, ``DEDENT`` and
``NODENT`` tokens as soon as it is activated by the mode tag
``<indentation:>``.  If the behavior needs to be controlled in more detail, the
following incidence handlers may be used. 

.. function:: on_indent: (Indentation)

   If an opening indentation incidence occurs. The ``Indentation`` tells about
   the level of indentation. Usually, it is enough to send an ``INDENT`` token.

.. function:: on_dedent: (N, Indentation)

   If an closing indentation incidence occurs. If a line closes multiple
   indentation blocks, the handler is called only *once* with the number of
   closed domains. ``N`` tells about the number of levels that have been
   closed.

   The handler should send ``N`` of ``DEDENT`` tokens. If repeated
   tokens are enabled, ``send.self_n(QUEX_TKN_DEDENT, N)`` might be used to 
   communicate several closings in a single token.

.. function:: on_nodent: (Indentation)

   This handler is executed in case that the previous line had the same
   indentation as the current line.

.. function:: on_indentation_misfit: (``IndentationStackSize``, ``IndentationStack[]``,
                       ``IndentationUpper``, ``IndentationLower``, ``N``)

   *raises:* ``E_Error_OnIndentationMisfit``

   Handler for the incidence that an indentation block was closed, but did not
   fit any open indentation domains. ``IndentationStackSize`` tells about
   the total size of the indentation stack. ``IndentationStack[I]`` delivers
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

.. [#f2] The two functions operate on the ``root`` of nested buffers. This accounts
         for the fact that a buffer may be potentially nested into an *including*
         buffer due to an include operation. When applied to a nested buffer, the
         extension and migration concerns the root nesting buffer.
