.. _sec:math-elementary-compositions:

Elementary Compositions
=======================

This section explains how the set of elementary compositions is derived from an
understanding of elementary operations on DFAs.  An elementary operation shall
operate on elements present in every (non-empty) DFA: initial states and
acceptance states. An elementary operation shall not consider a DFAs structure.
A-priori no acceptance state is preferable over another, so acceptance states
are treated always as a whole.  The most neutral operation is to plug
ε-transitions between them. 

ε-Transition
    A transition triggering on no lexatom is called an ε-transition.
    As soon as a state machine activates a state with an ε-transition it
    it activates at the same time all target states of all its ε-transitions.

Clearly, adding a single ε-transition to a DFA renders it an NFA, because it
can be potentially in more than one state at a time. Any NFA, though, can be
transformed into equivalent DFA using the powerset construction
:cite:`Rabin:1959:FAD` (with the disadvantage of possibly :math:`2^n` states in
the DFA instead of :math:`n` states in the NFA).  On
this basis of discussion, elementary composition can now be defined.

Elementary Composition

   * connect *initial states* and *acceptance states* of one or more DFAs 
     via ε-transition, 

   * transform the result into a DFA via powerset construction and 
   
   * assign a specific acceptance to the concerned combined states.  

   It holds that
   
   * the set of elementary compositions is such that no composition 
     can be derived from another and
   
   * the effect on the set of matched lexemes can be determined 
     without considering particular instances of the operands.

An ε-transition between two states :math:`x` and :math:`y` means that the state
machine enters into the two states :math:`x` and :math:`y`, at the same time,
as soon as it enters state :math:`x`. Powerset construction transforms
this NFA into a DFA which maintains a distinct state at a distinct
time.  For each state combination present in the NFA, there must be a
*combined state* which carries the characteristics of all states of the
possibly concurrent state combination. Briefly, an ε-transition results
in a state which merged from the states at both ends of the transition. 

To come up with elementary compositions, the possible plug positions for
ε-transitions are investigated: from initial to initial
state, from acceptance to acceptance states, from initial to acceptance states
and from acceptance states to the initial state. An elementary composition is,
then, defined by the position of the ε-transition and the determination of
the acceptance behavior of the combined state. 

A *unary* composition plugs ε-transitions between the initial state and
acceptance states of a *single* DFA. Here, the combined state must accept,
otherwise there would be no acceptance state left and the result
would be the *empty* DFA.  A single DFA does only have one initial
state, so it cannot be connected to another initial state.
Connecting acceptance states results in a DFA that matches a set of 
lexemes which cannot be reflected upon without considering the detailed
structure of the operand.

.. _fig:re-connecting-acceptance-states:

.. figure:: ../figures/state-machine-connect-acceptance-states.svg
   :scale: 60%
   :align: center
   
   The effect of plugging ε-transitions between acceptance states.

Considering the left example in :numref:`fig:re-connecting-acceptance-states`,
where all paths to acceptance states are independent, connecting
the acceptance states is the identity operation--nothing changes.
The DFA matches on either ``a`` or ``b``. The right example,
results in a DFA that matches on ``a``, ``ab``, ``abb``, ``abbb``
etc. This already shows, that the outcome is dependent on the
operand's structure. Already with these two examples, 
the condition 'if one acceptance state lies on the path to
the other' is required as part of the operation on the set of matched 
lexemes. This violates the requirement of 
operand-independence. Therefore, it cannot be an elementary composition.

An ε-transition from the initial state of to all acceptance states is
equivalent to the union (as shown later) with ``\Nothing``. An operation
which can be derived from another elementary composition cannot be an 
elementary composition.

.. _fig:re-arbitrary-repetition:

.. figure:: ../figures/state-machine-repeated.svg
   :scale: 60%
   :align: center
   
   Arbitrary repetition by plugging an ε-transition from acceptance state
   to the initial state.

