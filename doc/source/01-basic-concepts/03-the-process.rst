..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

.. _sec:basic-concepts-the-process:

The Process
===========

The input to lexical analysis is a lexatom sequence and its output are atomic
chunks of meaning. This process is deterministic. It consists of the detection
of patterns in letter sequences.  A DFA is used to find patterns.  Given a
start position in the stream, a lexeme extends from the first lexatom until,
including, the last lexatom that caused a transition to an acceptance
state. A token can be instantiated for that range in the lexatom sequence
depending on the pattern that matched.

.. _fig:basic-the-concept-dna-ggatcc:

.. figure:: ../figures/human-genome-section-with-ggatcc.svg
   :scale: 60%
   :align: center
   
   DFA detecting the DNA restriction endonuclease BamH I, namely ``GGATCC``.

:numref:`fig:basic-the-concept-dna-ggatcc` shows how the DNA restriction
sequence ``GGATCC`` is detected by means of a DFA.  The analysis step begins at
position *start* in state 0. The nucleotide ``G`` at the first position
triggers a transition to state 1. The input for the next transition comes from
the subsequent position. This process continues until the second ``C`` which
causes a transition from state 5 to the acceptance state 6. The following ``T``
does not trigger any state transition, because state 6 has none. The *end*
position is set right before the ``T``.  The stretch from *start* to *end*
constitutes the matching *lexeme*. The analysis step with the analyzer
notifying, by the means of a *token object*, that a DNA restriction sequence has
been detected at the current position. The current *end* position
becomes the *start* position of the next step.

Input may be provided from different sources and in different encodings. When
it is read from a file, it must be received via the operating system's
file-access API. A different API is required when its received over sockets or
via an interactive command line, or directly from memory. To achieve a maximum
of flexibility, Quex generated lexers receive their raw data through a *byte
loader* interface which may be adapted to many environments.  A second issue
with input is related to its encoding. Plain ASCII data might be passed 
directly to a lexer, however, when other encodings are applied some type of
conversion might be necessary. To seamlessly cope with conversions and decryption,
data is loaded through customizable *lexatom loaders*. Lexatom loaders
fill the buffer of a lexer on which it runs its analysis.

The practical implementation of lexical analysis consists of the transformation
of a stream of lexatoms into a stream of tokens.

Token
   A token is an entity that carries the information about a pattern having 
   matched a subsequence of lexatoms in the input stream. It contains a distinct 
   *token identifier* identifies its category of meaning. Optionally, it informs 
   about the lexeme that matched the pattern.

For example, a token may carry the meaning 'plus operator' with no further
information, it may carry the meaning 'function' together with the name of the
function to which it relates, or it may carry the meaning 'number' with some
numeric value related to it. Reactions to pattern matches do not have to result
necessarily in tokens. However, tokens serve as a well defined, clear cut
communication device for the instance that draws conclusions from the sequence
of atomic chunks of meaning: *syntax analysis*. This subject, however, is
beyond the scope of this text.

