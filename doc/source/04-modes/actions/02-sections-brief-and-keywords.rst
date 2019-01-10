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
   token identifier. That is, with a given token id prefix ``QUEX_TKN_``, the
   following ``brief`` subsection

   .. code-block:: cpp

      brief MINE_ { "something"  SOME; }

   is equivalent to a line
    
      "something" => QUEX_TKN_MINE_SOME;

   The flags in optional brackets, namely ``L``, ``N``, or ``ì`` are 
   explained below.

   .. describe:: L

      lets the ``Lexeme`` be passed to each token sender. That is,
      a pattern-action pair ``[a-z]+ => QUEX_TKN_WORD(Lexeme);`` can be 
      expressed as

      .. code-block:: cpp
       
         brief (L) { [a-z]+   WORD; }

   .. describe:: N

      lets the ``LexemeNull`` be passed to each token sender. The
      expression ``"hello"|"bonjour" => QUEX_TKN_GREETING(Lexeme);`` can be 

      expressed as

       .. code-block:: cpp

         brief (L) { "hello"|"bonjour"  GREETING; }

   .. describe:: i

      defines token identifiers implicitly, such that they do not need to
      be mentioned in the ``token`` definition section.


   The *brief prefix* may optionally be used to define a string to be pasted
   at front of the token identifier, such as in 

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

      word => QUEX_TKN_MINE_Word;

   The optional flag ``u`` and ``l`` adapt the token id name as follows.

   .. describe:: u

      Generates the token id name from keyword in *upper case*.  That is, a
      keyword `Word` is reported as `QUEX_TKN_WORD`.

   .. describe:: l

      Generates the token id name from keyword in *lower case*.  That is, a
      keyword `Word` is reported as `QUEX_TKN_word`.

   The flags ``L``, ``N`` and ``i`` work the same way as for the ``brief``
   section.  

The requirements on the DFAs in the keyword list is that they match only a
single lexeme, that the first letter falls has the Unicode Property *ID_Start*
and the second character has the Unicode Property *ID_Continue*.  Any means 
syntactical means mentioned in the previous chapters may be used to describe
them. For example,

.. code-block:: cpp

        define       { TYPE_PREFIX Type_ }
        mode EXAMPLE { keyword_list (u) { {TYPE_PREFIX}_integer }

is equivalent to

.. code-block:: cpp

        mode EXAMPLE { "Type_integer" => QUEX_TKN_TYPE_INTEGER; }
