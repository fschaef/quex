..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

.. _sec:basic-concepts-the-process:

The Process
===========

The input to lexical analysis is a lexatom sequence and its output are atomic
chunks of meaning, so called tokens
:numref:`fig:basic-concetps-the-process-lexer`.  In the following, the
portmanteau '*lexer*' shall stand for 'lexical analyzer', that is the engine
that performs the analysis.  

.. _fig:basic-concetps-the-process-lexer:

.. figure:: ../figures/lexer.svg
   :align: center

   A lexer and its input and output.

Token
   A token is an object that informs about the pattern which matched a 
   subsequence of lexatoms in the input stream. Optionally, it carries 
   along information about the actual lexeme.

Practically, a token contains a *token identifier*, a scalar value which
identifies its category of meaning. A token is the result of an analysis step
as shown in :numref:`fig:basic-the-concept-dna-ggatcc`.  It shows how the DNA
restriction sequence ``GGATCC`` is detected by means of a DFA.  The analysis
step begins at position *start* with the DFA in the initial state named 0. The
nucleotide ``G`` at the first position triggers a transition to state 1. The
input for the next transition comes from the subsequent position. This process
continues until the second ``C`` which causes a transition from state 5 to the
acceptance state 6. The following ``G`` does not trigger any state transition,
because state 6 has none. It is *refused*. The *end* position is set
right before the ``T``.  The stretch from *start* to *end*
constitutes the matching *lexeme*. The lexer, in this case prepares
a token ``TKN_RESTRICTION_SEQ`` with the matching lexem ``GGATCC``.  

.. _fig:basic-the-concept-dna-ggatcc:

.. figure:: ../figures/state-machine-dna-ggatcc.svg
   :scale: 60%
   :align: center
   
   DFA detecting the DNA restriction endonuclease BamH I, namely ``GGATCC``.

There are two approaches for pattern matching:  *longest match* and *shortest
match* :cite:`Frisch2004greedy`. With the shortest match approach, a lexer
stops at the first acceptance state that it reaches. With the *longest match*
approach a lexer only stops upon drop-out, i.e. when there is no further
transition for the given lexatom. 

.. _fig:state-machine-for-forest:

.. figure:: ../figures/state-machine-for-forest.svg
   :scale: 60%
   :align: center

   Two merged DFAs matching 'for' and 'forest'.

Shortest match implies restrictions as can be seen in the example of two merged
DFAs to detect the sequences ``for`` and ``forest``
(:numref:`fig:state-machine-for-forest`).  The sequence ``f``, ``o``, ``r``,
``e``, ``s``, ``t`` triggers acceptance after the third letter.  With
shortest match, the lexer signalizes a match of pattern ``for`` and stops.
It can never recognize a ``forest``. With longest match, it would try to
walk as long as possible along the paths until it finally reaches
``forest``. It would only accept ``for`` if it was *not* followed by ``e``,
``s``, and ``t``.  Clearly, shortest match restricts the set of treatable
pattern configurations.  Longest match does not. For the sake of
generality, this text treats the approach of longest match.

Lexical analysis consists of a sequence repeated analysis steps as displayed in
:numref:`fig:basic-concetps-the-process-flow-chart:`.  First, the current
*position* is set to *p_begin*, i.e. the start position of the current step.
From there the first lexatom is read. Starting from the initial state it is now
determined to what state the DFA transits based on that lexatom.  If there is
no possible successor state, the lexatom is refused and the analysis step ends.
Else, the position is set to the next position, a new lexatom is read fed into
the DFA. The iteration of the analysis step ends with the first lexatom being
refused. The according position *p_end* marks the end of the current lexatom.
At this point, it is clear what pattern has matched, and what the lexeme is
that matched the pattern. Now, a token can be delivered with that information. 
As long as the input stream is not exhausted, the next analysis step is
initiated by setting *p_begin* to *p_end* of the current step, i.e. by starting
where the last step ended.

.. _fig:basic-concetps-the-process-flow-chart:

.. figure:: ../figures/lexer-flow-diagram.svg
   :align: center

   Flow diagram of lexical analysis with a DFA.

The lexical analysis process is *deterministic*. Given an input stream and a
start position, a DFA triggers on the same lexatoms along its states.  It
refuses the same lexatom when a state is reached that does not trigger a
further transition. The position of the refused lexatom is always the end
position of the analysis step. This end position becomes the start position of
the next step until the input is exhausted. There is no element of uncertainty
in this process. A given stream of lexatoms always produces
the same stream of tokens.  This causal relationship is a solid bases for
distinct interpretation.

Input may be provided from different sources, through different APIs and in
different encodings. When it is read from a file, it must be received via the
operating system's file-access API. A different API is required when its
received over sockets or via an interactive command line, or directly from
memory. To achieve a maximum of flexibility, a lexers best receives the raw
data through an abstraction layer for the lowest level of data acquisition
[#f10]_ . In this text, these instances are called *byte loaders*.  A second
issue with input is related to its encoding. Plain ASCII data might be passed
directly to a lexer, however, when other encodings are applied some type of
conversion might be necessary. To seamlessly cope with conversions and
decryption, data is loaded through customizable converters, called *lexatom
loaders*.  Lexatom loaders fill the buffer of a lexer on which it runs its
analysis. The loading chain from raw data over bytes to lexatoms and the
related entities are depicted in :numref:`fig:basic-concepts-the-process-input`.

.. _fig:basic-concepts-the-process-input:

.. figure:: ../figures/input-stream-chain.svg
   :align: center

   Input provision from API abstraction to lexatoms.

The lexer, the buffer, the lexatom loader, and the byte loader interact
closely. This makes it possible to navigate on lexatom level in the input
stream. The lexer interacts with the buffer via commands the set the
lexatom-based position for input. The buffer interacts with the lexatom loader
via a traditional API similar to 'tell(), seek(), and read()'. Internally, it
manages translation buffers so that it can fulfill the positioning request of
the lexer. The byte loader also provides an API similar to 'tell(), seek(), and
read()' on byte level. How the particular byte loader interacts with the low-level
which it abstracts is, of course, API specific.

This section discussed how data gets into the lexer's buffer from arbitrary
sources with arbitrary encodings. With this setup, it is possible to implement
lexers on embedded system which do not even provide the C-Standard library and
receive data over a serial connection, as well as lexers which adapt
dynamically to a large variety of encodings. The lexer can then operate
efficiently on the buffer's lexatom sequence and provide a stream of tokens to
its client. A client receives these atomic chunks of meaning and derives
*semantics* from the token's configuration. Such an entity is called a *syntax
analyzer* or a *parser* :cite:`Sammuelsson2000parsing`\ . This subject, though,
is beyond of what is treated in this text.

.. rubrik:: footnotes

.. [#f10] A similar abstraction layer is provided in OpenSSL :cite:`Viega2002network`, 
          namely 'BIO'. Quex's relies on byte loaders which are explained in 
          :ref:`sec:input-byte-loaders`.
          
