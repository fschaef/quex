..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

Coffee & Cookies
****************

This chapter introduces concepts and terminology. It can be read in a relaxed
manner with coffee and cookies. While it provides useful background information
on all related topics, it does not deal with functional details.  The first
section talks about lexical analysis and views it in a greater context of
communication.  It elaborates on the applied approach, namely state machines.
The second section defines the terms '*lexeme*' and '*lexatom*' as they are
important for detailed discussions.  In the third section the presents the
design of the *input* process, i.e. how data is received.  The third section
discusses a lexer's *output*, i.e. tokens.  The last section explains how to
model the behavior of how tokens are produced from data in so called *modes*.

Throughout the text, the portmanteau '*lexer*' shall stand for 'lexical
analyzer', that is the program that performs the analysis.  When this text
talks about the *reader*, it actually addresses *you*.

.. toctree::

   01-approach.rst
   02-data-stream.rst
   the-process.rst
   03-input.rst
   04-output.rst
   05-modes.rst
   06-glossary.rst
   06-summary.rst
