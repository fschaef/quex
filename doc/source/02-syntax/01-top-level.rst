..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

.. _sec:syntax-top-level:

Main Sections
=============

There are three categories of sections which define a lexical analyzer:

    * Sections that define *behavior* of the lexical analyzer.

    * Optional sections that define a *token class* and *token identifiers*.

    * Optional sections that adapt the *lexical analyzer class* and its *memento*. 

These categories circumscribe the top-level sections in a Quex source file. Every
top-level section is identified by its ``section_name`` followed by content 
in curly braces, as shown below. 

.. code-block:: cpp

    section-name {
        ...
    }

.. _sec:syntax-top-level-behavior:

Behavior
--------

A lexer's behavior is controlled by its *mode*.  In that sense, it is similar
to a human's mood [#f1]_, it only differs in that a lexer's mode is *distinct*
for a given point in time.  A mode determines the interpreted language in terms
of a mappings from patterns to actions. Changes in interpreting language are
reflected by changes of modes.  Syntactically, the behavior of a lexer is
defined by means of the sections ``mode`` and ``define``. The initial mode
is specified by the assignment 

.. code-block:: cpp

     start = NAME;

where ``start`` is a top-level keyword and ``NAME`` is the name of the intended
initial mode with which the interpretation shall start.  If there is only one
mode, this statement is unnecessary.

Mode
^^^^

The top-level keyword ``mode`` signalizes the beginning of a mode definition.
The following exemplary shows the scheme for a such a definition.

.. code-block:: cpp

  mode NAME {
       PATTERN_1    ACTION_1
       PATTERN_2    ACTION_2
       ...
       on_EVENT_1   EVENT_HANDLER_1
       on_EVENT_2   EVENT_HANDLER_2
  }

The identifier ``NAME`` specifies the name by which it is referred. The content
of a mode definition consists of a list of pairs of patterns and the related
action to be performed upon match. Also events such as 'end-of-file' may be
associated with event handlers. The behavior of a mode, however, can be 
customized with some more detail, if the mode's ``NAME`` is followed by
a colon, as shown below.

.. code-block:: cpp

    mode NAME : BASE_A, BASE_B, BASE_C
                <tag-1> <tag-2> {
          ...
    }

The names following the ``:`` are names of base mode. A mode inherits all
pattern action pairs and event handlers from its base modes. Mode inheritance,
is a means of behavioral composition. For example, a mode may be
defined to handle the events of 'failure' and 'end-of-stream'.  For all
other modes to behave uniformly with this respect, is is sufficient to
inherit this particular mode.  Tags are bracketed in ``<`` and ``>`` brackets. 
Tags are used to control line and column numbering behavior
and other things.  The code fragment below provides
an impression of a full-fledged lexer mode named ``STRING``.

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

   Section to define shorthands, macros, and trigger plots of state machines.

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
          
* ``\plot``: Plotting a DFA.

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
produce what is shown in figure :ref:`fig:syntax-top-level-section-define-FRUIT`\ ::

    > quex -i test.qx 
    > dot FRUIT.dot -Tsvg

.. _fig:syntax-top-level-section-define-FRUIT:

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

.. _sec:syntax-top-level-token:

Token
-----

The token is the essential output of lexical analysis. As shown below, 
the sections ``token``, ``token_type``, and ``repeated_token`` are used
to specify is structure and behavior.

.. data:: token

   The keyword ``token`` opens a token identifier definition section. It is
   *optional*.  Nevertheless, Quex warns if token-ids are sent that have not
   been defined in the ``token`` section.  This helps  to avoid dubious effects
   of typos where the analyzer sends token-ids that are unexpected and,
   therefore, uncaught. The syntax of this section is 

       .. code-block:: cpp

              token {
                  ...
                  TOKEN_NAME_0;
                  TOKEN_NAME_1 = 0x4711;
                  TOKEN_NAME_2 \repeatable;
                  TOKEN_NAME_3 = 0x4712 \repeatable;
                  ...
              }
      
   The token identifiers need to be separated by semi-colons. Adding a ``=``
   and a numeric value (:ref:`sec:basics-number-format:`) to the token
   definition sets a specific value as token identifier. Then ``\\repeatable``
   at the end of a definition repecifies, that the token may be subject to
   token repetition. That is, for those token-ids Quex might use a specific
   member to count token repetition instead of generated multiple token
   objects.

   .. note:: 

      Token identifiers in the ``token`` section are specified without prefix.
      By default the prefix is ``QUEX_TKN_``. It can be adapted with the
      command line option ``--token-id-prefix``.

   Implicit token repetition is, for example, useful in indentation based
   lexical analysis :ref:`sec-indentation` (off-side rule).  There, a single
   less indented line may cause multiple closing scopes. Each closed scope is
   notified by a ``DEDENT`` token. Instead of putting `n` ``DEDENT`` tokens
   into the queue, a single token can now be prepared with the repetition count
   of `n`. The content of the ``repeated_token`` section are the names of token
   identifiers which are subject to repetition.

.. data:: token_type

   Quex generates a default token class or struct for the lexical analyzer
   containing a 'text' and a 'number' member. If this is not sufficient,
   customized token classes or structs may be defined in the ``token_type``
   section (chapter :ref:`sec:token`).

Additionally, an external token identifier file can be specified on the 
command line using the option ``--external-token-id-file``. An external
token class can be specified by ``--external-token-class``.


.. _sec:syntax-top-level-class-and-memento:

Lexer Class
-----------

