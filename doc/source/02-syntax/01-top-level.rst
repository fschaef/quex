..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

.. _sec:top-level:

Main Sections
=============

The main sections of a lexer specification are the following:

    * The behavior of the lexical analyzer in terms of modes.

    * The token class and token identifiers.

    * The lexical analyzer class and its memento. 

A particular type of sections are those that consist of solely of user
code to be pasted into the generated code. Such sections are marked in the
following by::

       section-name {
           (user code)
       }

Where ``section-name`` represent the describe section name. 

.. _sec:top-level-configuration:

Behavior
########

The key sections to describe a lexer's behavior are ``start``,  ``mode``, and
``define``. These elements are described below.

.. data:: start = mode_name;

   This command determines the mode with name ``mode_name`` to be the initial
   mode.  Whenever the lexer starts the first time, includes another file, or
   resets, then it is setup into this mode.

.. data:: mode

   This keyword opens a section to define a lexer mode.  The precise syntax of
   a mode is defined in a dedicated chapter (namely :ref:`sec:modes`). The
   following fragment provides a rough impression. 
   
The following fragment shows the scheme of a mode definition.

   .. code-block:: cpp

      mode mode-name : 
           base-mode-1 base-mode-2 ...
           <tag-1> <tag-2> ...
      {
           pattern-1    action-1
           incidence-1  incidence-handler-1
           incidence-2  incidence-handler-2
           ...
           pattern-2    action-2
           pattern-3    action-3
           ...
      }

