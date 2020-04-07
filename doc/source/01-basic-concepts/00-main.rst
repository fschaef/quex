..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

.. _sec:basic-concepts-main:

****************
Coffee & Cookies
****************

This chapter introduces concepts and terminology. It can be read in a relaxed
manner with coffee and cookies. The following questions will be dealt with:

* :ref:`sec:basic-concepts-approach`: what is the meaning of lexical analysis
  in a wider context and how can it be implemented by automated systems? 
  
* :ref:`sec:basic-concepts-data-stream`: what are basic terms of lexical analysis
  and how does a data stream relate to a lexical analyzer engine? 

* :ref:`sec:basic-concepts-the-process`: how does lexical analysis process data
  and what is a 'token'?

* :ref:`sec:basic-concepts-work-stages`: what needs to be done to implement 
  a lexical analyser with Quex?

While it provides useful background information on all related topics, it does
not deal with functional details.  Throughout the text, the portmanteau
'*lexer*' shall stand for 'lexical analyzer', that is the engine that performs
the analysis.  

.. toctree::
   :hidden:

   01-approach.rst
   02-data-stream.rst
   03-the-process.rst
   04-work-stages.rst
   05-glossary.rst
   06-summary.rst
