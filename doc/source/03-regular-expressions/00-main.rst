..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

.. _sec:syntax-regular-expressions:

*******************
Regular Expressions
*******************

Patterns and their according DFAs are specified in terms of regular expressions
:cite:`Friedl2006mastering`.  The syntax follows a scheme that has been
popularized by the tool 'lex' :cite:`Lesk1975lex`. It includes elements of
*extended POSIX regular expressions* :cite:`Spencer1994regex` and POSIX bracket
expressions. Additionally provides commands  to access the *Unicode Properties*
database [#f1]_\ , to define *fuzzy matching* :cite:`Astrain2006fuzzy` based
on an *edit distance* :cite:`Bille2005survey` from a nominal pattern, and to
define patterns in DNA and RNA.



.. toctree::
   
    01-elementary-re.rst
    02-singular-dfas.rst
    03-elementary-compositions.rst
    04-derived-compositions.rst
    04-elementary-commonality.rst
    04-modifications.rst
    05-edit-distance.rst
    03-unicode-properties.rst
    04-context.rst
    06-summary.rst


.. rubric:: Footnotes

.. [#f1] The syntax used follows *Unicode Regular Expressions* (Unicode UTR #18) 
         only partly.

