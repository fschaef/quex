..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

.. _sec:syntax-top-level:

Main Sections
=============

There are three major subjects sections which define a lexical analyzer:

* Mandatory definition of its *behavior*.

* Optional definitions of *token identifiers* and a *token class*.

* Optional adaptions of the *lexical analyzer class* and its *memento*. 

These categories circumscribe the top-level sections in a Quex source file. Every
top-level section is identified by its ``section_name`` followed by content 
in curly braces, as shown below. 

.. code-block:: cpp

    section-name {
        ...
    }

.. _sec:basic-concepts-top-level-behavior:

Behavior
--------

A lexer's behavior is controlled by its *mode*.  In that sense, it is similar
to a human's mood [#f1]_, it only differs in that a lexer's mode is *distinct*
for a given point in time.  A mode determines the interpreted language in terms
of a mappings from patterns to actions. Changes in interpreting language are
reflected by changes of modes.  For example, in the TeX typesetting system
the *math mode* is entered and exited from text mode by ``$`` operators. In a
fragment like::

    Einstein stated that $E = m c^2$ describes the mass energy equivalence.

the floating text is interrupted by ``$`` delimiters. A ``$``  triggers the
math mode instruction parsing until the closing ``$`` appears. The parser,
then, returns into text parsing mode.  

In a Quex source file, the behavior of a lexer is defined by means of the
sections ``mode`` and ``define``. The initial mode is specified by the
assignment 

.. code-block:: cpp

     start = NAME;

where ``start`` is a top-level keyword and ``NAME`` is the name of the intended
initial mode with which the interpretation shall start.  This statement is only
required, if there is more than one mode. 

Mode
^^^^

The top-level keyword ``mode`` signalizes the beginning of a mode definition.
The following scheme pinpoints a basic mode definition.

.. code-block:: cpp

  mode NAME {
       PATTERN_1    ACTION_1
       PATTERN_2    ACTION_2
       ...
       on_EVENT_1   EVENT_HANDLER_1
       on_EVENT_2   EVENT_HANDLER_2
  }

The identifier ``NAME`` specifies the mode's name. The content
of a mode definition consists of a list of pairs of patterns and their related
actions to be performed upon match. Also events such as 'end-of-file' may be
associated with event handlers. The behavior of a mode, however, can be 
customized with some more detail, if the mode's ``NAME`` is followed by
a colon, as shown below.

.. code-block:: cpp

    mode NAME : BASE_A, BASE_B, BASE_C
                <tag-1> <tag-2> {
          ...
    }

The names following the ``:`` express inheritance relationships by means of the
mode's base modes. Mode inheritance provides a means of behavioral composition. For
example, a mode ``COMMON`` may be defined to handle the events of 'failure' and
'end-of-stream'.  For all other modes to behave uniformly with this respect, is
is sufficient to mention ``COMMON`` as base mode. 

Tags are bracketed in ``<`` and ``>`` brackets.  Tags are used to control mode
transitions and line and column numbering behavior among other things.  The
code fragment below provides an impression of a full-fledged lexer mode named
``STRING``.

.. code-block:: cpp

    mode STRING : END_OF_FILE <entry: PROGRAM> <exit: PROGRAM>
    {
        on_entry   { string_clear(); }
        on_exit    { self.send_string(QUEX_TKN_STRING, string_get()); }

        "\\\\""    { string_add(Lexeme); }
        "\\\\"     { string_add(Lexeme); } 
        "\""       { self.enter_mode(&self, PROGRAM); RETURN; }

        on_failure {
            string_add(Lexeme);
            self.error_code_clear_this(&self, E_Error_OnFailure);
        }
    }

