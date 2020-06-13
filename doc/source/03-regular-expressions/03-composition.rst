
Composition
-----------

Composition generates new regular expressions from elementary regular
expressions and other compositions. Let *R* and *S* be two regular 
expressions. Then, the means of composition can be defined as follows.

Concatenation
   The concatenation of *R* and *S* matches any lexeme that can be described
   as a concatenation of a lexeme that matches *R* and a lexeme that 
   matches *S*.

Union
   The union of a set of regular expression matches all lexemes of all 
   given regular expressions.

Arbitrary Repetition
   The arbitrary repetition of *R* matches any lexeme that can be 
   described as an arbitrary amount of concatenations of lexemes 
   matching *R*, including zero concatenations.
   
Restricted repetitions with respect to their minimum or maximum number 
are, actually, compositions that include concatenations.  The following
sections discuss how the three composition operations correspond to three
elementary ways to connect operations between initial and acceptance states. 


Concatenation
^^^^^^^^^^^^^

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
^^^^^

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
^^^^^^^^^^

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
^^^^^^^^^^^^^^^^^^^^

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


Grouping
^^^^^^^^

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

