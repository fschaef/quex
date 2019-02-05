..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

.. _sec:usage-sending-tokens:

Actions
=======

Reactions to matches and events are specified as *brief commands* following 
``=>`` and terminated with ``;`` or as *source code* in curly brackets ``{``
...  ``}``.  Brief commands are shorthands for actions solely related to *token
sending* and *mode transitions*. In source code fragments the full power of
the target programming language may be applied. Before those are discussed
a small section defines lexeme-related variables which are passed explicitly
to the match-actions.

.. toctree::

   01-lexeme-variables.rst
   01-brief-token-sending.rst
   02-sections-brief-and-keywords.rst
   03-brief-mode-transitions.rst
   04-source-code-fragments.rst


