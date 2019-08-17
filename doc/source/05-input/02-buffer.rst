The Buffer
==========

A buffer is a fixed-size memory array of lexatom cells. A buffer must be filled
with content from some input source. The lexer reads the lexatoms from the
buffer's cells sequentially--each one triggering a state transition in the DFA.
At the borders of the filled content, sentinel lexatoms are placed.  When the
lexer hits a sentinel in forward direction, this indicates that the new content
is required, lying ahead in the input stream. Some of the 'old' content is then
moved backwards and the new content is loaded into the rear region. When
analyzing a pre-context, the lexer may hit a sentinel in backward direction.
In this case, a lexer needs to fill the front part of the buffer with previous
content. The procedures are shown in :ref:`fig`-a and :ref:`fig`-b.

Figure :ref:`fig_loading_process` shows the sequence diagram of buffer loading.
When the lexer runs out of data, it requests more from the lexatom loader. The
lexatom loader, then requests more input from the byte loader. The byte loader
interacts with the input source to get new data. The raw data is, finally,
passed to the lexatom loader who prepares it for the lexer and stores
it in the buffer. 

.. _fig_loading_process:

Lexemes inside the buffer remain at their very same position as long as none of
the following events occurs:

    * Reload forward or backward.
    * Inclusion where the buffer is shared with an included stream.
    * Destruction.


As mentioned in section :ref:`sec-event-handlers`, the handler
``on_buffer_before_change`` may be defined to react on these events.  It is
conceivable, that a lexer does not copy its lexemes into tokens and maintains
pointers into a buffer. When this particular even is detected, though, all
lexemes must be copied to a safe place. Else, the pointers are no longer valid
after the event has passed. 

The relation between a buffer's content and the input stream is given by the
position of the first lexatom--let it be called ``first_lexatom_position``.
Given the position offset ``delta`` of a lexatom to the beginning of the
buffer, the lexatom position in the input stream ``position`` can be determined
by the equation below:

    ``position`` = ``first_lexatom_position`` + ``delta``

During stream navigation, the ``position`` is possibly translated into
different understandings of stream positioning. These translations happen
behind the scenes of byte loading and lexatom loading.
