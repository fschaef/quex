
Elementary Compositions
=======================

This section explains the syntax of the three elementary compositions, as the
are *concatenation*, *union*, and *arbitrary repetition*.  The rationale for
these compositions being elementary is given in
:numref:`sec:math-elementary-compositions`. For the following, let *R* and *S*
be two DFAs, respectively the regular expression by which they are described.

Concatenation
--------------

The predominant way of composing regular expressions is concatenation.
Consequently, concatenations are expressed in the most intuitive way, namely as
a sequence.  


.. describe:: RS 

   Concatenation of *R* and *S*. 
   
Two regular expressions are concatenated by writing them in sequence. That is
``H`` matches ``H`` and ``i`` matches ``i`` so that the concatenated regular
expression ``Hi`` matches ``Hi``. Concatenation is the bases for matching
words. In order to avoid interferences with syntactic operators, concatenated
characters can be listed in double quotes. The following shows three example of
concatenated characters.::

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


Concatenation
   The concatenation of *R* and *S* matches any lexeme that can be described
   as a concatenation of a lexeme that matches *R* and a lexeme that 
   matches *S*.

Concatenation may be applied to any kind of composition.  The example in
:numref:`fig:re-concatenation`  shows the concatenation of ``car`` and ``pet``.  The
resulting DFA, therefore matches ``carpet``.

.. _fig:re-concatenation:

.. figure:: ../figures/state-machine-concatenation.svg
   :scale: 60%
   :align: center
   
   Union composition on the DFAs for ``car`` and ``cat``.


Union
----- 

Unions express alternative matches. A union is specified by means of a ``|`` 
(i.e. the logical or-operator in many programming languages)
between two or more regular expressions.

.. describe:: R|S 

   Union of ``R`` and ``S``. 

Union
   The union of two DFAs matches the superset of lexemes matched by each 
   of them.

The resulting state machine is actually an NFA, that is it may be in more than
one state at the same time. To obtain a DFA this operation must be followed by
a powerset construction :ref:`Rabin:1959:FAD`. :numref:`re-union` shows
the steps of construction of a DFA that matches the union of ``car`` and
``cat``.

.. _fig:re-union:

.. figure:: ../figures/state-machine-union.svg
   :scale: 60%
   :align: center
   
   Union composition on the DFAs for ``car`` and ``cat``.


Repetition
----------

The repeated regular expression *R* match as long as the input can be described
as a concatenation of lexemes of *R*. The arbitrary repetition matches and
arbitrary number of concatenations include nothing at all. 

Arbitrary Repetition
    The arbitrary repetition of a DFA (Kleene Closure) matches an arbitrary 
    number of concatenation of lexemes matched by the original DFA.

.. _fig:re-kleene:

.. figure:: ../figures/state-machine-kleene.svg
   :scale: 60%
   :align: center
   
   Arbitrary repetition of a DFA matching ``abc``.

As with the union operation, the general result is an NFA and is followed by a
powerset constuction to obtain a DFA. :numref:`re-kleene` how a DFA matching
``abc`` is transformed into a DFA matching the empty lexeme, ``abc``,
``abcabc``, ``abcabcabc`` etc.  Arbitrary repetition is expressed with the
``*`` following the expression to be repeated.

.. describe:: R*

   Arbitrary repetition of *R*.

Grouping
--------

Precedence can be overwritten by explicit grouping of operations using 
``(`` and ``)`` brackets. 

.. describe:: (R) 

    Grouping ensuring that what is inside the brackets is evaluated before
    what surrounds it.
Derived Compositions
====================

Elementary compositions enable the definition of more complex and more
practical operations. A fixed number of concatenations of the same DFA
may be manually written as::

     RRRRRRRR

which matches if and only if there are eight adjacent lexemes matched by ``R``.
The shorthand for ``n`` repeated concatenations is

.. describe:: R{n} 

    With ``n`` being an integer greater or equal zero, the expression matches 
    exactly ``n`` concatenations of lexemes matched by ``R``.

.. describe:: R{n,m} 

    With ``n`` and ``m`` being integers greater or equal zero, the expression matches 
    ``n`` to ``m`` (including ``m``) concatenations of lexemes matched by ``R``.
    It is a shorthand for the *union* of all ``R{i}`` with ``i`` iterating from ``n`` 
    to ``m``.
    
In general, a restriction on the number of repetitions is accomplished with
ranges in ``{`` and ``}`` brackets.  In practical applications, repetitions are
often restricted with respect to their number. While the Kleene closure also
matches the lexeme of zero length, the *Kleene plus operation* requires at
least one repetition to match.

.. describe:: R+ 

    The Kleene plus operation. It matches an arbitrary number of repetitions of 
    what is matched by ``R`` but not zero repetitions. It is a shorthand
    for the *concatenation* of ``R`` and ``R*``. 

The minimum number of repetitions can also be restricted by integers 
greater than one.

.. describe:: R{n,} 

    With ``n`` being an integer greater or equal zero, matches an arbitrary
    number of repetitions of what is matched by ``R`` but not less than ``n``
    number of repetitions. It is a shorthand for the *concatenation* of
    ``R{n}`` and ``R*``. 

Zero or one repetition are called *optional* expressions and their
syntax is the ``?`` suffix.

.. describe:: R? 

    Matches *zero* or *one* occurrence of what matches ``R``. It is 
    a shortand for the *union* of ``\Nothing`` and ``R``.


