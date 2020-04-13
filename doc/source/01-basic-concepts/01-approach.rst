..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

.. _sec:basic-concepts-approach:

Lexical Analysis
================


Lexical analysis :cite:`Hanks2013lexical` is the first step in the process of
relating structure to meaning. The structure as input to lexical analysis is
given in the form of a stream of 'signalling elements'.  The signalling
elements of computers are bits and bytes. Scripts use letters as signaling
elements.  Signalling elements of DNA are the nucleotide basis Adenin, Guanin,
Cytosin, Thymin, and Uracil.  Meaning is expressed in terms of particular
configurations of such signalling elements. Lexical analysis relates to
*information*, *information storage*, *knowledge*, *communication*, and it
requires some type of *encoding*. This sections explores the concept and
its environment in more detail.

.. list-table:: 

    * - a)
      - b) 
      - c)

    * - .. figure:: ../figures/hello-word-binary.png

      - .. figure:: ../figures/Plimpton_322.jpg

      - .. figure:: ../figures/DNA_double_helix_45.PNG


.. figure:: ../figures/empty-placeholder.png

   Examples of lexical structures with signalling elements: a) Binary representation of 
   'hello world'. b) Plimpton 322, Babylonian script listing pythagorean triples. 
   c) DNA double helix.


Information is what informs :cite:`wiki:Information`. It contains
knowledge, to be observed by a conscious observer, or data to be processed.
The information content, i.e. the entropy :cite:`Shannon1951`, is only
different from zero, if it is present in its source and lacks at its
destination.  Thus, information only exists in the context of information
transfer over space and time. Effective information transfer is the basis for
any kind of cooperation. This is true for a beehive, an ant colony, human
civilization, or autonomous robots.