The identifier following keyword ``mode`` names the mode.  Optional base modes
and additional options, or 'tags', can be specified after a colon. A base mode
list consists of a list of one or more white space separated names. Optional
tags are bracketed in ``<`` and ``>`` brackets. The section in curly brackets
which follows is mandatory. It defines pattern-action pairs and incidence
handlers. Patterns need to be described as regular expressions following the
POSIX Standard [#f1] (section :reg:`sec:regular-expressions`). 

.. data:: define

   Section to define shorthands, macros, and trigger plots of state machines.

   .. code-block:: cpp

      define {
          ...
      }

The ``define`` keyword is followed by a section in curly brackets.  In this
section *plain replacement shorthands* and *macros* may be defined.  A 
shorthand in a define section has the following syntax.

.. code-block:: cpp

  PATTERN_NAME  regular-expression

Once defined, the shorthand can be expanded in any ``define`` section or
any ``mode`` by surrounding the name with curly brackets, i.e.::

  {MY_PATTERN}

expands to a regular expression that has been associated with ``MY_PATTERN``.
A macro is defined similarly, relying on the keyword ``\macro`` as shown 
below.::

   \macro MACRO_NAME(type_0 arg_0 [, type_n arg_n]+):
          regular-expression

The argument list may be a comma-separated list of argument definitions
where type and name of an argument is separated by whitespace. Possible
types are ``dfa`` for a deterministic finite automaton, i.e. a state
machine, ``set`` for a character set, and ``integer`` for an integer [#f2]_.
Multiple arguments can be listed separated by comma [#f3]_.  Macro arguments
are expanded in the same way as shorthands are expanded, i.e. by surrounding
their names in curly brackets.  For example, the macro::

  \macro PRUNE(set CHARSET, set RANGE):
         \Intersection{{CHARSET} {RANGE}}

helps to prune any character set ``CHARSET`` to a given range ``RANGE``.
``\Intersection`` is a Quex command that computes, well, the intersection of
two DFAs (section :ref:`sec-dfa-algebra`).  Again, a macro expansion is like a
shorthand expansion, only that the arguments to be passed are placed as
white-space-separated list before the closing curly bracket, i.e.::

  {PRUNE \P{Script=Latin} [\X0-\XFF]}

delivers a character set that contains all latin letters below 255. The
expression ``\P{Script=Latin}`` aquires from the internal Unicode database
the set of all characters with the Unicode property ``Script=Latin``
(section :ref:`sec-unicode-properties`).

.. note::

   Pattern names, themselves, do not enter any name space of the generated
   source code.  They are only known inside the sections ``mode`` and
   ``define``.

Regular expressions tend to get lengthy, complex, and hard to read.  The
limited ability of humans to reflect on complex issues
:cite:`Marois2005capacity` implies that error error-proneness increases with
complexity.  Thus, the reduction of patterns into meaningful sub-patterns is
essential for a robust design. Use macros and shorthands to divide and
conquer [#f4]_! 

.. data:: \plot ['(' flags ')'] shorthand-name or file-name expression

   Writes a state machine graph to a file in Graphviz format
   :cite:`Ellson2001graphviz`.

The ``\plot`` may be used to visualize results of regular expressions. It
comes in two flavors. When no flag is set, or if the ``e`` flag is set,
then it takes the name of a shorthand, and writes the according graph 
into a file with its name suffixed by ``.dot``. For example,

.. code-block:: cpp

   define {
      MINE   abc
      \plot  MINE
   }

plots the state machine implemting the match of ``abc`` into the file
``MINE.dot``. If the ``f`` flag is given, then the ``\plot`` command 
expects a *file name* followed by an *expression* to plot. For example,

.. code-block:: cpp

   define {
      MINE     abc
      \plot(f) MINE.dot {MINE}
   }

does the exact same thing as the aforementioned example. The flags of the
``\plot`` given in table :ref:`tab_flags_of_plot_command`.

.. _tab_flags_of_plot_command:

.. table:: Flags passed to ``\plot``.

   ===============  ==============================================
   Flag             Meaning
   ===============  ==============================================
   ``h`` (default)  Annotate with ``h``\ exadecimal numbers.
   ``d``            Annotate with ``d``\ ecimal numbers.
   ``c``            Annotate with unicode ``c``\ haracters.
   ``s`` (default)  plot ``s``\ horthand.
   ``f``            plot to ``f``\ ile.
   ===============  ==============================================

For investigation of a patterns matching behavior, the ``\run`` command
may be used.

.. data:: \run dfa test-seq-re
    
       Runs all test sequences derived from ``test-seq-re`` on the given
       ``dfa`` and prints the termination state to the standard output.  An
       ``A`` represents the position where acceptance occurred, the ``^``
       denotes the furthest position that the analyzer went.

Multiple test sequences can be specified conveniently in regular expression for
as the second argument to the ``\run`` command. The set of test sequences
consists of all paths that may be taken through the specified regular
rexpresion's DFA. The following code fragment investigates a pattern that
can carry an arbitrary repetition of letters and double-colons.

.. code-block::cpp

    define {
       X        ([a-z]|::)+
       \run {X} "foo:12"|"bar!"
    }

The ``\run`` command takes an expansion of ``X`` as first argument. This is
the DFA on which the test sequences will be applied. The second argument is
a regular expression of a DFA that contains two sequences, namely ``foo:12``
and ``bar!``. Those are the sequences to be run on ``{X}``. The result to be
seen on the screen is the following.

    example.qx:4:: run on '{X}'
    example.qx:4::
    example.qx:4::   |b|a|r|!|
    example.qx:4::         A   
    example.qx:4::
    example.qx:4::   |f|o|o|:|1|2|
    example.qx:4::         A   ^
    example.qx:4::
    example.qx:4:: run <terminated>

The matching of ``bar!`` ended right after the ``r`` since the ``!`` is not a
repeatable element. However, with ``foo:12``, the lexer need to step until the
``1`` to see that ``:`` is not followed by a second ``:``--which would be a
repeatable element in ``([a-z]|::)+``.

The ``define`` section can be used to an extend that modes describe
patterns in terms of single shorthands or single macros.  As a consequence,
the pattern-action pairs become very readable.  Below, a boxed definition
of two example patterns ``WHITESPACE`` and ``IDENTIFIER`` displays the
idea.
     
.. code-block:: cpp

    mode MINE {
        {WHITESPACE}                   { } // do nothing
        {IDENTIFIER \P{Script=Latin}}  => QUEX_TKN_IDENTIFIER(Lexeme);
    }

Following this strict approach supports the separation of *pattern
definition* and *pattern matching behavior*. 

Token
#####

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
                  ...
              }
      
   The token identifiers need to be separated by semi-colons. Adding a ``=``
   and a numeric value (:ref:`sec:basics-number-format:`) to the token
   definition sets a specific value as token identifier. Token identifiers
   enter the global namespace of the generated code as 'token prefix' + 'name'.
   The default token prefix is ``QUEX_TKN_``.  More on token identifiers is
   delivered in section :ref:`sec:token-id-definition`.

   .. note:: 

      Token identifiers in the ``token`` section are specified without prefix.
      By default the prefix is ``QUEX_TKN_``. It can be adapted with the
      command line option ``--token-id-prefix``.

.. data:: repeated_token

   The ``repeated_token`` section selects some token ids for the usage of
   efficient token repetition.  Instead of multiple token objects being
   produced, the same token object is sent multiple times until the repetition
   count is achieved.  
   
   A practical application of this can be considered in indentation based
   lexical analysis :ref:`sec-indentation` (off-side rule).  There, a single
   less indented line may cause multiple closing scopes. Each closed scope is
   notified by a ``DEDENT`` token. Instead of putting `n` ``DEDENT`` tokens
   into the queue, a single token can now be prepared with the repetition count
   of `n`. The content of the ``repeated_token`` section are the names of token
   identifiers which are subject to repetition.

   .. code-block:: cpp

         repeated_token {
                  ...
                  TOKEN_NAME;
                  ...
         }

.. data:: token_type

   Quex generates a default token class or struct for the lexical analyzer
   containing a 'text' and a 'number' member. If this is not sufficient,
   customized token classes or structs may be defined in the ``token_type``
   section (chapter :ref:`sec:token`).

Additionally, an external token identifier file can be specified on the 
command line using the option ``--external-token-id-file``. An external
token class can be specified by ``--external-token-class``.


.. _sec:top-level-paste:

Lexer Class
###########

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

.. rubric:: Footnotes

.. [#f1] Quex's regular expressions extend the POSIX regular expressions by queries 
         for unicode properties :ref:`sec:re-unicode-properties` and regular expression 
         algebra :ref:`sec:pattern`.

.. [#f2] Argument types let Quex verify constraints at the time of the macro call, 
         rather when arguments are actually used somewhere down the call tree. The 
         early emergence of miss-use facilitates error analysis tremendously.

.. [#f3] A macro with no arguments is functionally equivalent to a shorthand.

.. [#f4] The latin paradigm of 'divide et impera', indeed, shows very useful in
         engineering, namely the reduction of systems into well-defined smaller 
         subsystems of low complexity. Once the containment of all small-complexity 
         subsystems is maintained, the larger system can be controlled. Nevertheless,
         the author wishes to express his extreme disdain towards its political 
         implementation. The strategy of breaking up existing powers into smaller
         groups causing rivalries and dispute has caused a tremendous amount of
         bloudshed around the world :cite:`Xypolia2016`.        
         
