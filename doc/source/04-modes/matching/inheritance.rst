Inheritance
===========

Inheritance has been introduced with the programming language SIMULA
:cite:`Nygaard1978development` and popularized by C++
:cite:`Ekendahl2006hardware`, :cite:`Stroustrup1994design`.  It describes a
relation between two classes which maintain an uni-directional 'is-a'
relationship [#f1]_. For example, the set of cars and the set of vehicles: Any
car is a vehicle, but not vice versa. In that sense, cars inherit general
properties of vehicles, such as having a position, a speed and an acceleration.
But a car has properties that not all vehicles have in common such as a motor
or wheels. 

Deriving from a base expresses commonality.  Once a motor bike, an air plain, a
ship, a satellite, and or space craft is understood as being derived from
vehicle, it is no longer necessary to define for them the properties of
position, velocity, and acceleration. The fact that they have separate names
indicates that each derived type has properties that express *speciality*.

Inheritance for modes does not comprise *subtyping* :cite:`Cook1989inheritance`
as it does not provide *polymorphism*.  That is, if a mode 'A1' inherits from
mode 'A', then 'A1' is not expected to play seamlessly the role of 'A'. 

Inheritance lets a set of derived modes share characteristics in a base mode.
The following subsections elaborate on inheritance rules of those
characteristics, namely: pattern-action pairs, incidence handlers, skippers,
entry- and exit- permissions, and counters. Let the base mode be called 'BASE'
and the derived mode 'DERIVED'. 


*Pattern-Action Pairs*

Mode 'DERIVED' inherits, i.e. receives, all patter-action pairs of 'BASE'.  The
pattern-action pairs of 'BASE' have a higher precedence than those of 'DERIVED'
[#f2]_.    If the exact same pattern appears in 'BASE' and 'DERIVED' an error
is issued.  The same is true, if the exact same pattern appears in multiple
base modes.

.. code-block:: cpp

   mode BASE           { [a-z]+ => QUEX_TKN_IDENTIFIER(Lexeme); }
   mode DERIVED : BASE { [0-9]+ => QUEX_TKN_NUMBER(Lexeme); }

In the example above, mode ``BASE`` matches only identifiers. The derived
class ``DERIVED`` matches identifiers and numbers.

.. sec:incidence-handlers

*Event Handlers*

Event handlers are *distinct*. If an event handler was the aggregation of
handlers shattered in some base modes, the resulting code would hardly be
transparent. If an event handler could overwrite another event handler, the
derived mode would behave differently from what is expected from its base.  The
only possible conclusion is to impose that event handlers cannot be specified
twice in an inheritance hierarchy.  

When a derived mode should inhibit a special implementation of an event 
handler which has already been defined in a base class, this indicates the 
need for a redesign of the mode hierarchy. In the example below, all
modes ``A``, ``B``, and ``C`` are derived from ``BASE``. However, ``C``
requires a modified ``on_failure`` handler, which it cannot.

.. code-block:: cpp

   mode BASE     { ... on_failure { /* do something */ } ... }
   mode A : BASE { ... /* inherit BASE's on_failure */ } ... }
   mode B : BASE { ... /* inherit BASE's on_failure */ } ... }
   mode C : BASE { ... on_failure { /* do something else */ } ... } // ERROR!

To solve this situation, the base modes may be split in a way so that ``C``
shares all commonalities, except for the ``on_failure`` handler.  An auxiliary
mode, ``BASE_2`` behaves like ``BASE`` but has the ``on_failure`` handler which
is required by ``A`` and ``B``.

.. code-block:: cpp

   mode BASE          { ... }
   mode BASE_2 : BASE { ... on_failure { /* do something */ } ... }
   mode A : BASE_2    { ... /* inherit BASE_2's on_failure */ } ... }
   mode B : BASE_2    { ... /* inherit BASE_2's on_failure */ } ... }
   mode C : BASE      { ... on_failure { /* do something else */ } ... } // OK!

*Skippers*

Skippers are by their nature *aggregative*. In a single mode any number of
skipper definitions may occur. Adding skippers in a derived mode only *adds*
behavior to what is expected from the base mode.

*Entry- and Exit-Permissions*

The tags ``<entry: ...>`` and ``<exit: ...>`` let the user make guarded
promises about from where an to where mode transitions may happen. This way a
mode transition graph can be depicted easily.  Entry permissions are inherited.
If a mode allows the entry from a mode ``BASE``, it is allowed for any derived
mode of ``BASE``.

.. code-block:: cpp

   mode A : <entry: BASE> { ... }
   mode BASE              { "go" => GOTO(A); } // OK! A allows BASE
   mode DERIVED : BASE    { "go" => GOTO(A); } // OK! DERIVED 'is-a' BASE

Exit permissions are not inherited. When a mode transits to another mode,
it is precisely known what 'language' is to be interpreted, i.e. what the 
concrete mode is to be entered. There is no need to soften then condition
and include derived modes.

