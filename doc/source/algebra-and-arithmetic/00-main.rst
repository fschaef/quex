..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

DFA Algebra and Arithmetic
==========================

This chapter introduces advanced operations on DFAs. An *algebraic structure*
based on operations of union, intersection, complement, as well as the
universal and empty DFA is presented in the first section. *Filter* operations
restrict the set of lexemes matched by a DFA based on another DFA. *Prune*
operations prune the lexemes (not the set) matched by a DFA.

.. toctree::

    dangerous-trailing-context.rst
    match-filtering.rst
    re-algebra.rst
    re-cut.rst
    re-other-operations.rst
    self-repetitiveness.rst
    stem-and-branches.rst
