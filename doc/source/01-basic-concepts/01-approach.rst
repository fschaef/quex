..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

.. _sec:basic-concepts-approach:

Lexical Analysis
================


Lexical analysis :cite:`Hanks2013lexical` is the process of making sense out of
a stream of 'signalling elements'.  Scripts use letters as signaling elements.
The signalling elements of computers are bits and bytes. Signalling elements of
DNA are the nucleotide basis Adenin, Guanin, Cytosin, Thymin, and Uracil.
Lexical analysis relates to *information*, *information storage*, *knowledge*,
*communication*, and it requires some type of *encoding*. This sections
explores the concept and its environment in more detail.

Information is what informs :cite:`wiki:Information`. It contains
knowledge, to be observed by a conscious observer, or data to be processed.
The information content, i.e. the entropy :cite:`Shannon1951`, is only
different from zero, if it is present in its source and lacks at its
destination.  Thus, information only exists in the context of information
transfer over space and time. Effective information transfer is the basis for
any kind of cooperation. This is true for a beehive, an ant colony, human
civilization, or autonomous robots.

Non-ephemeral information transfer either relies on 'pictures' or 'scriptures'.
Pictures convey information very efficiently relying on the recipient's
intuition [#f3]_ .  This implies, however, that source and drain must share a
cultural context [#f4]_ .  However, the space of describable things is
restricted by the set of objects which are known to source and drain. Early
writing systems, so called 'proto-writings', evolved around the 7th millennium
BCE from mnemonic graphs :cite:`Robinson2009writing`.

A writing system in general :cite:`Fischer2003` requires knowledge of the
language being used.  However, the range of describable things extends beyond
the set of known objects. New concepts may be associated with new words relying
on known objects and their relations in a formal and distinct manner.  The
range of possible statements  even exceeds what is imaginable.  With its
distinct and precise nature, a formal sequential language becomes the prime
candidate for information transfer over space and time. Its applications range
from conservation of early human thought and history to the programming
languages of our days.

Information transfer based on sequential data streams not only exist in man
made constructs. With the discovery of *nuclein* in the 1860's by Friedrich
Miescher :cite:`Dahm2005FriedrichMA`, and the discovery of the double helical
structure of DNA molecules by Rosalind Franklin, James Watson, and Francis
Crick in the 1950's :cite:`ridley2006francis`, it has become evident that the
genetic code with all the instructions for protein construction in living
organisms, is indeed encoded in a sequential data stream.  Understanding the
genetic code has become a field of its own, namely *bioinformatics*.

Human writing systems developed out of ideographs, over proto-writing systems,
towards phonetic oriented writings systems such as Hebrew, Arabic and
Latin :cite:`CoulmanFlorian1989`.  At the beginning was the concept of a
limited set of symbols as something that could be comprised by a learner.
The symbols were rather large in number and developed
more and more into smaller sets, so called alphabets. In nature, the genetic code
uses an alphabet of for nucleotide basis, namely A (adenine), C (cytosine), G
(guanine), and T (thymine) :cite:`pevsner2015bioinformatics`
:cite:`searls1992linguistics`.  Computers of these days apply a minimal 
alphabet of two letters: 0 and 1. 
                            
Flexibility and efficiency of writing systems increased as alphabets became
smaller. Accordingly, new writing systems enacted dramatic turning points in 
cultural development.  Phonetic writing systems and resulted in achievements 
such as medicine, philosophy, a legal code, and early mathematics. 
With the reduction of an alphabet to 0 and 1 an unprecedented volume of 
knowledge is exchanged world-wide resulting in technologies that were
unthinkable in the early 20th century.

Sending of information requires to imprint letters into physical substance, for
example, by engraving letters in a stone, by magnetizing ferromagnetic material
on a hard-drive, or by shaping electromagnetic waves.  Letters exist then as
physical patterns which need to be recognized where information is
to be received. The process of deriving atomic chunks of meaning, such as words
and numbers, from a stream of letters is *lexical analysis*. It is the very
first step where information emerges from physical substance.

Patterns together with the location of their match may convey higher levels of
meaning. The sequence ``30 apples: $5`` implements pattern for *number*,
*category name*, *an associating colon*, *currency symbol*. The number
``30`` indicates the amount of a particular category, namely ``apples``.
The colon associates the amount with what follows, namely the price
specified as the number ``5`` of the currency ``$``.  That is: "30 apples
cost five dollars".  This meaning is only conveyed, if the patterns occur
in that order. If the order is changed, the meaning may either completely
diverge (e.g. ``5 apples: $30``), or it may loose its interpretability
(e.g. ``30:5 $apples``). For a token to serve as an atomic chunk of
meaning, it needs to carry its *location*, *the pattern* it matches, and
optionally *the content* that matches the pattern.

Location can only exists in an ordered structure. A set is sortable, if for
each element there exists a procedure to determine its distinct location. From
all possible ways to order elements, the linear line-up is the most elementary.
It solely requires the notion of a starting element and a successor for each
element except for the last. In a physical lineup, the procedure to find a
successor is to consider the next geometric position in a row. In computer
memory a successor has the memory address of the current element plus some
constant offset.  This parallels the natural numbers in mathematics. As a
consequence, a location in a linear lineup can be distinctly mapped to a
natural number: the 'position'.

Lexical analysis can now be defined as a sequence of lexical analysis steps.  A
lexical analysis step determines for a given position in the input stream a
token that results from a matching pattern and the position where the
subsequent lexical analysis step begins. Lexical analysis ends when after an
analysis step, no subsequent input position can be determined. The result of
iterative lexical analysis steps on a finite input sequence is a finite
sequence of tokens.

State Machines
--------------

Figure :numref:`fig:state-machine-students-life` shows a state machine
representing the slightly idealized daily life of a student. His states are
'study', 'eat', and 'sleep' as they are shown as names framed by *circles*.
*Arrows* between the states signify transitions between those states which are
triggered by a finite set of *events*.  Such events are specified as *annotations
to the arrows*, namely: the student feeling *hunger*, *fatigue*, *satiety*, and
an alarm clock that *buzz*-es. An interpretation goes as follows. Assume, the
student is in state *sleep*. When the alarm clock *buzz*-es, he enters the
state *study*. He continues until *hunger* emerges, or he experiences
*fatigue*. The first event causes him to *eat* the latter causes him to
*sleep*, etc.

.. _fig:state-machine-students-life:

.. figure:: ../figures/state-machine-students-life.png
   :scale: 60%
   :align: center
   
   Description of a student's life in terms of a state machine.


A state machine is defined by of a set of *states*, an explicit *initial
state*, a finite set of *events*, *transition rules*, and *actions* that are
applied upon transitions :cite:`Arbib1972`.  A state in the state machine can
be either *active* or *inactive* indicating its ability to react to incoming
events. A state machine exhibits behavior by activation and deactivation of
states as reaction to events specified as 'transition map'. 

Transition Map:
   A transition map of an active state determines what event causes what
   subsequent states to become active in favor of the active state.
   
A special state machine is the *finite* state machine :cite:`Roche1997`, i.e.
the FSM.  In an FSM there is only one state active at a time called the
*current state*. This implies that there is no transition on the 'no event'
(the so called ε-transition :cite:`Cooper2011`) and transition maps associate
an event with a distinct successor state.  Quex generates FSMs [#f1]_. 

Finite state machines handle events at discrete times, i.e. sequentially.
Consequently, the *current state* is the deterministic result of the initial
state and a specific event sequence which preceded. As such, the activation of
a state coincides with the detection of a specific pattern in a sequential
stream of letters.  Since the set of possibly occurring letters is a closed
set, namely the *alphabet*,  letters may play the role of events in the FSM.
In the graphical display of a state machine, letter sequences correspond to
paths along the states which they activate.  For the sake of precise
discussions let the terms 'lexatom' and 'lexeme' be defined as below.

Lexatom:
   A lexatom is one instance of the finite set of elements in a sequence 
   of data. 

Quex introduces the term *lexatom* to distinguish the concept from closely
related terms such as *letter*, *character*, *event*, or *code unit*. It is
discussed in detail in later sections.

Lexeme:
   A lexeme [#f2]_ is a finite sequence of lexatoms.

Pattern-detecting state machines are called DFAs, so called *deterministic
finite automatons* :cite:`Hopcroft2006automata`. They distinguish states that
signal a *pattern match* in the input stream  by labelling them as *acceptance
states*.  The term *pattern* can be given a precise definition. 

Pattern:
   A pattern circumscribes a set of lexemes. It is represented as a 
   configuration of a DFA where only those lexatom sequences reach 
   an acceptance state which belong to the pattern's set of lexemes.


.. _fig:state-machine-lexer:

.. figure:: ../figures/state-machine-lexer.png
   :width: 70%
   :align: center
   
   Pattern matching deterministic finite automaton.

Figure :numref:`fig:state-machine-lexer` displays a DFA detecting the set of
lexemes (``nice``, ``new``).  A double circle indicates an acceptance state.
If the lexatoms ``n``, ``e``, ``w`` occur when the state machine is in the
initial state *0*, the state sequence 1, 5, and 6 is passed.  State 6 is an
acceptance state indicating that the pattern matched. Similarly, the lexatoms
``n``, ``i``, ``c``, ``e`` guides through 1, 2, 3, 4, where the last state
indicates a match. However, a deviating sequence such as ``n``, ``i``, ``p``
drops out in state 2, because there is no transition on ``p``.  The sequence is
a mismatch.

There are two approaches for pattern matching:  *longest match* and *shortest
match* :cite:`Frisch2004greedy`. With the shortest match approach, a lexer
stops at the first acceptance state that it reaches. With the *longest match*
approach a lexer only stops upon drop-out, i.e. when there is no further
transition for the given lexatom. 

Match:
   A match is the event of a DFA reaching an acceptance state starting
   from a specific position in the input stream while preceding as much
   as possible.

Shortest match implies restrictions. For example, consider the set of lexemes
(``for``, ``forester``). The lexatom sequence ``f``, ``o``, ``r``, ``e``,
``s``, ``t`` reaches an acceptance state after the third letter. The
lexer, then, signalizes a match of pattern ``for`` and stops.  It can never
recognize a ``forest``. This, however, restricts the set of treatable
patterns.  Longest match, however, does not impose restrictions. For the sake of
generality, Quex implements the longest match approach.

.. rubric:: Footnotes

.. [#f1] Indeed, Quex first produces a so called NFA that combines all
         concurrent pattern matches in one single state machine. Then, 
         it applies powerset construction :cite:`Rabin:1959:FAD` to generate 
         a state machine where only one state is active at a time.

.. [#f2] In computer science, the expression 'lexeme' corresponds to a 'form of
         a lexeme' in linguistics TODO:Cite Both!:.

.. [#f3] The popularity of the phrase *"A picture is worth a thousand words"*
         :cite:`TessFlanders1911` documents the human's comfort conveying 
         information in pictures.  *Computer vision* :cite:`Szeliski2010computer` 
         in contrast to *lexical analysis* derives information from pictures. 
         Here, the image processor becomes the interface between the physical world 
         and the world of information. 

.. [#f4] Buttons in graphical user interfaces are a good example. At the
         time of this writing, the 'save' button is often symbolized by a 
         storage diskette, namely 💾. The kids, at the time of this reading,
         are probably not able to associate this symbol with any meaning, 
         simply because diskettes are no longer in use at all.

