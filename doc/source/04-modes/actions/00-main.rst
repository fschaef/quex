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


.. rubric:: Footnotes

.. [#f1] In C and C++, they are actually defined as preprocessor macros and 
         they are only active arround the generated code segments. If they 
         are not used, no computation time is consumed.  

.. [#f2] For performance reasons, the token objects are not initialized before
         new content is assigned. In cases, where only the token-id is set,
         the content of the remaining token object member remain as they
         were when the token has been used the last time. This potentially 
         confusing behavior may be avoided by assigning some default values 
         at every match--such as the ``LexemeNull`` to the member ``.text``.