Mode ``STRING`` is derived from mode ``END_OF_FILE`` which, supposedly, has the
task to handle the end-of-file event. ``STRING`` shall 'eat' the content of
sections in double quotes. The tags ``entry`` and ``exit`` restrict the
transitions from and to this mode. Mode ``STRING``, as defined here, is only
accessible from mode ``PROGRAM``.  Supposedly, ``STRING`` is entered when
``PROGRAM`` detects an opening quote and it is left, when it detects a closing
double quote. The remaining pattern-action pairs and event handlers implement a
string accumulation and deal with escaped double quotes and backslashes.

The definition of large patterns can add a significant amount of visual noise.
A mode proliferated with visual noise can hardly make its behavior transparent.
Consider, for example, the following definition for Latin, Thai, Arabic, and
Devanagari numbers.

.. code-block:: cpp

    ([0-9]+".")?[0-9]+|([:intersection(\P{Block=Arabic},[X660-X6D0]):]+".")?[:intersection(\P{Block=Arabic},[X660-X6D0]):]+|([:intersection(\P{Script=Thai},\G{Nd}):]+".")?[:intersection(\P{Script=Thai},\G{Nd}):]+|([:intersection(\P{Script=Devanagari},\G{Nd}):]+".")?[:intersection(\P{Script=Devanagari},\G{Nd}):]+ => QUEX_TKN_NUMBER(Lexeme);