The only remaining possible unary composition is to add ε-transitions from all
acceptance states to the initial state. This result matches an *arbitrary
repetition* of all lexemes of the original DFA. This operation is also called
the *Kleene-Closure* :cite:`Hopcroft2006automata` or *free monoid
construction* :cite:`Lothaire1997combinatorics`. An example of an arbitrary
repetition of the regular expression ``abc`` is shown in 
:numref:`fig:re-arbitrary-repetition`.

Arbitrary Repetition
   The arbitrary repetition operation (Kleene Closure) on a DFA is 
   achieved, by plugging ε-transitions from its acceptance state
   to its initial state.

:numref:`tab:elementary-unary-composition` delivers a brief summary over the
rationale for *arbitrary repetition* being the only unary elementary
composition.  I:sub:`R` represent the initial state of operand :math:`R` and
A:sub:`R` represent all acceptance states.

.. _tab:elementary-unary-composition:

.. table:: Conceibable unary compositions.

   ========================================= =====================================================
    plug ε-transition                         effect
   ========================================= =====================================================
    I:sub:`R` :math:`\rightarrow` I:sub:`R`   impossible: there is only one initial state.
    A:sub:`R` :math:`\rightarrow` A:sub:`R`   impossible: operation depends on operand structure.
    I:sub:`R` :math:`\rightarrow` A:sub:`R`   not elementary: equivalent to union(\Nothing, R).
    A:sub:`R` :math:`\rightarrow` I:sub:`R`   **good**: *arbitrary repetitions.*
   ========================================= =====================================================

*Binary* compositions connect the initial state and acceptance states of two
(or more) DFAs. Connecting two initial states via ε-transition makes sense.
The ε-transition, though must be symmetric, since no initial state is preferable
over the other. Further, the combined state must accept if and only if one of
the initial states accepts. Otherwise, a potential match of ``\Nothing`` would
be lost. Intuitively, such a construction walks along the paths of both DFAs
and triggers as soon as the acceptance state of one of them is reached. The
according elementary composition is called *union*.  A union composition is
also called an *alternative*, because it matches alternatively if one of the
DFAs matches. 

Union 
    The union operation on two DFAs plugs ε-transitions between their
    initial states in both directions.

Connecting only acceptance states does not make sense as a binary composition.
Then, the DFA would not have a distinct entry point and, same as with the unary
composition, the resulting paths were are unmanageable. Also, an ε-transition
from *R*'s initial state to *S* acceptance state would result in more than one
initial state, namely the combined state of *R*s initial state and *S*'s
acceptance states and the initial state of *S*.

The only remaining elementary binary composition is to plug a ε-transitions
from the acceptance states of one DFA to the initial state of the other.  The
combined state carries the acceptance behavior of the initial state of the
second.  The resulting DFA matches all possible concatenations of lexemes
from the former and the latter.

Concatenation
    The concatenation of two DFAs consists of plugging ε-transitions from 
    a first DFAs acceptance states to the second DFAs initial state.

If the combined state was always accepting, then this composition would
actually match the union of the concatenation and the first DFA. The complete
rationale for the three elementary compositions is summarized in
:numref:`tab:elementary-unary-composition` and
:numref:`tab:elementary-binary-composition`. I:sub:`R` and I:sub:`R` represent
the initial states of *R* and *S*. A:sub:`R` and A:sub:`R` represent the
acceptance states of *R* and *S*. *Acc(X)* is true if and only if state *X*
accepts.

.. _tab:elementary-binary-composition:

.. table:: Conceivable binary compositions.

   ========================================= ==================== ===================================================
    plug ε-transition                         comb. acc.           effect
   ========================================= ==================== ===================================================
    I:sub:`R` :math:`\rightarrow` I:sub:`S`   Acc(I0) or Acc(I1)   **good**: *union*.
    A:sub:`R` :math:`\rightarrow` A:sub:`S`                        impossible: no distinct initial state. 
    I:sub:`R` :math:`\rightarrow` A:sub:`S`                        impossible: no distinct initial state
    A:sub:`R` :math:`\rightarrow` I:sub:`S`   Acc(I1)              **good**: *concatenation*.
   ========================================= ==================== ===================================================

Elementary Compositions on Singular DFAs
----------------------------------------

Concatenation
^^^^^^^^^^^^^

