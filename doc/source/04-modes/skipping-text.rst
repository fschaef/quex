Skipping Content
================

An input stream may contain regions which are not relevant for pattern
detection.  In programming languages, for example, whitespace is used to indent
code in a way that it is more convenient to read.  Comments in code may carry
crucial information  for the human reader, but are irrelevant for the execution
of programs. Large strants of DNA might be beyond consideration and are to be
skipped. This subsection discusses mechanisms to implement such a skipping of
irrelevant content.

The easiest way to skip content is by using one of the skipping tags ``skip``,
``skip_range``, or ``skip_nested_range`` at the beginning of a mode. The most 
intuitive skipper that ``skip`` which skips over characters from a given code
point range.

.. data:: <skip: [ character-set ]>

    Skips any character mentioned in the character set. It is the glue between
    the lexemes. Characters from this range remain unconsidered by any pattern
    match inside the mode. 
    
    
This, for example is suited to skip whitespace as in the following example.

.. code-block:: cpp

   mode EXAMPLE : <skip: [ \n\t]> {
       ...
   }

Skipper have the advantage that they are faster than equivalent implementations
with patterns. Further, they reduce the requirements on the buffer size.
During skipping, it is not required that the begin of the lexeme remains inside
the buffer boundaries. 

What happens behind the scenes is the following: The skipper enters the 
race as all patterns with a higher priority than any other pattern in the
mode. If it matches more characters than all other patterns, then it wins
the race and it enters the 'eating mode' where it eats everything until the
first character appears that does not fall into the specified skip character
set. Note, in particular that within a given mode

.. code-block:: cpp

   mode X : <skip: [ \t\n]> {
       \\\n  => QUEX_TKN_BACKLASHED_NEWLINE;
   }

The pattern ``\\\n`` starts to match on the first backslash and ends after the
newline. There is nothing that stops the matching before the newline, even if
it is mentioned as to be skipped. Skipping is only relevant, if a lexeme starts
with a character from the skipped range. The aforementioned code will send the
token ``QUEX_TKN_BACKLASHED_NEWLINE``.  If the skipper dominates a pattern
definition inside the mode and error message is issued.

.. data:: <skip_range: start-re end-re>

   This option allows to define an optimized skipper for regions that are of no
   interest and which are determined by delimiters. In order to define a
   skipper for C/C++ like comments one could write::

      mode MINE : 
      <skip_range:  "/*" "*/"> 
      <skip_range:  "//" "\n"> {
          ...
      }

   when the ``skip_range`` option is specified, there is an incidence handler
   available that can catch the incidence of a missing delimiter, i.e. if an
   end of file occurs while the range is not yet closed. The handler's name is
   ``on_skip_range_open`` as described in
   :ref:`_sec-usage-modes-characteristics-incidence-handlers`. The ``start-re``
   can be an arbitrary regular expression. The ``end-string`` must be a linear
   string.

   .. note:: 
   
      The ``skip_range`` cannot produce a behavior that conforms to the C++
      standard. To be compliant a lexical analyzer must cope with the following
      as a line of comment

      .. code-block:: cpp

           // Hello \ this \
              is \
              a comment

      Characters cannot be exempted during a ``skip_range`` run, such as the
      newline is exempted above by backslash. A standard conform C++ comment
      skipping may be achieved by the pattern-action pair below.

      .. code-block:: cpp

            mode X { 
                ...
                "//"([^\n]|(\\[ \t]*\r?\n))*\r?\n   { }
                ...
            }

      The general form of a comment with exempted patterns is 

      define {
         \macro COMMENT(dfa BEGIN, dfa END, dfa SUPPRESSOR):
                {BEGIN}([:\Not{\Last{{END}}:]|({SUPPRESSOR}{WHITESPACE}*{END}))*{END}
                
      }

          {COMMENT "//" "\n" "\\"}
          {COMMENT "//" "\n" "\\"[ \t]+}

      .. code-block:: cpp

              {BEGIN}([:inverse({EOE}):]|({SUPPRESSOR}{WHITESPACE}*{END}))*{END}    { }

      where ``BEGIN`` is the opening pattern, ``EOE`` is the last character of the
      end delimiter, ``SUPPRESSOR`` is a pattern that prevents the end-delimiter 
      from delimiting, ``END`` is the end delimiter, and ``WHITESPACE`` is describes
      whitespace. 


.. data::   <skip_nested_range: start-re end-re> 

   A nested range skipper makes it easy to comment out regions that 
   already contain a comment. For example, to comment out a code 
   fragment in 'C' such as the following,

   .. code-block:: cpp

         some command;       /* Do something      */
         some other command; /* Do something else */

   all comment end-delimiters would have to be omitted, i.e. replaced
   by something like "*_/", so that they do not terminated the comment. 
   A nested skipper keeps track of the number of opened comments. With a
   specification as::

      mode MINE : 
      <skip_nested_range:  "/*" "*/"> {
         ...
      }

   the code fragment above could be commented out by placing the "/*" and "*/"
   before and behind it without having to change any delimiter.

   .. code-block:: cpp

         /* 
            some command;       /* Do something      */
            some other command; /* Do something else */
         */

   .. warning:: 
   
      Nested range skipping is a very nice feature for a programming language.
      However, when a lexical analyzer for an already existing language is to
      be developed, e.g.  'C' or 'C++', make sure that this feature is *not*
      used. Otherwise, the analyzer may not be standard compliant!