.. code-block:: cpp

   mode BASE             { ... } 
   mode DERIVED : BASE   { ... } 
   mode A : <exit: BASE> { 
       "go"    => GOTO(BASE);    // OK! A allows exit to base.
       "sneak" => GOTO(DERIVED); // BAD! DERIVED is not mentioned explicitly.
   } 

The list of modes in the entry/exit specifiers behave as follows upon inheritance.

.. Entry permissions:: *exclusively*

   Entry permissions of base modes are irrelevant for a derived mode.  This
   way, a glance at a mode definition is enough to perceive from where a mode
   can be entered--the underlying mode hierarchy does not have to be reflected. 
   The specification 

   .. code-block:: cpp

       mode BASE    : <entry: A>      { ... /* BASE mode content */ ... }
       mode DERIVED : <entry: B> BASE { ... /* DERIVED mode content */ ... }

   is equivalent to

   .. code-block:: cpp

       mode DERIVED : <entry: B> { 
           ... /* BASE mode content */ ... 
           ... /* DERIVED mode content */ ... 
       }

   The set of entry modes from where a derived mode can be entered *excludes*
   the entry modes specified in its base modes. Thus, in the example above
   the following cannot work.

   .. code-block:: cpp

       mode A { "go" => GOTO(DERIVED); } // BAD! DERIVED does not know about A

.. Exit permissions:: *inclusively*

   A derived mode inhabits actions from all of its base modes. These actions may
   contain transitions to other modes. A derived mode cannot possibly constrain
   those. The mode specification below

   .. code-block:: cpp

       mode BASE    : <exit: A>      { "go"  => GOTO(A); }
       mode DERIVED : <exit: B> BASE { "run" => GOTO(B); }

   is equivalent to

   .. code-block:: cpp

       mode DERIVED : <exit: A B> { 
           "go"  => GOTO(A); 
           "run" => GOTO(B); 
       }

   The set of admissible exit modes to which a derived mode can transit
   *includes* the exit modes specified in its base modes.  

*Counters*

Counters are unique characteristics, if they are defined explicitly. It would
be counter-intuitive if to consider 'DERIVED' being some kind of 'BASE' while
it counts lines and columns differently.  If 'DERIVED' and 'BASE' define
counter schemes explicitly, then an error is issued.  The same is true, if two
base modes define a counter scheme.

*Summary*

The introduced rules mainly maintain the 'is-a' relationship between 'DERIVED'
and 'BASE'. The inheritance rules are listed in table :ref:`table:inheritance`.
If inheritance cannot be applied because of these rules, it is a signal for the
need to redesign the mode structure. 

.. _table:inheritance:

.. table:: Inheritance Rules

    +------------------------+-------------------+
    | Characteristic         | Inheritance Rule  |
    +========================+===================+
    | Pattern-Action Pairs   | overwrite         |
    +------------------------+-------------------+
    | Entry-Permission       | overwrite         |
    +------------------------+-------------------+
    | Exit-Permission        | aggregation       |
    +------------------------+-------------------+
    | Skippers               | aggregation       |
    +------------------------+-------------------+
    | Event Handlers         | distinct          |
    +------------------------+-------------------+
    | Indentation Handler    | distinct          |
    +------------------------+-------------------+
    | Counters               | distinct          |
    +------------------------+-------------------+

If a mode solely serves as a definition of commonality for derived modes, then
there is no need to generate code for it. The mode itself will never be
entered. The redundant code generation can be avoided by means of the
``<inheritable: OPTION>`` tag. The ``OPTION`` can be one of the three

   * ``yes``: The mode can be used as base mode and it is also implemented.  This is the default setting. 

   * ``only``: The mode can only serve as a base mode. It is *not* implemented.

   * ``no``: The *cannot* serve as a base mode, but it is implemented.

.. note::

    A first approach to mode structure redesign in case of obstructed
    inheritance is the base mode split.  If mode 'DERIVED' needs something from
    'BASE', but it cannot derive from it, then 'BASE' may be split into two
    modes: 'BASE_CORE' which contains what 'DERIVED' requires. A second mode
    'BASE' may inherit from 'BASE_CORE' and implement what is missing from the
    original 'BASE' mode.  Then 'DERIVED' can inherit 'BASE_CORE'.

    For example, let 'BASE' implement a skipper that all modes shall share and
    handlers for ``on_failure`` and ``on_end_of_stream``. Mode 'DERIVED' might
    want to send a different termination token. This is impossible for a
    derived mode (see section :ref:`sec:incidence-handlers`).

    .. code-block:: cpp

       mode BASE : <skip: [ \t\n]+> {
           on_failure       => QUEX_TKN_FAILURE();
           on_end_of_stream => QUEX_TKN_TERMINATION();
       }

    If the base mode splits, it is still available for other modes as a base
    for derivation. However, a lighter version of it can be the base mode for
    'DERIVED' if there was no ``on_end_of_stream`` handler. The mode split is
    then implemented as

    .. code-block:: cpp

       mode BASE_CORE : <skip: [ \t\n]+> {
           on_failure => QUEX_TKN_FAILURE();
       }

       mode BASE : BASE_CORE {
           on_end_of_stream => QUEX_TKN_TERMINATION();
       }

    With the base modes split, 'DERIVED' can now be properly placed into the
    mode hierarchy--maximizing code reuse and displaying levels of
    generalization.


