``\Universe`` enables compositions of special properties for a given DFA ``R``.

.. describe:: R(\Universe)

    matches anything beginning with a lexeme matched by ``R``.

.. describe:: (\Universe)R

    matches anything ending with a lexeme matched by ``R``.

.. describe:: (\Universe)R(\Universe)

    matches anything containing a lexeme matched by ``R`` as a subsequence.

Universal Frame
    A *universal frame* with respect to a DFA *R* is one of three 
    concatenation sequences where ``\Universe`` borders or surrounds *R*:

    * left:   ``R(\Universe)``
    * right:  ``(\Universe)R``
    * middle: ``(\Universe)R(\Universe)`` 

The three universal frames have special properties with respect to
the elementary compositions and with respect to complement. These
properties are discussed in :numref:`sec:TODO`.

\End{RU  R} == R
\End{UR  R} == UR
\End{URU R} == UR


Immuity with respect to union with R
(UR)|R = UR
(RU)|R = RU
(URU)|R = URU

Immuity with respect to left and right concatenation of R
(UR)R = UR
R(UR) = UR
(RU)R = RU
R(RU) = RU
(URU)R = URU
R(URU) = URU

Immuity with respect to arbitrary repetition
(UR)*  = UR
(RU)*  = RU
(URU)* = URU

Anything matched by UR is matched by (UR)*, so (UR)* matches a 
superset of UR. Anything matched by UR is also matched by (UR)*,
so UR matches a superset of (UR)*. Two sets which are mutual supersets
must be identical. Thus (UR)* is equivalent to UR.

Not(URU) = not(R)*