``\Nothing`` accept the zero-length lexeme. It is the neutral element with
respect to *concatenation* i.e.::

    (\Nothing)R == R
    R(\Nothing) == R

``\Empty`` cannot be applied to concatenation, since it has no acceptance
states and therefore, no place to dock a subsequent DFA. Concatenating
``\Universal`` with other DFA results in an expression that accepts 
anything starting or ending with the other DFA, i.e.::

    (\Universal)R = matches anything ending with 'R'
    R(\Universal) = matches anything beginning with 'R'

Concatenations of ``\Nothing`` and ``\Universal`` are subject to the 
following rules::

    \Nothing\Nothing     == \Nothing
    \Universal\Universal == \Universal

    \Nothing\Universal   == \Universal
    \Universal\Nothing   == \Universal

Union
^^^^^

The alternative/union of something with ``\Nothing`` and anything is equivalent
to an *option*, i.e.:: 

   \Nothing|R = matches if R is there, or if there is nothing.

``\Empty``, failing always to match, is the neutral element with respect to the
*union* operation, i.e.::

    \Emtpy|R == R

The union of ``\Universal`` with any other DFA is ``\Universal``, i.e.::

    \Universal|R == \Universal

Unions of ``\Nothing`` and ``\Universal`` are subject to the following rules::

       \Nothing|\Nothing       == \Nothing
       \Universal|\Universal   == \Universal

       \Nothing|\Universal     == \Universal
       \Universal|\Nothing     == \Universal


Arbitrary Repetition
^^^^^^^^^^^^^^^^^^^^

All singular DFAs are immune against arbitrary repetition, i.e.

   \Nothing*   ==  \Nothing
   \Empty*     ==  \Empty
   \Universal* ==  \Universal

``\Nothing*`` matches an arbitrary number of concatenations of the zero length
lexeme.  The length of the result is of length zero, i.e. ``\Nothing*`` is
equivalent to ``\Nothing``. ``\Empty`` always fails to match. Failing always
an arbitrary amount of times means not more than failing always and ``\Empty*`` is 
equivalent to ``\Empty``. Any repetition of a lexeme that matches ``\Universal``
is a lexeme and therefore element of ``\Universal``. Therefore ``\Universal*``
is equivalent to ``\Universal``.

Monoids
^^^^^^^

*Concatenation* applied to two DFAs, form a *monoid* :cite:`Hazewinkel1997`. That
is, concatenation of two DFAs result in a valid DFA.  Concatenation is
associative and there exists a neutral element that provides the identity
operation. With ``T`` as a regular expression, this is concluded briefly below.

    * The concatenation of two DFAs is always a DFA.

    * Associativity: ``(RS)T`` is equivalent to ``R(ST)``.

    * Identity: ``\Nothing`` provides a neutral element, i.e. ``(\Nothing)R`` and ``R(\Nothing)`` are equivalent to ``R``.

The same holds for the *union* operation.

    * The union of two DFAs is always a DFA.

    * Associativity: ``(R|S)|T`` is equivalent to ``R|(S|T)``.

    * Identity: ``\Empty`` provides a neutral element, i.e. ``\Empty|R`` and ``R|\Empty`` are equivalent to ``R``.

*Arbitrary repetition* cannot be a monoid, because it is not a binary operation. However,
for a given DFA ``R`` the composition ``R*`` delivers the *free monoid* of ``R``, i.e.
the monoid whose elements are describable as zero or more concatenations of lexemes 
matched by ``R`` itself.

.. note::

   The Kleene closure on the complete set of letters of a language 
   comprises all possible words including those that are not yet
   invented and those that do not make sense.  Applied on the nucleotide basis
   ``[GATC]``, it includes any DNA possible, those of all possibly living
   things and those beyond.  Indeed, such expressions are instances of Ian
   Stewart's 'hyperwebster' :cite:`Wapner2005pea` [#f3]_. It has commonalities
   with the concept of infinity in real numbers. Infinity plus or minus any
   real number is still infinity. When the lexemes of a hyperwebster are all
   pruned at the front or the end by any string of letters, the remaining set
   is still the original hyperwebster.