--------------------
Multiple Inheritance
--------------------

Multiple inheritance :cite:`Meyer1988object`, i.e. the derivation from more
than one base mode, is permitted. If modes were only to inherit one base mode,
then the pattern position, and therefore its precedence, would be trivial to
determine. Base mode patterns can be imagined to be pasted in front of the
current mode's patterns. Repeating this results in a linear chain of patterns.
Multiple inheritance, though, results in a mode tree. The mechanism to align
mode characteristics in multiple inheritance scenarios is discussed in the
subsequent paragraphs. 

Let the term 'sibling modes' mean a set of modes that appear on the same level
of inheritance.  The sequence of collecting mode characteristics in a mode tree
is controlled by the following rules:

    #. The precedence of sibling modes depends on the sequence that
       they are specified.

    #. Base modes have precedence over sibling modes. 
       
    #. No mode is treated twice.

To investigate those principles the following example of a mode structure may
be considered, where a mode 'A' is constructed from a complex inheritance tree. 

.. code-block:: cpp

    mode A : B, C     { [a-z]{1,9} => T_A(Lexeme); }
    mode B : D, E     { [a-z]{1,5} => T_B(Lexeme); }
    mode D : H        { [a-z]{1,2} => T_D(Lexeme); }
    mode H            { [a-z]{1,1} => T_H(Lexeme); }
    mode C : E, F, G  { [a-z]{1,8} => T_C(Lexeme); }
    mode G            { [a-z]{1,7} => T_G(Lexeme); }
    mode F            { [a-z]{1,6} => T_F(Lexeme); }
    mode E : I,       { [a-z]{1,4} => T_E(Lexeme); }
    mode I            { [a-z]{1,3} => T_I(Lexeme); }

The inheritance tree is displayed in :ref:`fig:multiple-inheritance`. The
letters in the boxes name the modes and the numbers at their right bottom edges
indicate the mode's precedence. According to rule 1, the base mode 'B' has a
higher precedence then 'C', because it is mentioned before it in the
definition. According to rule 2, base modes are considered before sibling
modes. Thus, one dives first into the direction of 'B'. Following these rules,
finally, mode 'H' is reached which is the first mode to be considered. Its
patterns have the highest precedence.  'H' has no sibling, so one goes up in
the hierarchy. 'D' has the second highest precedence. One level up, mode 'B' is
reached where 'D' has the sibling 'E'.  Diving down the 'E' branch one reaches
'I', which has the third highest precedence, etc.

.. _fig:multiple-inheritance:

.. image:: ../figures/mode-multiple-inheritance.*
   :align: center
   :alt:   Multiple inheritance mode structure.

Multiple inheritance implies the potential of the *diamond problem*
:cite:`Taivalsaari1996notion`.  In figure :ref:`fig:multiple-inheritance` the
modes 'A', 'B', 'C', and 'E' constitute such a 'diamond'. It is potentially
unclear whether 'E' is preceded by 'B' or by 'C' and if 'B' comes before 'C' or
vice versa. With the aforementioned three rules, however, this problem is
solved. 'B' is mentioned before 'C'. Diving down on 'B' one reaches 'E'. 
Then, elements of 'B' are collected. Next, one dives down the sibling 'C' but
reaches 'E' which by rule 3 cannot be considered any more. It remains to
collect the content of 'C' before collecting the content of 'A'. Thus, from the
contents of the modes 'A', 'B', 'C', and 'E', the content of 'E' has the highest
precedence, then that of 'B', then that of 'C', and then that of 'A'.

In any case, is is advisable when working with multiple inheritance, to have a
look at the documentation string that is produced produces about the
pattern-action pairs in the generated engine source file. The aforementioned
example caused quex to produce the following documentation::

    /* MODE A:
     ...
     *     PATTERN-ACTION PAIRS:
     *       ( 75) H: [a-z]{1,1}
     *       ( 76) D: [a-z]{1,2}
     *       ( 77) I: [a-z]{1,3}
     *       ( 78) E: [a-z]{1,4}
     *       ( 79) B: [a-z]{1,5}
     *       ( 80) F: [a-z]{1,6}
     *       ( 81) G: [a-z]{1,7}
     *       ( 82) C: [a-z]{1,8}
     *       ( 83) A: [a-z]{1,9}
     ...

The first column of the table gives the index that was created for the pattern.
It is an expression of precedence.  The second column tells from what mode the
pattern was inherited and the third column displays the pattern itself.

.. rubric:: Footnotes

.. [#f1] An 'is-a' relationship implements the *Liskov Substitution Principle*
        :cite:`Liskov1987KAD`. That is, let S be a subtype of T. Then, if a property is
        true for all elements in T, then the property must also be be true for all
        elements in S.

.. [#f2] See also the discussion on match precedence :ref:`sec_match_precedence`.
