..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

This chapter focussed on modes of lexical analysis as a formal description of a
specific interpretation behavior. Pattern-action pairs are used to describe
reactions to patterns occurring in the input stream and event handlers are
applied to determine behavior related to miscellaneous events. Together they
constitute a mode's core and they are specified in curly brackets. It has been
shown how *brief actions* can be used to specify *token sending* and *mode
transitions*. Skippers, defined in tags before a mode's core, support the
separation of the input stream into relevant and irrelevant regions. The
``<counter: ...>`` customizes line and column number counting. Another tag
activates indentation counting for *off-side rule* block delimiters.
Inheritance of modes enables the reuse of code related common behavior across
multiple derived modes. It has been explained to what extend inheritance can be
understood as an *is-a* relationship. Elaborations on match precedence and
design pitfalls, eventually, completed the discussion on the concept of 
a lexical analyzer mode.

