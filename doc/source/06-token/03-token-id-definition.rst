..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

.. _sec:syntax-token-identifiers:

Token Identifiers
=================

Specifying binary numbers can
facilitate the identification of token-id categories. In the following
example, only math operators have the last bit set.

.. code-block:: cpp

   token { 
        DIV  = 0b0000.0001; MULT  = 0b0001.0001;
        PLUS = 0b0011.0001; MINUS = 0b0100.0001;
        // ... all other values must have the last bit set to zero.
   }

Based on this setup, it is possible to identify whether there is an operator by
checking only the last bit of the token-id, such as in the following C-code
fragment.

.. code-block:: cpp

   if( token->id & 0x1 ) { // bit 0 set?
       // 'token->id' is either PLUS, MINUS, MULTIPLY, OR DIV
       ...
   }

Adding a ``\repeatable`` mark at the end enables implicit token repetition.
This lets a token object carry information about repeated sequential
occurrences of the same token-id.

.. code-block:: cpp

   token {
       OPENING_BRACKET = 815 \repeatable;
       CLOSING_BRACKET \repeatable;
   }


For patterns that occur frequently in a sequence implicit token repetition
reduces the amount of token contructions.  This helps, for example, in
languages where scopes are opened and closed by higher or lesser indentation
:ref:`sec-indentation`. There, a single lesser indentation may close multiple
scopes with the ``DEDENT`` token.  Instead of pushing `n` ``DEDENT`` tokens
into the token queue, a single token can be prepared with the repetition count
of `n`. The interaction of user, lexer and engine in that case is shown in
:numref:`fig:basic-concepts-top-level-sequence-diagram-repeated-token-source`.

.. _fig:basic-concepts-top-level-sequence-diagram-repeated-token-source:

.. figure:: ../figures/sequence-diagram-repeated-token.svg
   :scale: 60%
   :align: center
   
   Receiving a reference to a same repeated token trice without
   further interaction with the analyzer's engine.
 Which one is meant shall be clear
from the context.  Named constants to be used as token identifiers are
specified in a ``token`` section such as the following. 

.. code:: cpp

    token {
        OP_PLUS; OP_MINUS; OP_DIVISION; OP_MULTIPLICATION;
    }

By default each token identifier name is associated automatically with a unique
integer. It is possible, though, to define numeric constants explicitly.  A
sophisticated design of token identifiers lets one do some tricks. For example,
token id groups may be expressed in terms of a signalling bit. In the following
example, assume four token ids associated with math operators, namely ``DIV``,
 ``PLUS``, ``MINUS``, ``MULTIPLY``, and ``DIV``.  Let the numeric values be 
 chosen so that only operators have bit zero set, such as below.

.. code-block:: cpp

   token { 
        TERMINATION   = 0b0000.0000;
        UNINITIALIZED = 0b1000.0000;
        DIV           = 0b0000.0001;
        MULTIPLY      = 0b0001.0001;
        PLUS          = 0b0011.0001;
        MINUS         = 0b0100.0001;
   }

Based on this setup, it is possible to identify operators by a single operation
as in the following C-code fragment.

.. code-block:: cpp

   if( token->id & 0x1 ) { // bit 0 set?
       // 'token->id' is either PLUS, MINUS, MULTIPLY, OR DIV
       ...
   }

External Token Identifier Definitions
#####################################


Parser generators such as bison :cite:`donnelly2004bison` and  ANTLR
:cite:`parr2013definitive` may provide token identifier definitions themselves.
Assuming that the files are provided in the target language (C or C++), Quex
may scan those files for token identifier names. This is done with the goal to
*supervise the consistency* of provided token identifiers and their usage. An
external token-id definition file may be passed on the command line 
following the option ``--external-token-id-file``.

The parsing of external files is very rudimental and far from a semantic
interpretation. Quex does *not understand* the values which are associated with
the token identifiers. Consequently, the functionality to generate unique
numeric constants for token identifiers cannot be provided. Since this is an
essential feature of the ``token`` section, the ``token`` section itself
becomes impossible. The usage of external token id definition files and the
``token`` section are *mutually exclusive*.

When token ids are defined externally, *all* token ids must be defined in the
external file, somewhere. This includes the implicit token ids for
``TERMINATION`` and ``UNINITIALIZED``. With indentation handling activated, the
token ids for ``INDENT``, ``DEDENT``, and ``NODENT`` must be defined. All token
identifiers provided must contain the appropriate token prefix.  The
consistency of numeric values for token ids remains completely in the hands of
whatsoever or whosoever writes the external token id file.

.. note::

   Quex does try to parse the external file according to the given language
   (``-language C`` or ``--language C++``). It tries, for example, to dive into
   included files since it can detect ``#include`` statements.  However, it
   does so without any understanding of circumstances such as conditional
   preprocessor statements.

   If Quex really fails to parse external token identifier definitions, the
   file's content must be translated into the content of a ``token`` section.
   The author of this text has never heard of such necessities, though.

On the command line, the external token id file can be specified by the
``--foreign-token-id-file`` option followed by the name of the file.  For
example, if a parser generator creates a token id file called
``my-token-ids.hpp`` the corespondent command line is

.. code-block:: bash

    > quex ... --foreign-token-id-file my-token-ids.hpp 

If the token ids there are specified in the namespace 'token::' and 
all have the prefix ``TK_`` the ``--token-id-prefix`` option must
be used additionally.

.. code-block:: bash

    > quex ... --foreign-token-id-file my-token-ids.hpp \
               --token-id-prefix       token::TK_

In case that a header contains definitions which may be confused with token id
definitions, the region in the file may be specified. This can be done with 
begin and end triggers as in the following example::

    > quex ... --foreign-token-id-file my-token-ids.hpp  yytokentype  '};' 

Then, the scanning of token ids starts with the line where ``yytokentype``
appears and ends with the next occurrence of '};'. When the aforementioned
command line is applied to a file containing the following code fragment,
then only the token ids ``INTEGER`` and ``STRING`` will be considered.

.. code-block:: cpp

    namespace Example {
        namespace BisonicParser  {
            ...
            struct token
            {
                enum yytokentype {
                    INTEGER = 258
                    STRING  = 259
                };
            ...

The command line option ``--foreign-token-id-file-show`` triggers the display
of all token identifiers that have been detected in the given token-id
specification file.  When applied to the aforementioned file, the corespondent
output will be

.. code-block:: bash

    note: Token ids found in file 'my-token-ids.hpp' {
    note:     Example::BisonicParser::token::INTEGER => 'INTEGER'
    note:     Example::BisonicParser::token::STRING  => 'STRING'
    note: }

The name space to which the findings are attributed depends on what 
was passed to the option ``--token-id-prefix``. 

