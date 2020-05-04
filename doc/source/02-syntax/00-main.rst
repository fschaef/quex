..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

******
Syntax
******

Quex generates lexers based on specifications expressed in formal input
language. This chapter discusses the subjects below.

* :ref:`sec:basic-concepts-approach`: what are lexical structures
  what is the approach to interpret them? 
  
* :ref:`sec:basic-concepts-data-stream`: what is a 'lexatom' and what are
  the surrounding concepts and terms? 

* :ref:`sec:basic-concepts-the-process`: how does lexical analysis process data
  and what is a 'token'?

* :ref:`sec:basic-concepts-work-stages`: how can one build a lexical analyzer?

For the following discussion the term 'class' represents a class in C++ and a
struct in C. In C, new operators, constructors and destructors are actual
functions which must be called explicitly.

.. toctree::

   01-glossary.rst
   01-top-level.rst
   02-number-format.rst
   03-token-id-definition.rst
   04-summary.rst