Non-ephemeral information transfer either relies on some type of media such as
graphs and scriptures.  Graphs convey information very efficiently
relying on the recipient's intuition [#f3]_ .  This implies, however, that
author and reader must share a cultural context [#f4]_ .  However, the space of
describable things is restricted by the set of objects which are known to
source and drain. 

Early scriptures, so called 'proto-writings', evolved around the 7th millennium
BCE from mnemonic graphs :cite:`Robinson2009writing`.  A writing system in
general :cite:`Fischer2003` requires knowledge of the language being used.
However, the range of describable things extends beyond the set of known
objects. New concepts may be associated with new words relying on known objects
and their relations in a formal and distinct manner.  The range of possible
statements  even exceeds what is imaginable.  With its distinct and precise
nature, a formal sequential language becomes the prime candidate for
information transfer over space and time. Its applications range from
conservation of early human thought and history to the programming languages of
our days.

Human writing :cite:`CoulmanFlorian1989` systems evolved from pictures, over
proto-writing systems (where symbols convey specific information) into
logographs (symbols represent a grammatical word) such as Chinese or
Hieroglyphs. Phonetic scripts use the naturally evolved lexical structure
present in human language and map its lexical elements to glyphs. Syllabic
scripts, such as Sumero-Akkadian Ceneiform (approx. 3200 BC) use graphical
representations of syllables. Consonantal alphabetic writing systems were u
used by Semitic tribes around 2000 BC. Such systems reduces the number of
symbols to strong phonetic marks. Diacritics in Arabic and Hebrew added vowels
to the script for disambiguation. Latin and Greek script included vowels as
letters in their alphabet.
      
During the development of writing systems, the number of symbols to be known by
author and reader has decreased more and more. A reduced set of symbols
facilitates the learning of a script as well as the distinctness of its
expression.  Lexical structures are also found in nature. With the discovery of
*nuclein* in the 1860's by Friedrich Miescher :cite:`Dahm2005FriedrichMA`, and
the discovery of the double helical structure of DNA molecules by Rosalind
Franklin, James Watson, and Francis Crick in the 1950's
:cite:`ridley2006francis`, it has become evident that the genetic code 
for protein constructions in living organisms, is
indeed encoded in a sequential data stream.  The code uses an alphabet of
only four nucleotide basis, namely A (adenine), C (cytosine), G (guanine),
and T (thymine) :cite:`pevsner2015bioinformatics`
:cite:`searls1992linguistics`.  Understanding the genetic code has
become a field of its own, namely *bioinformatics*
:cite:`Baxevanis2020bioinformatics`.

In human civilization, flexibility and efficiency of writing systems increased
as alphabets became smaller. Accordingly, new more efficient writing systems
enacted dramatic turning points in cultural development
:cite:`Logan1986alphabet`.  First pictographic systems may have been used for
bookkeeping in agriculture to compensate human forgetfulness. Hieroglyphs were
used to record customs and living conditions.  Quickly writing became the
pillar of efficient economics and administration.  When humans started to
record history, this actually marked the line between prehistoric and historic
times.  Phonetic writing, and later alphabetic systems resulted in achievements
such as medicine, philosophy, a legal code, and mathematics. First wide access
to education only occurred in cultures that adopted such small alphabets, which
can be learned in a reasonable amount of time. The application of digital
circuits in the last half of the 20\ :sup:`th` century sparked an unprecedented
propagation of science and technology. The very basis of operations in digital
circuits is an alphabet consisting only of '0' and '1'. These reflections
illustrate the compelling necessity of efficient lexical structures for any 
type of evolution.

.. _tab:basic-concepts-approach-lexical-structure-number-of-characters

.. table:: Lexical structures, their type, time of occurrence and number of characters.

    ===================  ====================  ==================  ====================
    System               Type                  Year                Char. Number
    ===================  ====================  ==================  ====================
    DNA                  nucletoid             4 10\ :sup:`9` BCE     4
    Cave paintings       proto-writing         40000 BCE             unknown
    Cuneiform            pictographic          3200 BCE              approx. 1500
    Egypt. Hieroglyphs   logographic\ [#f6]_   2800 BCE              approx. 1000                
    Paleo-Hebrew         phonetic              1000 BCE              22
    Latin                alphabetic            700 BCE               26
    Nabatean-Arabic      phonetic              600 BCE               22
    Maya Hieroglyphs     logographic           300 BCE               approx. 700              
    Devanagari           syllabic              100-400 CE            47 
    Binary Code          digital               approx. 1900           2                          
    Klingon\ [#f5]_      alphabetic            1979                  26
    ===================  ====================  ==================  ====================

Recording of information requires to imprint structures into substance. This
happen, for example, by engraving letters into stone, by magnetizing
ferromagnetic material on a hard-drive, or by shaping electromagnetic waves.
At the other end, patterns need to be recognized and presented as information.
The process of deriving atomic chunks of meaning, such as words and numbers,
from structures is *lexical analysis*. It is the very first step where
information emerges from physical substance.

Meaning is carried by patterns and the *location* where they occur.
Consider the sequence ``30 apples: $5``.  The number ``30`` instantiates the
pattern *number* and indicates the amount of something given by a category
pattern specified as ``apples``.  The colon associates the amount with what
follows. Here 30 apples are related to the price in terms of a number ``5`` of the currency symbol
``$``.  That is, it conveys the message: "30 apples cost five dollars".  This
meaning is only conveyed, if the patterns occur in that order. If the order is
changed, the meaning may either completely diverge (e.g. ``5 apples: $30``), or
it may loose its interpretability (e.g. ``30:5 $apples``). The meaning of a
lexical element is carried by *pattern* it matches and its relative *location*. 

Location can only exists in an ordered structure. A set is sortable, if for
each element there exists a procedure to determine its distinct location
:cite:`Heller1962john`. From all possible ways to order elements, the linear
line-up is the most elementary.  It solely requires the notion of a starting
element and a successor for each element except for the last. In a physical
lineup, the procedure to find a successor is to consider the next geometric
position in a row. In computer memory a successor has the memory address of the
current element plus some constant offset.  This parallels the natural numbers
in mathematics. As a consequence, a location in a linear lineup can be
distinctly mapped to a natural number: the 'position'.

With this approach, lexical analysis can be defined as a sequence of 
analysis steps.  A lexical analysis step determines:

  * for a given position in the input stream an atomic interpretation, a 'token',  
    that results from a matching pattern and 

  * the position where the subsequent lexical analysis step is to be 
    performed.
  
Lexical analysis ends when after an analysis step, no subsequent input position
can be determined. The result of such iterative steps on a finite
input sequence is a finite sequence of tokens.

.. _sec:basic-concepts-approach-state-machines:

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
   
A *finite* state machine :cite:`Roche1997`, there is only one state active at a
time called the *current state*. This implies that there is no transition on
the 'no event' (the so called ε-transition :cite:`Cooper2011`) and transition
maps associate an event with a distinct successor state.  Quex generates FSMs
[#f1]_. 

Finite state machines handle events at discrete times, i.e. sequentially.
Consequently, the *current state* is the deterministic result of the initial
state and a specific event sequence which preceded. As such, the activation of
a state coincides with the detection of a specific pattern in a sequential
stream of letters.  Since the set of possibly occurring letters is a closed
set, namely the *alphabet*,  letters may play the role of events in the FSM.
In the graphical display of a state machine, letter sequences correspond to
paths along the states which they activate.  
Deterministic finite automatons (DFAs) :cite:`Hopcroft2006automata` are special 
state machines for pattern detection. They mark states that signal a *pattern match* 
in the input stream  by labelling them as *acceptance states*.  

.. _fig:basic-concepts-approach-state-machine-lexer:

.. figure:: ../figures/state-machine-lexer.png
   :width: 70%
   :align: center
   
   Pattern matching deterministic finite automaton.

Figure :numref:`fig:basic-concepts-approach-state-machine-lexer` displays a DFA detecting 
the words ``nice`` and ``new``.  A double circle indicates an acceptance state.
If the letters ``n``, ``e``, ``w`` occur when the state machine is in the
initial state *0*, the state sequence 1, 5, and 6 is passed.  State 6 is an
acceptance state indicating that the pattern matched. Similarly, the 
``n``, ``i``, ``c``, ``e`` guides through 1, 2, 3, 4, where the last state
indicates a match. However, a deviating sequence such as ``n``, ``i``, ``p``
drops out in state 2, because there is no transition on ``p``.  The sequence is
a mismatch.  For the sake of precise discussions let the terms 'lexatom' and 
'lexeme' be defined as below.

Lexatom:
   A lexatom is one instance from a finite set of elements (the 'alphabet') 
   in data sequence. 

Quex introduces the term *lexatom* to distinguish the concept from closely
related terms such as *letter*, *character*, *event*, or *code unit*. It is
discussed in detail in later sections.

Lexeme:
   A lexeme [#f2]_ is a finite sequence of lexatoms.

The term *pattern* can be given a precise definition. 

Pattern:
   A pattern circumscribes a set of lexemes. It is represented as a 
   configuration of a DFA where only those lexatom sequences reach 
   an acceptance state which belong to the pattern's set of lexemes.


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

.. [#f6] Egyptian hieroglyphs also contain syllabic and alphabetic symbols.

.. [#f5] Fictive language from the Star Trek™ television show. It has been 
         been defined in several norms such as ISO 639-2 (Library of Congress) 
         and 639-3 (SIL international). Here it is metioned out of humorous intent.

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

