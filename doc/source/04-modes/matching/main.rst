Cause and Effect
================

Lexical analysis is understood as the process that transforms an input stream
of lexatoms into a stream of atomic chunks of meaning, i.e. tokens. The analysis
process determines for a given position in the input stream a *distinct* pattern 
which matches best. Based on this *winning pattern* an according action is
performed which is mostly a token production of a mode transition. In the
following subsections it is described how patter-action pairs can be described,
and how their precedence can be influenced.

.. toctree::

    pattern-action-pairs.rst
    match-precedence.rst
    match-actions.rst

.. rubrik:: Footnotes

.. [#f1] See section :ref:`sec:lexical-analysis`.

