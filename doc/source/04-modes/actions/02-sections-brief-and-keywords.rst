..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

``brief`` and ``keyword_list``
--------------------------

The mode subsections ``brief`` and ``keyword_list`` enable a concise specification
of patter-action pairs.  In these sections no ``=>`` operator is required.  A
``brief`` section applied a common scheme for all related tokens. Its tokens
share a common prefix, which does not have to be specified. Further, the
argument lists are also the same and controlled by a set of flags.  That is a
lengthy section of operators such as

.. code-block:: cpp

    ...
    "="  => QUEX_TKN_OP_ASSIGNMENT(LexemeNull);
    "+"  => QUEX_TKN_OP_PLUS(LexemeNull);
    "-"  => QUEX_TKN_OP_MINUS(LexemeNull);
    "*"  => QUEX_TKN_OP_MULT(LexemeNull);
    "/"  => QUEX_TKN_OP_DIV(LexemeNull);
    ...

is provided more concisely as

.. code-block:: cpp

    brief (N) OP_ {
        "=" ASSIGNMENT; "+" PLUS; "-" MINUS; "*" MULT; "/" DIV;
    }

A precise definition of the ``brief`` subsection is given below.

.. describe:: brief ['(' flags ')'] [brief-prefix] '{' list of(re identifier ';') '}'
    
   Defines a list of pattern-action pairs by a list of pairs of regular
   expressions ``re`` and  brief token identifiers. The final token id name is
   composed of the global token id prefix, the *brief prefix*, and the brief
   token identifier. 
   
That is, with a given token id prefix ``QUEX_TKN_``, the
following ``brief`` subsection

.. code-block:: cpp

  brief MINE_ { "something"  SOME; }

is equivalent to a line

  "something" => QUEX_TKN_MINE_SOME;

The flags in optional brackets, namely ``L``, ``N``, or ``ì`` are 
explained in table :ref:`tab_flags_for_brief`.

.. _tab_flags_for_brief:

.. table:: Flags passed to ``brief``.

   ======  ====================================================
   Flag    Meaning
   ======  ====================================================
   ``L``   pass ``Lexeme`` exeme pointer to token.
   ``N``   pass ``LexemeNull`` to token. 
   ``t``   define ``i``\ dentifiers implicitly.
   ======  ====================================================


``L``  lets the ``Lexeme`` be passed to each token sender. That is, a
pattern-action pair ``[a-z]+ => QUEX_TKN_WORD(Lexeme);`` can be expressed as

  .. code-block:: cpp
   
     brief (L) { [a-z]+   WORD; }

The ``LexemeNull`` is passed to the token, when ``N`` is specified. The
expression ``"hello"|"bonjour" => QUEX_TKN_GREETING(LexemeNull);`` can be 

  expressed as

   .. code-block:: cpp

     brief (L) { "hello"|"bonjour"  GREETING; }

When ``i`` is specified, the used token identifers do not have to be defined
explicitly in the ``token`` section.  The *brief prefix* may optionally be used
to define a string to be pasted at front of the token identifier, such as in 

.. code-block:: cpp

     brief TYPE_ { int INT; float FLOAT; }

is equivalent to 

.. code-block:: cpp

     "int"   => QUEX_TKN_TYPE_INT;
     "float" => QUEX_TKN_TYPE_FLOAT;

When many similar patterns are involved, the ``brief`` section supports
transparency by its concise way of patter-action definition.  For
pattern-action pairs where the pattern is a plain string the even more
convenient ``keyword_list`` section may be used.  For example, the list of
pattern-pairs as shown below

.. code-block:: cpp

   "for"      => QUEX_TKN_KEYWORD_FOR(LexemeNull);
   "while"    => QUEX_TKN_KEYWORD_WHILE(LexemeNull);
   "until"    => QUEX_TKN_KEYWORD_UNTIL(LexemeNull);
   "break"    => QUEX_TKN_KEYWORD_BREAK(LexemeNull);
   "continue" => QUEX_TKN_KEYWORD_BREAK(LexemeNull);

is equivalent to 

.. code-block:: cpp

   keyword_list (uN) KEYWORD_ { 
      "for"; "while"; "until"; "break"; "continue"; 
   }

The precise definition of the ``keyword_list`` section follows.

.. describe:: keyword_list ['(' flags ')'] [brief-prefix] '{' list of (identifier whitespace) '}'

   Defines a list of pattern-action pairs by a list of whitespace separated
   keywords.  The regular expression for a keyword is taken as the last element
   of the token identifier name. With the given *brief prefix* the token
   identifier name is composed as describe for the ``brief`` section. For
   example,::
   
      keyword_list MINE_ { "Word" } 

   is equivalent to

   .. code-block:: cpp

      "Word" => QUEX_TKN_MINE_Word;

   The flags ``L``, ``N`` and ``i`` work the same way as for the ``brief``
   section. The complete list of flags passed to ``keyword_list`` is given
   in table :ref:`tab_flags_for_keyword_list`.

.. _tab_flags_for_keyword_list:

.. table:: Flags passed to ``keyword_list``.

   =============== ====================================================
   Flag            Meaning
   =============== ====================================================
   ``u`` (default) ``uppercase`` token identifiers. 
   ``l``           ``lowercase`` token identifiers. 
   ``L``           pass ``Lexeme`` exeme pointer to token.
   ``N``           pass ``LexemeNull`` to token. 
   ``i``           define ``i``\ dentifiers implicitly.
   =============== ====================================================

With the ``u`` flag token id names correspond to keywords in *uppercase*.
That is, a keyword `Word` is reported as `QUEX_TKN_WORD`.  With ``l`` token id
names correspond to keywords in *lowercase*.  That is, a keyword `Word` is
reported as `QUEX_TKN_word`.


The requirements on the DFAs in the keyword list is that they match only a
single lexeme, that the first letter falls has the Unicode Property *ID_Start*
plus the ``_`` which is not included in *ID_Start*, at the time of this
writing.  The second character has the Unicode Property *ID_Continue*.  Any
means syntactical means mentioned in the previous chapters may be used to
describe them. For example,

.. code-block:: cpp

        define       { TYPE_PREFIX Type_ }
        mode EXAMPLE { keyword_list (u) { {TYPE_PREFIX}_integer }

is equivalent to

.. code-block:: cpp

        mode EXAMPLE { "Type_integer" => QUEX_TKN_TYPE_INTEGER; }