A lexical analyzer is generated as a ``class`` in C++ or a ``struct`` in C. 
While C has no classes, the implementation mimics object oriented behavior.
In the following, the term 'class' shall refer in C++ to ``class`` and in C
to the according ``struct`` plus additional functions that implement the
member functions. The following sections allow to specify the lexer class'
behavior and structure.

.. data:: header { (user code) }

   Content of this section is pasted into the header of the generated files. Here, 
   additional include files or constants may be specified. 

.. data:: footer { (user code) }

   The content of this section is pasted in the header file after all definitions.

.. data:: body { (user code) }

   Extensions to the class' definition. This is useful for adding new class
   members to the analyzers or declaring ``friend``-ship relationships to other
   classes. For example:

   .. code-block:: cpp

        body {
                int         my_counter;
                friend void some_function(MyLexer&);
        }

   defines an additional variable ``my_counter`` and a friend function inside
   the lexer class' body.

.. data:: constructor { (user code) }

   Extensions to the lexer's  constructor. This is the place to initialize the
   additional members mentioned in the ``body`` section. Note, The lexer is
   referred to via the ``self`` variable.  For example

   .. code-block:: cpp

        constructor {
                self.my_counter = 4711;
        }

   Initializes a self declared member of the analyzer ``my_counter`` to 4711.

   The constructor may return a ``bool`` value indicating the success
   (``true``) or failure (``false``) of the construction. By default, it
   returns ``true``.

.. data:: destructor { (user code) }

   Extensions to the lexer's destructor. This is the place to free or
   de-initialize customized resources.  Also, it is good practice to *mark the
   absence* of resources. This makes it more stable against unintended double-
   destruction. It is also necessary to safely handle ``reset`` and
   ``include_push`` requests.

   .. code-block:: cpp

       destructor {
           if( NULL != self.database_fh ) {  // Only close, if fh != NULL 
               fclose(self.database_fh); 
               self.database_fh = NULL;      // Mark fh as closed.        
           }
       }

.. data:: reset { (user code) }

   Section that defines customized behavior upon reset. This fragment is
   executed *after* the reset of the remaining parts of the lexical analyser.
   The analyzer is referred to by ``self``.

.. data:: print { (user code) }

   Content of this section is added to the automatically generated print
   function for the lexer.  ``QUEX_SETTING_DEBUG_OUTPUT_CHANNEL`` which
   defaults to the standard output.  This function is only relevant for
   pruposes where insight into the lexer is required. The lexer is referred to
   by ``self``.  

Memento Class
#############

Some pattern may trigger a 'stream inclusion', such as the C-Preprocess command
``#include``. Inclusion means that the lexer interrupts the analysis of the
current stream and continues with an 'included' stream.  Once the analysis of
the included stream terminates it continues at the position where it was
interrupted in the including file. The storing and restoring of a lexer's state
follows the 'memento pattern' :cite:`Gamma1994design`.  Upon inclusion a
memento is pushed on the inclusion stack  and upon return a memento is popped.
The sections used to configure customized memento handling upon inclusion and
return from inclusion are the following. Lexer's which are not user-extended do
not require any customized memento handling.


.. data:: memento { (user code) }

   Content of this section is pasted into the definition of the generated
   memento class. The user may have defined customized extra data in the lexer
   class (in the ``body`` section). If this data shall survive stream inclusion
   and return from stream inclusion, it should be specified accordingly in this
   section.

.. data:: memento_pack { (user code) }

   This section contains code to be executed when the state of a lexical
   analyzer is *stored* in a memento upon inclusion. The code is executed
   *after* the default inclusion handling is performed, right before the
   memento is pushed on the stack.

   Implicit Variables:

   ``memento``:   Pointer to the memento object.

   ``self``:      Reference to the lexical analyzer object.

   ``InputName``: Name of the new data source to be included. 
   
   The ``InputName`` may be a file name or any artificial identifier passed to one of 
   the include-push functions (:ref:`sec:include-stack`).

   Return value:

   The section may return ``true`` if the constructed memento is functional and
   ``false`` if not.  A ``false`` causes an immediate deletion of the memento.
   Then, nothing will be pushed on the stack and the inclusion is aborted.

.. data:: memento_unpack { (user code) }

   Code from this section is executed when the state of a lexical analyzer is
   *restored* from a memento. The code is executed *after* the default return
   from inclusion handling is performed, right before the deletion of the
   memento.

   Implicit Variables:

   ``memento``: Pointer to the memento object.

   ``self``: Reference to the lexical analyzer object.

Summary
-------

This is a table

.. _tab:syntax-top-level-summary:

.. table:: Top-level commands and what the define.

   ====================== =================================================
   Name                   Role
   ====================== =================================================
   ``start = ...;``       Defines the initial mode for analysis.
   ``mode { }``           Mode definition.
   ``define { }``         Pattern definition.
                      
   ``header { }``         Code to be pasted at lexer's file head.
   ``footer { }``         Code to be pasted at lexer's file end.
   ``body { }``           Additional content to the lexer's class.
   ``constructor { }``    Additional code to the lexer's constructor.
   ``reset { }``          Additional code to the lexer's reset function.
   ``destructor { }``     Additional code to the lexer's destructor.
   ``print { }``          A print function to print a lexer's content.
                      
   ``memento { }``        Additional content for a lexer's memento.
   ``memento_pack { }``   Code to be executed when a memento is packed.
   ``memento_unpack { }`` Code to be executed when a memento is unpacked.
                      
   ``token { }``          Definition of token identifiers.
   ``token_type { }``     Definition of a token class.
   ====================== =================================================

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
         