It is clearly impossible for an unaltered human being to comprise the meaning of
this expression [#f3b]_. Moreover, errors can hardly be detected. The next section
explains how to build those expressions hierarchically and finally come
up with a shorthand ``NUMBER``, so that the above rule can be expressed as

.. code-block:: cpp

   {NUMBER} => QUEX_TKN_NUMBER(Lexeme);

A detailed discussion of modes and their syntax is presented in chapter
:ref:`sec:modes`.

Definitions
^^^^^^^^^^^

.. data:: define

   Section to define shorthands, macros, and trigger plots and lexeme set displays 
   for regular expressions.

   .. code-block:: cpp

      define {
          ...
      }

The ``define`` keyword is followed by a section in curly brackets. The purpose
of this section is to define handy shorthands for patterns to be used in mode
definitions. To achieve this, the instructions below are provided.

* ``NAME``: shorthand definition.

* ``\macro``: macro definition.

* ``\run``: running sample data on a DFA.
          
* ``\plot``: plotting a DFA.

* ``\lexemes``: determine lexemes matched by a DFA.

The following paragraphs discuss their use. The most essential part of a define
section are shorthand definitions. Those are the output to be used later. An
``NAME`` can be anything starting with letters and continuing with
letters or numbers plus or the underscore. Formally, a shorthand
is defined by::

    NAME    RE 

where ``RE`` is a regular expression.  Whenever the ``NAME`` appears in
curly brackets, it is replaced by the regular expression ``RE``. This can be
used to define hierarchies of shorthands, for example::

   define {
      DIGIT  [0-9]
      FLOAT  {DIGIT}+(.{DIGIT}*)
   }

defines first the shorthand ``DIGIT`` and based on that the shorthand for a
floating point number ``FLOAT``. It consists of some digits possibly followed
by a dot and more digits.  A macro is similar to a shorthand, only that it
receives arguments. It can be defined by the ``\macro`` instruction:\ ::

   \macro NAME(TYPE0 ARG0[, TYPEn ARGn]+): RE

where ``NAME`` specifies the macro's name. A comma-separated list
of arguments is passed in brackets [#f3]_. Each argument is specified with
its ``TYPE`` and its name.  Possible types are 

 * ``dfa`` for a deterministic finite automaton, i.e. a state machine, or a regular expression, This may also be used to pass a string.
 * ``set`` for a character set, and 
 * ``integer`` for an integer [#f2]_.

The ``RE`` is the regular expression in which the arguments may
be expanded.  Arguments act like a shorthand inside the macro's ``RE``. 
For example, the macro::

    \macro FLOAT(set DIGIT): {DIGIT}+("."{DIGIT}*)?

expands what is passed as first argument named ``DIGIT`` inside the regular
expression ``{DIGIT}+("."{DIGIT}*)``.  Macros are expanded the like shorthands,
namely by surrounding curly brackets. When arguments are passed,
they are separated by whitespace, i.e.  formally::

        {NAME ARG0 [ARGn]+}

A macros call implements construction rule for regular expression very
concisely. Instead of defining a float number regular expression explicitly for
different scripts, the aforementioned macro ``FLOAT`` may be used.  For
convinience, let the ``SEPERATOR`` argument customize the separator between the
whole number part and the fractional part.  The ``FLOAT`` macro can then be used
conveniently to define English, German, Arabic and Thai floating point numbers,
as shown below. 

.. code-block:: cpp

    define {
       \macro FLOAT(set DIGIT, dfa SEPERATOR): {DIGIT}+({SEPERATOR}{DIGIT}*)?

       //                   DIGIT:          SEPARATOR:
       ENGLISH_FLOAT {FLOAT [0-9]           "."  /* Decimal dot   */}
       GERMAN_FLOAT  {FLOAT [0-9]           ","  /* German comma  */}
       ARABIC_FLOAT  {FLOAT [۰-۹]           "،"  /* Arabic comma  */}
       THAI_FLOAT    {FLOAT [\X0E50-\X0E59] "."  /* Decimal dot   */}
    }

.. note::

   Shorthands and macros do not enter the name space in generated code.  They
   are only available inside the top-level sections ``mode`` and
   ``define``.

Using macros and shorthands in mode definitions makes pattern-action pairs more
transparent. Moreover, the hierarchical construction of patterns based on
understandable sub-patterns is essential for a robust design--following the
paradigm of 'divide and conquer' [#f4]_!  The remaining commands ``\plot`` and
``\run`` support the development and verification of regular expressions.

The command ``\plot`` may be used to visualize results of regular expressions.
It comes in two flavors: 

.. data:: \plot ['(' [e] [FLAGS]* ')'] SHORTHAND

   When no flag or the ``e`` flag is specified, the ``\plot`` command expands 
   the ``SHORTHAND`` and writes the according state machine graph
   into a file named ``SHORTHAND.dot``.

.. data:: \plot '(' f [FLAGS]* ')' FILE-NAME RE

   If the ``f`` flag is specified, the ``\plot`` command writes a state machine 
   graph of the regular expression ``RE`` to a file ``FILE-NAME`` in Graphviz 
   format :cite:`Ellson2001graphviz`.

This allows to see quickly the state machine graph of a regular expression's DFA.
For example the definition of the pattern ``FRUIT`` can be plotted as shown below.

.. code-block:: cpp

   define {
      FRUIT  apple|pineapple|guapple|pitaya
      \plot  FRUIT
   }

plots the state machine implemting the match of ``abc`` into the file
``MINE.dot``. If the ``f`` flag is given, then the ``\plot`` command 
expects a *file name* followed by an *expression* to plot. For example,

.. code-block:: cpp

   define {
      FRUIT    apple|pineapple|guapple|pitaya
      \plot(f) FRUIT.dot {FRUIT}
   }

does the exact same thing as the aforementioned example. The resulting
graph can be produces with the ``dot`` tool of the Graphviz package. That is,
given the content above in a file ``test.qx``, the following commands
produce what is shown in figure :numref:`fig:basic-concepts-top-level-section-define-FRUIT`\ ::

    > quex -i test.qx 
    > dot FRUIT.dot -Tsvg

.. _fig:basic-concepts-top-level-section-define-FRUIT:

.. figure:: ../figures/section-define-FRUIT.svg
   :scale: 60%
   :align: center
   
   Example plot of a regular expression's DFA.

The flags of the ``\plot`` given in table :ref:`tab_flags_of_plot_command`.

.. _tab_flags_of_plot_command:

.. table:: Flags passed to ``\plot``.

   ===============  ==============================================
   Flag             Meaning
   ===============  ==============================================
   ``h`` (default)  annotate edges with ``h``\ exadecimal numbers.
   ``d``            annotate edges with ``d``\ ecimal numbers.
   ``c``            annotate edges with unicode ``c``\ haracters.
   ``s`` (default)  plot ``s``\ horthand.
   ``f``            plot to ``f``\ ile.
   ===============  ==============================================

For investigation of a patterns matching behavior, the ``\run`` command
may be used.

.. data:: \run RE TEST-RE
    
This commands considers all lexemes that match the regular expression ``TEST-RE`` 
as input sequences to a DFA derived from the regular expression ``RE``. For
example,::

       \run [a-z]+   h[ae]llo

The expression ``h[ae]llo`` matches ``hello`` and ``hallo``. So the ``\run``
command feeds the string ``"hello"`` in one run to the DFA derived from
``[a-z]+``.  For the second run it feeds the string ``"hallo"``.  The output
of the run command is printed to the standard output. Below, is the example
to check the parsing of float numbers as defined above.

.. code-block:: cpp

    define {
        // NOTE: wrong definition where fractional part is not optional
       \macro FLOAT(set DIGIT): {DIGIT}+("."{DIGIT}*)

       NUMBER {FLOAT [0-9]}

       \run {NUMBER} "123 "|"123.456;"
    }

The ``\run`` command takes an expansion of ``NAMESPACE`` as the the DFA on
which the test sequences will be applied. The test sequences are ``123 `` and
``123.456;``. Storing the above fragment in a file ``test.qx`` and applying::

    > quex -i test.qx 

the result of the three test sequences is printed to the standard output 
as shown below.::

    test.qx:7: run on '{NUMBER}'
    test.qx:7:  
    test.qx:7:   |1|2|3| |
    test.qx:7:           ^
    test.qx:7:   |1|2|3|.|4|5|6|;|
    test.qx:7:                 A ^
    test.qx:7:  
    test.qx:7: run <terminated>

An ``A`` represents the position where acceptance occurred. The ``^`` denotes
the furthest position that the analyzer went. The second sequences ``123.456``
accepts the floating point number. After the lexer has found the ``;`` it goes
back to the last digit and notifies a match. However, the first sequences 
``123 `` is not accepted, even though it is a valid number. The reason is that 
the definition of ``FLOAT`` is wrong. There, the fractional part was not made
optional, i.e. the ``?`` was missing. With the correct definition::

    \macro FLOAT(set DIGIT): {DIGIT}+("."{DIGIT}*)?

the output becomes::

    test.qx:7: run on '{NUMBER}'
    test.qx:7:  
    test.qx:7:   |1|2|3| |
    test.qx:7:         A ^
    test.qx:7:   |1|2|3|.|4|5|6|;|
    test.qx:7:                 A ^
    test.qx:7:  
    test.qx:7: run <terminated>

which meets the expectations. As shown in this example, the ``\run`` command is a
convinient tool to find errors in regular expression definitions quickly.

.. data:: \lexemes '(' [FLAGS]* ')' RE

The ``\lexemes`` command determines the set of lexemes possibly matched by a
DFA. This is another way to see whether a regular expression does what it should.
For example.::

    define {
       \lexemes for|forest
    }
   
delivers::

    test.qx:2: lexemes for 'for|forest' (max loops=0, sets=False)
    test.qx:2:  
    test.qx:2: f, o, r
    test.qx:2: f, o, r, e, s, t
    test.qx:2:  
    test.qx:2: lexemes <terminated>

when a regular expression contains repetition, it makes sense to restrict
the maximum number of loop iterations. This is done by a decimal number flag
between 1 and 5. For example::

    define {
       IDENTIFIER [a-z][0-9a-z]*
       \lexemes (3) {IDENTIFIER}
    }

iterates at maximum three times through a loop and delivers::

    test.qx:3: lexemes for '{IDENTIFIER}' (max loops=2, sets=False)
    test.qx:3:  
    test.qx:3: a
    ...
    test.qx:3: z
    test.qx:3: a, 0
    ...
    test.qx:3: a, 9
    ...
    test.qx:3: z, z, z
    test.qx:3:  
    test.qx:3: lexemes <terminated>

which is, indeed, a very lengthy expression. Instead of printing each possible
number, number sets can be printed using the ``s`` flag. This shortens the list
of printed lines and the result of ``\lexemes (3s) {IDENTIFIER}`` becomes::

    test.qx:3: lexemes for '{IDENTIFIER}' (max loops=2, sets=True)
    test.qx:3:  
    test.qx:3: {[a, z]}
    test.qx:3: {[a, z]}, {[0, 9] [a, z]}
    test.qx:3: {[a, z]}, {[0, 9] [a, z]}, {[0, 9] [a, z]}
    test.qx:3:  
    test.qx:3: lexemes <terminated>

The complete list of flags to be passed to the ``\lexemes`` command is shown
in :numref:`tab:flags_of_lexeme_command`.

.. _tab:flags_of_lexeme_command:

.. table:: Flags passed to ``\plot``.

   ===============  ==============================================
   Flag             Meaning
   ===============  ==============================================
   ``1`` - ``5``    maximum number of loop iterations.
   ``h``            display hexadecimal numbers.
   ``d``            display decimal numbers.
   ``c``            display unicode ``c``\ haracters.
   ``s``            display sets instead of single lexatoms.
   ===============  ==============================================


.. _sec:basic-concepts-top-level-token:
 
Token Identifiers and the Token Class
-------------------------------------

There are two sections two customize the tokens to be used as output for
lexical analysis. The section ``token`` defines token identifier names and
optionally associates them with numeric values. If the default token class is
not sufficient, a customized token class can be defined in the section
``token_type``. 

Token Identifier
^^^^^^^^^^^^^^^^

The keyword ``token`` opens a token identifier definition section.  A token
identifier is an integer value representing a type of lexeme. In a program they
are, usually, referred to by named constants. The ``token`` section associates
names of token identifiers with numerical values.  In the following, the term
'token-id' shall comprise the terms token identifier and token identifier name.  

The ``token`` section is *optional* [#fx]_. It contains a list of definitions
separated by ``;``. 

.. code-block:: cpp

   token {
       FUNCTION;
       OP_MINUS = 0x4711;
       OP_PLUS  = 0x4712;
   }
      
.. note:: 

   Token identifiers in the ``token`` section are specified without prefix.  By
   default the prefix is ``QUEX_TKN_``. It can be adapted with the command line
   option ``--token-id-prefix``.  This option also provides a means to place
   token ids in a specific C++ name space.  For example::

      > quex ... --token-id-prefix example::bison::token::

   defines a prefix which consist of a name space reference. The setup 

      > quex ... --token-id-prefix example::bison::token::TK_

   specifies further that only tokens in the given name space are considered 
   which start with ``TK_``. 

A definition starts with a token identifier name. Here they are ``FUNCTION``,
``OP_MINUS``, ``OP_PLUS``.  A spefic numeric value is assigned by adding a
``=`` followed by a number (:ref:`sec:basics-number-format:`).  By default,
numeric values are assigned distinctly. More on token identifier definitions
is provided in :ref:`sec:token-token-id-definition`.

The Token Class
^^^^^^^^^^^^^^^

The keyword ``token_type`` opens a section to design a token class.  Quex
generates a default token class/struct containing the members ``id``, ``text``
and ``number``. For the case that this is not sufficient, section
:ref:`sec:token_class` explains in detail how to customize a token class.
A freely implemented external token class can be specified by
``--external-token-class``.

.. _sec:basic-concepts-top-level-class-and-memento:

The Lexical Analyzer Class and its Memento
------------------------------------------

The lexical analyzer class and some of its member functions as well as its
*memento* can be adapted by a set of dedicated top-level sections.  Some of
these sections receive *implicit arguments* such as a reference to the lexer
class. Implicit arguments are listed directly underneath the section name.

The Lexical Analyzer Class
^^^^^^^^^^^^^^^^^^^^^^^^^^

.. data:: body { (user code) }

   This section pastes content to the body of the lexer's class definition.  It
   can be used to add new members or declaring ``friend``-ship relationships
   to other classes. For example:

   .. code-block:: cpp

        body {
        private:
           int         my_counter;
           FILE*       my_database;
           friend void some_function(MyLexer&);
        }

   defines an additional variable ``my_counter`` and a friend function inside
   the lexer class' body. The content of this section is by default ``public``.
   Private members are accessible to the pattern actions but not to mode 
   transition events.

.. data:: constructor { (user code) }

   .. describe:: ``LEXER& self``

   .. describe:: returns ``bool``

   Extensions to the lexer's  constructor which is executed *after* all default
   construction is done. This is the place to initialize the additional members
   mentioned in the ``body`` section. The following example adds the
   initialization of ``my_counter`` and ``my_database``.

   .. code-block:: cpp

        constructor {
            self.my_counter = 4711;
            self.my_database = fopen("lexer.db", "r");
            return true;
        }

   The constructor must return a ``bool`` value indicating the success
   (``true``) or failure (``false``) of the construction. 

.. data:: destructor { (user code) }

   .. describe:: ``LEXER& self``

   Extensions to the lexer's destructor which is executed *after* all default
   destruction is done. This is the place to free or de-initialize additional
   resources.  Also, it is good practice to *mark the absence* of resources.
   This safeguards agains accidental double-destruction. The following 
   example frees the resource ``my_database`` if it has been successfully
   allocated before.

   .. code-block:: cpp

       destructor {
           if( NULL != self.database_fh ) {  // Only close, if fh != NULL 
               fclose(self.database_fh); 
               self.database_fh = NULL;      // Mark fh as closed.        
           }
       }

   Unlike the constructor extension, this section does not return a value.

.. data:: reset { (user code) }

   .. describe:: ``LEXER& self``

   .. describe:: returns ``bool``

   Extensions to the lexer's reset. It is pasted after every default member
   except for the buffer and its input chain has been destructed and before all
   default members are re-constructed. The customized ``constructor`` and
   ``destructor`` code is not executed in this process. The reset procedure
   is shown in :numref:`fig:basic-concepts-top-level-reset`. Resetting the byte loaders
   and lexatom loaders may fail, the initialization of the buffer and the
   default destruction may not. After that, the content of the ``reset`` 
   section is executed. If this or the subsequent default construction fails,
   the reset function as a whole returns failure.

    .. _fig:basic-concepts-top-level-reset:

    .. figure:: ../figures/reset-flow-chart.svg
           :scale: 60%
           :align: center
           
           Flow chart of the reset operation.
   
   If the reset fails, this section must return ``false``. In this case an
   internal error is set and the reset operation aborts. This can actually
   be used as assertion, if the lexer has been modified, but reset shall
   not be accomplished.

   .. code-block:: cpp
       reset {
           return false;
       }

   This ensures, that the client application may abort upon the next check
   of the lexer's ``error_code``.

.. data:: print { (user code) }

   .. describe:: ``LEXER& self``

   Content of this section is added to the automatically generated print
   function for the lexer.  ``QUEX_SETTING_DEBUG_OUTPUT_CHANNEL`` which
   defaults to the standard output.  This function is only relevant for
   pruposes where insight into the lexer is required. The lexer is referred to
   by ``self``.  

The Memento
^^^^^^^^^^^

Some tokens in the input stream might trigger an inclusion of another stream
before the lexical analysis continues at the current position. For example, the
C-Preprocessor command ``#include`` redirects the parser to consider an
included file before parsing what follows it. Inclusions may be nested, i.e.
an included file may also include further files. This process is controlled
internally by a lexer's include stack. The include stack receives a memento of
the lexer's state upon inclusion and revives it, once the included file's
analysis is terminated. The storing and restoring of a lexer's state follows
the 'memento pattern' :cite:`Gamma1994design`. That is, the important part of a
lexer's state is condensed in a memento when it is stored on the stack.
Customizing the memento handling is only necessary, if a lexer contains 
user extensions.


.. data:: memento { (user code) }

   Pastes code into the body definition of the memento class. It needs to 
   contain members for anything member added in the ``body`` section which 
   is subject to store and restore upon inclusion. By default the content
   is pasted into the ``public`` section.

.. data:: memento_pack { (user code) }

   .. describe:: ``LEXER& self``:      Reference to the lexical analyzer object.

   .. describe:: ``MEMENTO memento``:   Pointer to the memento object.

   .. describe:: ``STRING InputName``: Name of the new data source to be included. 

   .. describe:: returns ``bool``
   
   This section contains code to be executed when the state of a lexical
   analyzer is *stored* in a memento upon inclusion. The code is executed
   *after* the default inclusion handling is performed, right before the
   memento is pushed on the stack.

   The ``InputName`` may be a file name or any artificial identifier passed to one of 
   the include-push functions (:ref:`sec:include-stack`).

   The section may return ``true`` if the constructed memento is functional and
   ``false`` if not.  A ``false`` causes an immediate deletion of the memento.
   Then, nothing will be pushed on the stack and the inclusion is aborted.

    .. _fig:basic-concepts-top-level-include-push:

    .. figure:: ../figures/include-push-flow-chart.svg
           :scale: 60%
           :align: center
           
           Flow chart of the include-push operation.

   The include push operation is shown in :numref:`fig:basic-concepts-top-level-include-push`.
   After the allocation of a new byte loader and a new lexatom loader, a new memento
   is created. It is then filled with the lexer's inclusion relevant attributes. Then, 
   the ``memento_pack`` section is executed. Finally, the buffer is setup with all the
   new objects so that it can start the analyis of the included file. In contrast
   to the reset operation, here every step may fail and abort the inclusion.

.. data:: memento_unpack { (user code) }

   .. describe:: ``memento``: Pointer to the memento object.

   .. describe:: ``self``: Reference to the lexical analyzer object.

   Code from this section is executed when the state of a lexical analyzer is
   *restored* from a memento. The code is executed *after* the default return
   from inclusion handling is performed, right before the deletion of the
   memento.

    .. _fig:basic-concepts-top-level-include-pop:

    .. figure:: ../figures/include-pop-flow-chart.svg
           :scale: 60%
           :align: center
           
           Flow chart of the include-pop operation.

   :numref:`fig:basic-concepts-top-level-include-pop` shows the include-pop operation.
   It reverts what happens during the push. However, the only case where it may
   fail is when it checks whether there is actually a memento on the stack. If
   the memento stack is empty, this indicates that the highest level of inclusion
   is active. Since, include-pop is called upon the detection of and end-of-stream,
   the failure of the include-pop indicates the termination of lexical analysis.


The Main Header File
^^^^^^^^^^^^^^^^^^^^

In order to ensure, that all variable, class, and function names in the lexer's
customization are declared when they are used in customizations, code can be
pasted on top of the generated lexer file.  Also, code can be pasted at the
bottom of the generated lexer file. This helps to include definitions in the
header which are dependent on the definition of the lexer and/or memento class.
Pasting such additional code is accomplished by the following two sections.

.. data:: header { (user code) }

   Pastes code at at the bottom of the generated main header file. This is 
   the place, where additional includes or ``#define`` statements are placed.

.. data:: footer { (user code) }

   Pastes code at at the bottom of the generated main header file. 

Summary
-------

Table :numref:`tab:basic-concepts-top-level-summary` summarizes all top-level sections 
of a source file as input to the lexical analyzer generator.

.. _tab:basic-concepts-top-level-summary:

.. table:: Main sections and their functionality.

  +----------+------------------------+--------------------------------------------------+
  | Subject  | Name                   | Functionality                                    |
  +==========+========================+==================================================+
  |          | ``start = ...;``       | Defines the initial mode for analysis.           |
  |          +------------------------+--------------------------------------------------+
  | Behavior | ``mode { }``           | Mode definition.                                 |
  |          +------------------------+--------------------------------------------------+
  |          | ``define { }``         | Pattern definition.                              |
  +----------+------------------------+--------------------------------------------------+
  | Token    | ``token { }``          | Definition of token identifiers.                 |
  |          +------------------------+--------------------------------------------------+
  |          | ``token_type { }``     | Definition of a token class.                     |
  +----------+------------------------+--------------------------------------------------+
  | Lexer    | ``body { }``           | Additional content to the lexer's class.         |
  | Class    +------------------------+--------------------------------------------------+
  |          | ``constructor { }``    | Additional code to the lexer's constructor.      |
  |          +------------------------+--------------------------------------------------+
  |          | ``reset { }``          | Additional code to the lexer's reset function.   |
  |          +------------------------+--------------------------------------------------+
  |          | ``destructor { }``     | Additional code to the lexer's destructor.       |
  |          +------------------------+--------------------------------------------------+
  |          | ``print { }``          | A print function to print a lexer's content.     |
  +----------+------------------------+--------------------------------------------------+
  | Memento  | ``memento { }``        | Additional content for a lexer's memento.        |
  | Class    +------------------------+--------------------------------------------------+
  |          | ``memento_pack { }``   | Code to be executed when a memento is packed.    |
  |          +------------------------+--------------------------------------------------+
  |          | ``memento_unpack { }`` | Code to be executed when a memento is unpacked.  |
  +----------+------------------------+--------------------------------------------------+
  | Code     | ``header { }``         | Code to be pasted at lexer's file head.          |
  |          +------------------------+--------------------------------------------------+
  |          | ``footer { }``         | Code to be pasted at lexer's file end.           |
  +----------+------------------------+--------------------------------------------------+

The end.

.. rubric:: Footnotes

.. [#f1] The funny analogy between people's moods and modes is 
         adapted from Donald Knuth's TexBook :cite:`Knuth1986texbook`,
         in his introduction to chapter 13.

.. [#f2] Argument types let Quex verify constraints at the time of the macro call, 
         rather when arguments are actually used somewhere down the call tree. The 
         early emergence of miss-use facilitates error analysis tremendously.

.. [#f3] A macro with no arguments is functionally equivalent to a shorthand.

.. [#f3b] The limited ability of humans to reflect on complex issues
         :cite:`Marois2005capacity` implies that error error-proneness increases with
         complexity.  

.. [#f4] In engineering, the latin proverb 'divide et impera' shows very useful.
         It implies that controlability is based on the reduction of a system into 
         smaller subsystems of containable complexity. However, the author 
         of the present text whishes to express his aversion to its political 
         application :cite:`Machiavelli2008prince`.  Throughout human history, 
         the breaking apart of historically grown systems of power has caused 
         tremendous bloudshed :cite:`Xypolia2016`.        
         
.. [#fx] Quex warns if token identifers are sent that have not been defined in the 
         ``token`` section.  This helps  to avoid dubious effects of typos where the 
         analyzer sends unexpected token-ids. A parser might exprect a ``QUEX_TKN_KEY``,
         for example, but the lexer sends an auto-generated ``QUEX_TKN_KEV`` instead. The 
         tiny typo ``Y`` vs. ``V`` is overseen easily and the effects may be subtle.
         

