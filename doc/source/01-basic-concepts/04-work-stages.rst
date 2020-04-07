..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

.. _sec:basic-concepts-work-stages:

Work Stages
===========

The implementation of a lexical analyzer requires two major steps. First, the
interpretation behavior must be designed. The design description is coded in
``.qx`` files.  Second, after Quex has generated the engine, some code in the
target programming language must be written to run the lexical analyzer.

The core design of a lexical analyzer happens in modes that define its
overall behavior. In modes, patterns and events are related to the
actions which they trigger. The starting mode defines the initial language
which the lexer understands. The following enumeration lists further design
elements for more sophisticated customizations.

* A ``define`` section can be used to build patterns from smaller patterns
  and to abstract complicated patterns by names. 

* Several commands in the ``define`` section may be used to verify and 
  investigate intermediate results of regular expressions.

* Configuration of optional line and column number counting behavior.

* Optional indentation based block detection (off-side rule).

* Explicit definition of token identifiers.

* Optional customized token class/struct definition.

* Code fragments to be pasted into the lexer class/struct, or its 
  memento class/struct, the general header, or along with the implementation.

With a given lexer design in ``.qx`` files, Quex can generate an engine for a
given target programming language. This engine can then be applied and code
must be written to initiate and run it. The code to run a lexical analyzer
must implement the following steps.

* Include headers must be specified to announce the lexer's name and its
  related data structures.

* The input procedure must be designed in terms of a *byte loader* and a
  *lexatom loader*. Alternatively, one might rely on the standard file input
  procedure that comes along with the programming language.

* The lexer's constructor is called.

* The repeated call to the lexer's ``.receive()`` function delivers a 
  stream of tokens to be treated.

* When a *termination token* arrives or the *error flag* is raised, the
  analysis stops and no further calls to ``.receive()`` take place.

* The lexer is destructed.

All that remains is to call a compiler and a linker to translate this code into
a lexer application or a library. The demo directories, that come along with
Quex, contain a set of complete examples encompassing the design, the
implementation, the Makefiles, and input to check out the development
process and play with functional lexer applications.  They are practical
realizations of the abstract work stages mentioned above.

