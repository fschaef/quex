
Elementary Compositions
=======================

The following paragraphs deliver a rationale for the set of elementary
compositions consisting of  *concatenation*, *union*, and *arbitrary
repetition*. The subsequent sections explains their syntax.  

Elementary compositions operate on elements present in every (non-empty) DFA:
initial states and acceptance states. A-priori no acceptance state is
preferable over another, so acceptance states are treated always as a whole.
The most neutral operation is to plug ε-transitions between them. On this
basis, elementary composition can now be defined.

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


Considering the left example in :numref:`fig:re-connecting-acceptance-states`,
where all paths to acceptance states are independent, connecting
the acceptance states is the identity operation--nothing changes.
The DFA matches on either ``a`` or ``b``. The right example,
results in a DFA that matches on ``a``, ``ab``, ``abb``, ``abbb``
etc. This already shows, that the outcome is dependent on the
operand's structure. Namely, to describe only the two considered
cases, the condition 'of one acceptance state lies on the path to
the other' must be considered. Connecting acceptance states violates
the requirement of operand-independence. Therefore, it cannot be an
elementary composition.

An ε-transition from the initial state of to all acceptance states is
equivalent to the union (as shown below) with ``\Nothing``. So it cannot be an
elementary composition either. 

The only remaining possible unary composition is to add ε-transitions from all
acceptance states to the initial state. This result matches an *arbitrary
repetition* of all lexemes of the original DFA. 

Arbitrary Repetition
   The arbitrary repetition of *R* matches any lexeme that can be 
   described as an arbitrary amount of concatenations of lexemes 
   matching *R*, including zero concatenations.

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
   The union of two DFAs matches the superset of lexemes matched by each 
   of them.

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
   The concatenation of *R* and *S* matches any lexeme that can be described
   as a concatenation of a lexeme that matches *R* and a lexeme that 
   matches *S*.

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

Concatenation
--------------

The predominant way of composing regular expressions is concatenation.
Consequently, concatenations are expressed in the most intuitive way, namely as
a sequence.  


.. describe:: RS 

   Concatenation of *R* and *S*. 
   
Two regular expressions are concatenated by writing them in
sequence. That is ``H`` matches ``H`` and ``i`` matches ``i`` so that the
concatenated regular expression ``Hi`` matches ``Hi``. Concatenation is the
bases for matching words. In order to avoid interferences with syntactic
operators, concatenated characters can be listed in double quotes. The
following shows three example of concatenated characters.::

    \r\n             // matching DOS newline
    define           // matching keyword 'define'
    "is in"          // matches the sequence 'is in' 
    "key\tvalue"     // matching keyword 'key', tabulator, keyword 'value'

.. note::

   Syntax operators loose their meaning inside quoted string. Instead
   they represent their Unicode code point. For example, a ``[`` stands 
   for code point 91 (hex.  5B), matches against a ``[``. They do not 
   open or close character set expressions.
     
   The ANSI-C escape characters are available via ``\a``, ``\b``, ``\f``,
   ``\n``, ``\r``, ``\t``, ``\v``.  Further, there is ``\\`` which represents a
   'real' backslash and ``\"`` which represents a double quote. 
     
   The Unicode property ``\N{...}`` is also available since it results in a
   *single character*. However, other operators such as ``\P{....}`` result
   in *character sets*. They cannot be used inside quoted strings.


Concatenation Operation
    The concatenation of two DFAs *R* and *S* consist of merging the 
    acceptance states of *R* with the initial state of *S*.

Concatenation may be applied to any kind of composition.  The example in
:numref:` `  shows the concatenation of ``car`` and ``pet``.  The
resulting DFA, therefore matches ``carpet``.

Union
----^

Unions express alternative matches. A union is specified by means of a ``|`` 
(i.e. the logical or-operator in many programming languages)
between two or more regular expressions.

.. describe:: R|S 

   Union of ``R`` and ``S``. 

Union Operation
    The union operation on two DFAs *R* and *S* merges the initial states 
    of *R* and *S*.

The resulting state machine is actually an NFA, that is it may be in more
than one state at the same time. To obtain a DFA this operation must
be followed by a powerset construction :ref:`Rabin:1959:FAD`. :numref:``
shows the steps of construction of a DFA that matches ``car`` and ``cat``.

Repetition
----------

The repeated regular expression *R* match as long as the input can be described
as a concatenation of lexemes of *R*. The arbitrary repetition matches and
arbitrary number of concatenations include nothing at all. This operation is
called the *Kleene closure* :cite:`Hopcroft2006automata` or *free monoid
construction* :cite:`Lothaire1997combinatorics`.

Arbitrary Repetition Operation
    The arbitrary repetition of a DFA *R* merges its own acceptance state
    with its initial state.

As with the union operation, the general result is an NFA and is followed by a
powerset constuction to obtain a DFA. :numref:`` shows the steps of
construction of a DFA that an arbitrary repetition of ``otto``. Arbitrary
repetition is expressed with the ``*`` following the expression to be
repeated.

.. describe:: R*

   Arbitrary repetition of *R*.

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

Derived Compositions
--------------------

In practical applications, repetitions are often restricted with respect to
their number. Since the Kleene closure matches the lexeme of zero length, it
could actually stall a lexical analyzer while matching nothing and not
preceding forward in the input stream.  The *Kleene plus operation* heals this
propblem of the Kleene closure by not matching the lexeme of zero length. The
syntactic means is the ``+`` operator.

.. describe:: R+ 

    *One* or more number of repetitions of lexemes matching ``R``. 

The operation of one or arbitrary operations is actually, the concatenation
of ``R`` and ``R*``. Restricting the minimum or maximum amount of repetitions
is accomplished with ranges in ``{`` and ``}`` brackets.

.. describe:: R{2,5} 

    Two to five concatenations of lexemes matching ``R``.

.. describe:: R{2,} 

    Two or more repetitions of lexemes matching ``R``.

.. describe:: R{4} 

    Four concatenations of lexemes matching ``R``.

From the three expressions above, actually only the second one ``R{2,}``
implies an arbitrary repetition. The other two are shorthands for a finite
number of repeated concatenations. The optional match is expressed with 
the suffix ``?``.

.. describe:: R? 

    *zero* or *one* lexeme matching ``R``.

Practically, this is the union of the regular expression matching the
lexeme of zero length and ``R``.

.. describe:: R? 

    *zero* or *one* ``R``, i.e. ``R`` is optional. 

Singular DFAs and Elementary Operations
---------------------------------------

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

Grouping
--------

Precedence can be overwritten by explicit grouping of operations using 
``(`` and ``)`` brackets. 

.. describe:: (R) 

    Grouping ensuring that what is inside the brackets is evaluated before
    what surrounds it.

.. note::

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

    *Arbitrary repetition* cannot be a monoid, because it is not a binary operation.

