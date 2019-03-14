..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

Indentation Counting / Off-Side Rule
====================================

With the rise of structured programming :cite:`Knuth1980early`,
:cite:`Campbell1980programming`, the concept of nested *statement blocks*
emerged as a means to express control flow.  For automated interpretation of
nested blocks, lexical expressions are required to detect a block's begin
and end. This leads directly to the use of markers in the input stream, 
such as curly brackets ``{`` for opening a block and ``}`` for closing it. 
In actual programming, for the sake of readability, nested blocks are often 
indented, such as shown in the C-like code fragment below. 

.. code-block:: cpp

   while( 1 + 1 == 2 ) {
       if( check(This, That) ) {
           something(Else);
           break;
       }
       make();
   }

Indeed, the *indentation of nested blocks* has become indispensable for
programs which are subject to human reflection. The following code fragment
would do exactly the same as the aforementioned one, but is almost unreadable:: 

   while(1+1==2){if(check(This,That)){something(Else);break;}make();}

The efficiency of human reflection on content relates directly to the clarity
of its expression. In programming, computational efficiency and robustness can
only be achieved, if the code exhibits a certain degree of clarity.  Since
indentation is such a crucial means for clarity, it does not come as a surprise
that practically almost every statement block in any program is indented.

Indentation:
    *Indentation* is a measure for the extend of whitespace between the 
    beginning of a line and its first non-white space character.

Thought through to its logical conclusion, lexical markers for blocks in the
input stream become redundant once indentation block boundaries can be
automatically detected.  This realization has influenced the design of a
variety of programming languages such as Python :cite:`Rossum1995python` and
Haskell :cite:`Hudak2007` (in some cases when braces are omitted), Occam
:cite:`May1984occam`, CoffeeScript :cite:`Bates2012programming`, F#
:cite:`Syme2007expertFs`, Inform 6/7 :cite:`Nelson2006natural`,
reStructuredText :cite:`Goodger7302restructuredtext`, and YAML
:cite:`Ben2005yaml`.  In a language designed with this approach, the
aforementioned code might be rewritten as follows.
        
.. code-block:: python

    while 1 + 1 == 2:
       if check(This, That): 
           something(Else)
           break
       make()

The removal of the redundant lexical markers ``{`` and ``}`` results in less
visual noise. To achieve this, however, the lexer must automatically produce
block delimiters from indentation.  The specification of an ``<indentation:>``
tag activates this required so-called *off-side rule* behavior
:cite:`hutton1990parsing`.  Once the tag is present, even if left empty, the
lexer sends ``INDENT``, ``DEDENT``, and ``NODENT`` tokens depending on a
detected higher indentation, lower indentation, or the same indentation
compared to the indentation of the previous line. For a more fine-grained
control, the event handlers ``on_indent``, ``on_dedent``, and ``on_nodent`` may
be customized.  Table :ref:`tab_indentation_events` shows token-ids related to
indentation counting, their correspondent event handlers and their meaning.

.. _tab_indentation_events:

.. table:: Token identifiers and event handlers related to indentation detection.

   ============ =================================== ======================= 
   Token-Id      Meaning                             Related event handler  
   ============ =================================== ======================= 
   ``INDENT``    nested block opens                  ``on_indent``          
   ``DEDENT``    nested block closes                 ``on_dedent``
   ``NODENT``    indentation same as previous line   ``on_nodent``          
   ============ =================================== ======================= 

While an empty tag ``<indentation:>`` is sufficient to activate an automated
detection of indentation blocks and sending appropriate tokens, it is possible
to customize the indentation detection procedure by a set of parameters.  
Following the scheme for line and column counting, parameters can be specified
inside the tag by means of the syntax below.

        <regex> '=>' <name> ';'

where ``name`` can be one of: ``whitespace``, ``suspend``, ``newline``,
``suppressor``, or ``bad`` as shown in table
:ref:`tab_indentation_parameters`.  The ``<regex>`` may be any regular
expression that results in a DFA without pre- or post-context.  These
parameters span the design space of possible indentation based languages.
It is possible to set up any philosophy of *tabs vs. spaces* (see section
:ref:`sec_tabs_vs_spaces`).  Newline suppressors may be, for example, 
``_``, ``^``, or an odd number of ``\`` followed by whitespace, or none 
at all. Comments may be designed at will.  Depending on the definition 
of ``bad``, as soon as indentation character occurs which is contrary 
to the preferred philosophy, the lexer calls the ``on_indentation_bad`` 
event handler.

.. _tab_indentation_parameters:

.. table:: Parameters of the ``<indentation: ...>`` tag.

   ================  ===========================================================
   Parameter         Meaning
   ================  ===========================================================
   ``newline``       Pattern after which whitespace counts as indentation.
   ``whitespace``    Definition of 'whitespace' at the beginning of a line.
   ``suspend``       If whitespace is followed by suspend, no count.
   ``suppressor``    If ``newline`` is preceded by ``suppressor``, no counting. 
   ``bad``           If line begins with ``bad``, notify 'bad indentation'.
   ================  ===========================================================

The next code fragment shows a mode setup for indentation handling. 

.. code-block:: cpp

    define {
        NL_SUPPRESSOR  "\\\\"*"\\"[ \t]*
        MIXED_WS       ([ ]+"\t")|([\t]+" ")
        CLEAN_WS       [ ]*|[\t]*
    }

    mode EXAMPLE :
    <indentation:
        \r?\n           => newline;
        {NL_SUPPRESSOR} => suppressor;
        {CLEAN_WS}      => whitespace;
        {MIXED_WS}      => bad;
        "#"             => suspend;
        "//"            => suspend;
    >
    <skip_range: "#" "\n">
    {
        ...
    }

``whitespace`` is defined so that indentation can be either spaces or
tabulators exclusively. Thus, zealots of *tabs* and zealots of *spaces* are both 
tolerated, as long as they consistently abide by their own paradigm.
Whenever a line begins with a mix of spaces and tabs, it is considered ``bad``. 
A ``newline`` can either consist of a sole *line feed* (``\n``, Unicode 0x0A), or 
*carriage return* followed by *line feed* (``\r\n``, Unicode 0x0D, 0x0A). ``suppressor`` 
is defined, so that an odd number of backslashes followed by any or none space 
character prevents ``newline`` from triggering indentation counting. 

The first non-whitespace of a line may be of two kinds. If it starts with
a something that matches ``suspend``, then indentation handling is suspended
for this line. Else, the indentation is considered and according indentation
events trigger.

The ``suspend`` ensures that indentation is ignored, if a line starts with ``#``
after whitespace.  Upon occurrence, the input stream is reset before
the ``#`` and the next analysis step is applied. The mode ``EXAMPLE`` is
prepared for this event with the ``<skip_range: ...>`` tag, which lets it
ignore anything until newline.

For the further discussion, let ``⏎`` denote newline, ``→`` denote tabulator,
and ``␣`` denote space. Let column counting be setup, so that
spaces count as 1 column and tabulators are aligned on a grid of 4 columns
width (see :ref:`sec_linen_and_column_counting`). 

