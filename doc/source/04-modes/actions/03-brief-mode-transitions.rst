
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
identifier. The remaining arguments are those passed to the token sender.  For
example, to send ``QUEX_TKN_KEY`` while setting the ``LexemeNull`` alongside
the mode transition, the code looks like::

    "\"" => GOTO(STRING, QUEX_TKN_KEY, LexemeNull);
    "\"" => GOSUB(STRING, QUEX_TKN_KEY, LexemeNull);
    "\"" => RETURN(QUEX_TKN_KEY, LexemeNull);

