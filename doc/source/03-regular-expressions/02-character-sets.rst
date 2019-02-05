..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

.. _sec:re-character-sets:

Character Set Expressions
==========================

Character set expressions select, filter and or combine character ranges
conveniently. The character set expression ``[:alpha:]``, for example, matches
all Latin letters, i.e.  all Unicode code points from from `a` (0x61) to `z`
(0x7a) and `A` (0x41) to `Z` (0x5A). It is part of the set of POSIX bracket
expressions :ref:`Burns2001real` which are listed below.  Further, this section
explains how sets can be generated from other sets via the operations *union*,
*intersection*, *difference*, and *complement*. A character set expression is
enclosed in between ``[:`` which opens the expression and ``:]`` which ends it.
The result of any operation performed inside these brackets is a character set.

POSIX bracket expressions are basically convenient shortcuts which abstract the
details of their correspondent characters ranges.  The expressions and
what they stand for are shown in table :ref:`table:bracket-expressions`.

.. _table:bracket-expressions:

.. table::

    ==============  =================================  =====================================
    Expression      Meaning                            Related Regular Expression
    ==============  =================================  =====================================
    ``[:alnum:]``    Alphanumeric characters           ``[A-Za-z0-9]``                          
    ``[:alpha:]``    Alphabetic characters             ``[A-Za-z]``                             
    ``[:blank:]``    Space and tab                     ``[ \t]``                                
    ``[:cntrl:]``    Control characters                ``[\x00-\x1F\x7F]``                      
    ``[:digit:]``    Digits                            ``[0-9]``                                
    ``[:graph:]``    Visible characters                ``[\x21-\x7E]``                          
    ``[:lower:]``    Lowercase letters                 ``[a-z]``                                
    ``[:print:]``    Visible characters and spaces     ``[\x20-\x7E]``                          
    ``[:punct:]``    Punctuation characters            ``[!"#$%&'()*+,-./:;?@[\\\]_`{|}~]`` 
    ``[:space:]``    White space characters            ``[ \t\r\n\v\f]``                        
    ``[:upper:]``    Uppercase letters                 ``[A-Z]``                                
    ``[:xdigit:]``   Hexadecimal digits                ``[A-Fa-f0-9]``                          
    ==============  =================================  =====================================

POSIX bracket expressions are only concerned with the ASCII subset of Unicode
code points. This makes them impractical for a usage beyond the context of
English.  More sophisticated property processing can be achieved by Unicode
property expressions as explained in section :ref:`sec:ucs-properties` [#f1]_. 

Character set expressions may be processed by operations that correspond to the
*algebra of sets* :cite:`Quine1969set`:w , i.e. there are the three operations
``union``, ``intersection``, and ``complement``, as well as  the derived
``difference`` operation.  Their syntax is shown table
:ref:`table:character-set-operations`. 

.. _table:character-set-operations:

.. table::

    ===============================  =====================================================
    Syntax                           Example
    ===============================  =====================================================
    ``union(A0, A1, ...)``            ``union([a-z], [A-Z]) = [a-zA-Z]``
    ``intersection(A0, A1, ...)``     ``intersection([0-9], [4-5]) = [4-5]`` 
    ``complement(A0, A1, ...)``       ``complement([\x40-\5A]) = [\x00-\x3F\x5B-\U12FFFF]`` 
    ``difference(A, B0, B1, ...)``    ``difference([0-9], [4-5]) = [0-36-9]``
    ===============================  =====================================================

A ``union`` expression generates the union of all sets mentioned inside the
brackets.  An ``intersection`` expression results in the intersection of all
sets mentioned. The ``complement`` builds the complementary set of the union of
all mentioned sets. That is, the result is a set of characters which do not
occur in any the given set.  The difference between one set and another can be
computed via the ``difference`` function. Contrary to the ``union`` and
``intersection`` expressions, the arguments to ``difference`` may not be listed
arbitrarily-- ``difference(A, B)`` is not equal to ``difference(B, A)``.  The
``difference`` determines the difference between the first mentioned set and
all following arguments. 

At first glance, it seems unnatural to allow argument lists of arbitrary length
as arguments to ``complement`` and ``difference``. This choice, though, has
been made for the sake of convenience, to spare the user a ``union``
expression, in case that multiple sets are concerned.

A similar functionality to the character set algebra is provided by algebraic
functions on DFAs, as shown later in :ref:`sec_dfa_algebra` [#f2]_. The latter
are much more powerful than the character set related functions. However, they
relate to operations on sets of lexemes which are much more difficult to 
reflect on than the simple functions related algebra on numerical sets.

.. note::

    The ``difference`` and ``intersection`` operation can be used conveniently
    for filtering. For example

    .. code-block:: cpp

      [: difference(\P{Script=Greek}, \G{Nd}, \G{Lowercase_Letter}) :]

    results in the set of Greek characters except the digits and except the
    lowercase letters. To allow only the numbers from the Arabic code block
    ``intersection`` can be used as follows:

    .. code-block:: cpp

      [: intersection(\P{Block=Arabic}, \G{Nd}) :]

The result of character set expressions is not always easy to foresee. Using
Quex's command line functionality to display the results of regular expressions
may provide more insight into the result of an operation. For example, the
following command line displays what characters remain if the numbers and
lowercase letters are taken out of the set of Greek letters.

.. code-block:: bash

   > quex --set-by-expression 'difference(\P{Script=Greek}, \G{Nd}, \G{Lowercase_Letter})'

The command line query feature is discussed in chapter
:ref:`sec:command-line-queries`.  

.. rubric:: Footnotes

   [#f1] In particular, the following expressions are preferable over the POSIX
         expressions in practical applications of a broader range: 
         ``\P{ID_Start}`` for the character set with which identifiers start, 
         ``\P{ID_Continue}`` for the character set on that identifiers continue, 
         ``\P{Hex_Digit}`` for hexadecimal digits, ``\P{White_Space}`` for all 
         kinds of whitespace, and ``\G{Nd}`` for numbers.

   [#f2] The algebra on character sets can be considered as a projection of
         the algebra on DFAs, which is discussed in section :ref:`sec_dfa_algebra`.
         That is, assume the subset of DFAs that consist solely of an initial state 
         and an acceptance state reached by a character set. Applying DFA operations 
         of union, intersection, difference, and complementation delivers a DFA 
         with a state transition on a character set that is equal to the character 
         set produced algebraic operations.