.. note::

   Ignored regions which may appear inside the indentation space and must be
   webbed into the ``whitespace`` definition. For example, the regular expression
   ``\"[^\"]\"`` added to the possible repeated whitespace characters permitts
   the usage of comments inside quotes at the beginning of a line, while still
   counting it as indentation whitespace. However, the following does not work!
   
   .. code-block:: cpp
   
      <indentation: 
       ([ \t]|\"[^\"]*\")+ => whitespace; > // BAD!

   The problem with this definition is, that set of *everything but a quote*
   defined as ``[^\"]``, swallows newline which is by default ``\n``.
   Whitespace may not eat neither one of the DFAs for ``newline``,
   ``suppressor`` or ``suspend``.  Assuming the definition of ``suppressor`` as
   ``\\``, the *everything but a quote* expression should become ``[^\"\n\\]``.
   The following is an example of a functional indentation specification that
   skips quoted comments while treating them as indentation space.

   .. code-block:: cpp
   
      <indentation: 
        "\\"                    => suppressor;
        ([ \t]|\"[^\"\n\\]*\")+ => whitespace;  // GOOD!
      > 

   The following input produces an ``INDENT`` in the second line,
   because anything before ``print`` is ignored. Its indentation is the same as
   in the third line, so there only ``NODENT`` is sent.

   .. code-block:: literal
       :linenos:
       :emphasize-lines: 2,3
   
       if True:⏎
       ␣"german"␣etwas()⏎
       ␣␣␣␣␣␣␣␣␣␣something()⏎

The first example explains basic indentation counting mechanisms.

.. code-block:: literal
    :linenos:
    :emphasize-lines: 1,4

    if True:⏎
    ␣␣␣␣print "hello world"⏎
    →   print "bonjour, le monde"⏎
    exit

When the lexer detects ``⏎`` after the colon in the first line, it starts
indentation counting. It walks along the four spaces ``␣`` of the second line
until it reaches ``p``. It then resets the input pointer to the position right
before it and notifies the indentation handler that an indentation of 4 has
occurred. The indentation handler recognizes an indented block and sends the
``INDENT`` token. After greeting the world, the next newline ``⏎`` lets the
lexer re-enter indentation counting. However, since the line contains nothing
but spaces and newline, no indentation is detected. Only, line 4, indentation
counting walks along the tabulator ``→`` until it reaches the second print
command. The indentation handler is notified about an indentation of 4. It
recognizes no difference to the last line and sends ``NODENT``. The last line
directly begins with non-whitespace.  The indentation handler is notified, it
recognizes lesser indentation and sends ``DEDENT``.  Let the input now be as
follows.

.. code-block:: literal
    :linenos:
    :emphasize-lines: 1,3,5,6

    print "hello "␣␣\⏎
    ␣␣␣␣␣␣"world"⏎
    print "bonjour, "\\\␣␣␣→ ␣␣⏎
    ␣␣␣␣␣␣"le monde"⏎
    while not foobar():␣␣␣␣\\⏎
    ␣␣␣␣do_something();\⏎
    do_more()⏎
    exit

In this example, the lines 1 and 3 end with an odd number of backslashes before
the newline. The definition of ``suppressor`` also tolerates whitespace after
the backslashes. Consequently, the initial whitespace in the lines 2 and 4 are
not considered indentation. Line 5, however, has an odd number of backslashes,
which does not disable newline. Indentation counting is activated for line
6 and the ``INDENT`` token is sent upon the first non-whitespace character
in that line. Since, the newline there is preceded by a backslash, line 7
is not subject to indentation counting. Only, the last line, which starts
with non-whitespace, triggers the sending of a ``DEDENT`` token.  The 
effect of a ``suspend`` definition is explained alongside the following
example.

.. code-block:: literal
    :linenos:
    :emphasize-lines: 3

    if is_ok():⏎
    →   do_something()⏎
    # some comment⏎
    →   do_more()⏎
    exit

After the first newline appeared, and the first ``INDENT`` has been sent, there
is a ``#`` right at the beginning of line 3. However, since it is identified as
the beginning of a comment, no indentation handling is triggered. No ``DEDENT``
token is sent. Instead, the mode starts the next analysis step, finds that ``#`` is
the beginning of a skip-range expression and skips it. The end of the
skip-range expression, though is newline. Thus, indentation counting
immediately starts at line 4. However, since, no indentation has changed no
``INDENT`` is sent. Only in the last line, where ``exit`` appears at the
beginning of the line, the final ``DEDENT`` token is produced. The example
below shall explain the effect of newline and suppressed newline directly
after indentation.

.. code-block:: literal
    :linenos:
    :emphasize-lines: 3

    if True:⏎
    ␣␣␣␣do_something()⏎
    ␣␣␣␣␣␣␣␣⏎
    ⏎
    ␣␣␣␣do_more()⏎
    ␣␣␣␣␣␣␣␣\⏎
    ␣␣␣␣\⏎
    \⏎
    exit

Line 2 is indented, so a ``INDENT`` is sent. Line 4 is even more indented, but
since it ends with newline, it is empty and has no effect on indentation
counting. No further ``INDENT`` is sent in line 4 and no ``DEDENT`` is sent in
line 5. Suppressed newline behaves exactly the same. The lines 7, 8 and 9
neither trigger a ``INDENT``, nor a ``DEDENT``, nor a ``NODENT`` token.
However, the final line starts with non-whitespace and triggers a ``DEDENT``.
Depending on one's philosophy, some configurations of indentation may be
considered bad. In the aforementioned specification of ``bad`` was defined as a
mixture of tabs and spaces. An example is given below.

.. code-block:: literal
    :linenos:
    :emphasize-lines: 2,3

    if True:⏎
    ␣␣→ do_something()⏎
    →   ␣␣do_more()⏎

In line 2, as soon as the first tabulator appears it matches the ``bad``
pattern which triggers the ``on_indentation_bad`` event handler. The second
type of error which may occur is *misfitting dedentation*.

.. code-block:: literal
    :linenos:
    :emphasize-lines: 3

    if True:⏎
    ␣␣␣␣while True:⏎
    ␣␣␣␣␣␣␣␣do_something()⏎
    ␣␣␣␣␣␣do_more()⏎

In line 4 of the example above, the indentation of 6 spaces does not fit any
open indentation level. Line 2 opened a block with an indentation of 4 spaces
and line 3 opened a block with 8 spaces. In that case, the ``on_indentation_misfit``
event handler is triggered. 

Previous paragraphs indicated how the indentation counting process can be
customized.  What remains is to discuss the customization of automated token
sending. In particular, the ``NODENT`` token might be redundant in may cases.
One way to deal with it, is by assimilating its token-id to something carrying
the meaning of 'statement delimiter'.

   token { 
       ...
       NODENT = STATEMENT_END;
       ...
   }

Thus, a ``NODENT`` arrives at the parser as a statement delimiter. Another way
to adapt the token sending process, and do possibly other things too, is by
writing event handlers related to indentation counting. The list of available
event handlers has already been given in table :ref:`tab_indentation_events`. 
Below, they are discussed in detail.


.. describe:: on_indent: (Indentation, ColumnN, LineN)

    This event handler is called whenever an indentation is occurred, right before
    the first non-whitespace character is treated. The default behavior is

        on_indent => QUEX_TKN_INDENT()

    That is, it sends a token ``QUEX_TKN_INDENT``.

.. describe:: on_dedent: (CloseN, Indentation, ColumnN, LineN)

    Whenever a lower indentation closes one or more nested indentation 
    block, this event handler is called. The default behavior is to send
    either ``CloseN`` tokens of type ``DEDENT``. If the ``DEDENT`` token-id
    is setup for repetition, a repeated token is sent with ``CloseN`` as
    repetition count. The default behavior is either,

    .. code-block:: cpp

        on_dedent {
            for(int i=0; i < ClosenN ; ++i) {
                self.send(QUEX_TKN_DEDENT);
            }
        }

     Or, if ``DEDENT`` has been setup to carry repetition counts,

     .. code-block:: cpp

        on_dedent {
            self.send_n(QUEX_TKN_DEDENT, CloseN);
        }

It has not been discussed yet, that by a single lower indentation more than
one indentation block may be closed. This is demonstrated here.

.. code-block:: literal
    :linenos:
    :emphasize-lines: 4

    if True:⏎
    ␣␣␣␣while True:⏎
    ␣␣␣␣␣␣␣␣if True:⏎
    ␣␣␣␣␣␣␣␣␣␣␣␣do_something()⏎
    exit

The ``exit`` in the last line closes three indentation blocks: the one at
column 4 (opened in line 2), the one at column 8 (line 3), and the one at
column 12 (line4).  Consequently, three ``DEDENT`` tokens need to be sent.
Instead of stacking 3 tokens into the token queue, it may make sense to 
allow ``DEDENT`` to carry the repetition count.::

   repeated_token { DEDENT; }

Then, automatically the default ``on_dedent`` handler will be set it up 
accordingly.

.. describe:: on_nodent: (Indentation, ColumnN, LineN)

   This handler is called on the incidence that the current line does 
   neither close nor open an indentation block, nor is there a newline, nor
   is there a suppressed newline. 

.. describe:: on_indentation_misfit 

   *raises:* ``E_Error_OnIndentationBad``

   Whenever an indentation occurs, which is lower than the currently
   open indentation block but which does not coincide with any 
   nesting indentation block, then this handler is called.

   .. describe:: Indentation

      The indentation that has occured.

   .. describe:: IndentationStackSize

      The number of currently open indentation blocks.

   .. describe:: IndentationStack(i)

      Delivers the indentation number 'i' from the current 
      indentation blocks.

   .. describe:: IndentationUpper

      Delivers the smallest indentation level that is greater than the current.

   .. describe:: IndentationLower

      Delivers the greatest indentation level that is smaller than the current.

   .. describe:: ClosedN

      Number of closed indentation levels.


.. describe:: on_indentation_bad

   *raises:* ``E_Error_OnIndentationBad``

   Whenever the DFA matches which identifies a bad indentation line, this
   handler is called.

In some cases, it might be desirable not to stop lexical analysis upon bad
indentation characters. Then, however, it must be secured, that something else
catches it. If ``bad`` matches a mixture of spaces and tabs, then there must be
either a skipper or a pattern inside the mode that digests it. A simple
``<skip: [ \t\n]>`` as shown below, does the job.  The detection of a bad
indentation character should have its consequences. The treatment must
implemented in the ``on_indentation_bad`` event handler. A setup of
bad-character skipping and error-tolerating can be seen below.

.. code-block:: cpp

    mode EXAMPLE : 
    <indentation: (" "*"\t")|("\t"*" ") => bad;> 
    <skip: [ \t\n]>
    {
        ...
        on_indentation_bad { 
            self.error_code_clear_this(E_Error_OnIndentationBad);
            std::cout << self.line_number() << ":";
            std::cout << "Warning: Bad indentation character!\n"; 
        }
    }

As a brief overview, the code fragment below sets up the event handlers to
mimic the default behavior of automatic indentation-based token sending.

.. code-block:: cpp

   mode EXAMPLE : <indentation: ...>
   {
       on_indent { self_send(QUEX_TKN_INDENT); }
       on_dedent { for(int i=0; i<ClosedN ; ++i) self.send(QUEX_TKN_DEDENT); }
       on_nodent { self_send(QUEX_TKN_NODENT); }
       on_indentation_misfit {
           self.error_code_set_if_first(E_Error_OnIndentationMisfit);
           self.send(QUEX_TKN_TERMINATION);
       }
       on_indentation_bad {
           self.error_code_set_if_first(E_Error_OnIndentationBad);
           self.send(QUEX_TKN_TERMINATION);
       }
       ...
   }


Interference with Pattern Matching
==================================

Indentation counting is triggered by a howsoever defined marker 'newline'.
For it to trigger, it must not be devoured by something else. Let a mode
contain a pattern like this.::

     "\n"+  => QUEX_TKN_VULTURE();

Here, indentation counting can never trigger--since the ``VULTURE``
pattern eats it away. A newline at the end of a pattern, which is not put back
also prevents indentation counting. This happens, for example, with a pattern
designed to skip over a 'comment until newline'.::

     "#"[^\n]*\n  => QUEX_TKN_COMMENT(Lexeme);   // dysfunctional

Such a situation can be healed requesting newline as a post-context instead
of being part of the core pattern.::

     "#"[^\n]*/\n  => QUEX_TKN_COMMENT(Lexeme);  // functional

Since newline devouring patterns are an issue for indentation handling, Quex
warns about any interferences. The skippers are designed to cooperate with the
indentation counting automatically, if possible. Else, a warning is issued.


Tabs vs. Spaces
===============

Surveying the discussions on the web on *tabs vs. spaces*, that the debate on
this issue might not settle any time soon. The 'tolerating consistency'
approach, as discussed earlier in this section, might pacify peaceable zealots.
Nevertheless, the key points of discussion are listed below as a guideline for
language design decisions. 

.. describe:: Pro Spaces

    #. A space is always one column in any editor, in a file, or on any 
       hardware.  There is no definite width of a tabulator.

    #. Spaces are visible as what they are. Tabs are only visible when 
       being interpreted as some number of spaces.

.. describe:: Pro Tabulators

    #. Tabs provide an encoding-inherent compression mechanism: Spaces 
       require N characters for an indentation, tabulators only 1. 

    #. Misfitting indentation is impossible.

    #. A viewer may adapt the indentation width to the user's preferences 
       simply by specifying a 'tabulator display width parameter'.

    #. On viewers with non-mono-spaced fonts, tabs are the only means
       to achieve vertically aligned columns.

    #. Traditionally, tabs jump to predefined columns. Since, this 
       behavior is similar to indentation, it may cause the least amount
       of astonishment.

Once a development team has made a decision, then editing tools should be
configured to support the translation of tabulators into spaces or spaces into
tabulators. Then, the difference only exists underneath the hood and the urge
of discussion may dissolve. After all this pacifying talk, the following script
'``subdue.sh``' is intended to cater the needs of the not so peaceable fanatic,
who wants to focus on actions and not on debates.

.. code-block:: bash
    :caption: subdue.sh

    #! /usr/bin/env bash
    # PURPOSE: Convert a text file towards the *only true* indentation type.
    #          NO WARRANTY. USE AT OWN RISK.
    #     $1 target file
    #     $2 needed indentation type: 'tabs' or 'spaces'
    #     $3 number of spaces per tab. 
    # EXAMPLE:
    #     for file_name in $(find ./ -name "*.c"); do 
    #          bash ./subdue.sh $file_name spaces 4
    #     done
    # (C) Frank-Rene Schaefer; License: MIT.
    #______________________________________________________________________________
    IFS=; read -r -d '' program <<- \
    _______________________________________________________________________________
    BEGIN {
        while( spaces_per_tab-- ) { spaces = spaces " "; }
        if     ( need=="spaces" ) { bad="\t";   good=spaces; }
        else if( need=="tabs" )   { bad=spaces; good="\t"; }
        else                      { print "tabs or spaces?"; exit(-1); }
    }
    match(\$0, /^[ \t]*[^ \t]/) {                   # Only replace at begin of line
        tmp=substr(\$0, RSTART, RLENGTH-1); 
        gsub(bad, good, tmp);
        \$0=tmp substr(\$0, RLENGTH);
    }
    { print; }
    _______________________________________________________________________________
    tmp_file=$(mktemp)
    awk -v need=$2 -v spaces_per_tab=$3 "$program" $1 > $tmp_file
    mv $tmp_file $1

