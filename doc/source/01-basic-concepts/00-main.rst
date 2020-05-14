..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

.. _sec:basic-concepts-main:

****************
Coffee & Cookies
****************

This chapter provides background information on lexical structures, introduces
basic concepts and sheds some light on the process of lexical analysis and how
it is implemented. The following questions will be dealt with:

* :ref:`sec:basic-concepts-approach`: what are lexical structures
  what is the approach to interpret them? 
  
* :ref:`sec:basic-concepts-data-stream`: what is a 'lexatom' and what are
  the surrounding concepts and terms? 

* :ref:`sec:basic-concepts-the-process`: how does lexical analysis process data
  and what is a 'token'?

* :ref:`sec:basic-concepts-work-stages`: how can one build a lexical analyzer?

The chapter starts with general reflections on lexical structures with few
relevance for practical applications. The practical relevance of topics 
treated in the sections of this chapter increase gradually. The last
section, finally, puts the reader in a position to understand the basic
structure of a lexical analyzer description file. 

.. toctree::
   :hidden:

   01-approach.rst
   02-data-stream.rst
   03-the-process.rst
   04-work-stages.rst
   05-number-format.rst
   06-top-level.rst
   07-summary.rst
