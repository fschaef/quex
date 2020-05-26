..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

******
Syntax
******

This chapter introduces the basic syntax used to specify a lexical analyzer. 

* :ref:`sec:syntax-number-format` shows the different way to specify a number.

* :ref:`ref:syntax-top-level` talks about the top-level sections in an input file.
  
* :ref:`sec:syntax-regular-expressions-basic` introduces elementary regular 
  expressions to specify single lexatom and lexatom sets matches.

* :ref:`sec:syntax-regular-expressions` explains how patterns are described in terms
  of regular expressions.

In the following, abbreviations are used for generated classes and types.
``LEXATOM`` shall represent the type which carries a lexatom.  ``LEXER`` shall
represent the generated lexical analyzer class.  ``MODE`` is the base class of
all generated modes.  ``SIZE`` is the type used to represent sizes (e.g.
``size_t`` in C99).

.. toctree::
   :hidden:

   01-number-format.rst
   02-top-level.rst
   03-regular-expressions/00-main.rst
   04-summary.rst

