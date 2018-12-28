Cause and Effect
================

Lexical analysis transforms an input stream of lexatoms into a stream of atomic
chunks of meaning, i.e. tokens. A given position in the input stream is
associated with a *distinct* pattern which matches best. Based on this *winning
pattern* an according action is performed. This action may extract information
from the matching part of the input stream, from the lexeme.  Reactions to a
match are mostly token productions or mode transitions. The position in the
input stream, where the next matching starts is the first lexatom after the
currently determined lexeme. The In the following subsections it is described
how patter-action pairs can be specified, and how their precedence can be
influenced.

.. toctree::

    pattern-action-pairs.rst
    match-precedence.rst
    match-actions.rst

