..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

.. _sec:basic-concepts-the-process:

The Process
===========

Lexical analysis steps through a sequential data stream as its input and
delivers atomic chunks of meaning as output. This process is deterministic. It
consists of the detection of patterns in letter sequences.  The pattern
detection is implemented in terms of a DFA where a match corresponds to the
arrival at an acceptance state and triggers the delivery of a token. 

For example, the nucleotide sequence ``GGATCC`` may trigger a DFA with the
events ``G``, ``G``, ``A``, ``T``, ``C``, until it enters an acceptance state
by the trigger of the last ``C``. An according terminal handles the preparation
of a token that notifies about the detection of a *DNA restriction fragment*. A
DFA designed to detect numbers might reach an acceptance state when triggered
by the sequence ``1``, ``2``, ``3`` and enter a terminal that notifies about
the detection of an integer.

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

