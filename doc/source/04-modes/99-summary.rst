..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

This chapter focussed on modes of lexical analysis as a formal description of a
specific interpretation behavior and 'language'.  Mode transitions make it
possible to switch languages during the analysis process. In C++, for example,
a ``>>`` is a-priory equivocal. It means two closing delimiters of
template specifications, or a shifting operator in statements [#f2]_.
Switching between two modes for 'template specification' and
'statement parsing' provides a straightforward solution. 

Pattern-action pairs are used to describe reactions to patterns occurring in
the input stream and event handlers are applied to determine behavior related
to miscellaneous events. Together they constitute a mode's core and they are
specified in curly brackets. *Brief actions* to specify elegantly the two main
actions of a mode, namely *token sending* and *mode transitions*. Skippers, defined in
tags before a mode's core, support the separation of the input stream into
*relevant* and *irrelevant* regions. The tag ``<counter: ...>`` customizes line and
column number counting. Another tag activates indentation counting for
*off-side rule* block delimiters.  Inheritance of modes makes it possible to reuse 
code related to common behavior across multiple derived modes. It has been
explained to what extend inheritance can be understood as an *is-a*
relationship. Elaborations on match precedence and design pitfalls, eventually,
completed the discussion on the concept of a lexical analyzer mode.

.. [#f2] In C++98, the ``>>`` as a delimiter for template specications is a 
         syntax error. In C++11, this is correct syntax :cite:`openStd:Vandevoorde`.
