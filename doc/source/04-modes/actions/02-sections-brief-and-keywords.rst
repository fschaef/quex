``brief`` and ``keywords``
--------------------------

The token sending can be done even more concisely relying on specific
subsections tagged with ``brief`` and ``keywords``. In these sections no ``=>``
operator is required.  A ``brief`` section, contains pattern action pairs
given by regular expressions on brief token names. Further, the homogeneous
construction of token objects is specified in terms of flags.
That is a lengthy section of operators such as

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
    
   Definition of a list of pattern-action pairs by a list of pairs of regular
   expressions ``re`` and  brief token identifiers. The related token identifier
   is contructed by the concatenation of the token id prefix, the *brief prefix*,
   and the brief token identifier. That is, with a given token id prefix ``QUEX_TKN_``,
   the following ``brief`` subsection

   .. code-block:: cpp

      brief IDENTIFIER_ { "something"  SOME; }

   is equivalent to a line
    
      "something" => QUEX_TKN_IDENTIFIER_SOME;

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

      defines token identifies implicitly, such that they do not need to
      be mentioned in the ``token`` definition section.


   The *brief prefix* may optionally be used to define a string to be pasted
   at front of the token identifier, such as in 

   .. code-block:: cpp

         brief TYPE_ { int INT; float FLOAT; }

   is equivalent to 

       .. code-block:: cpp

          "int"   => QUEX_TKN_TYPE_INT;
          "float" => QUEX_TKN_TYPE_FLOAT;

The convenience of ``brief`` sections becomes obvious when many simple patterns
need to be defined.  When regular expressions are plain strings and the related
token-id can be designated accordingly, the even more convenient ``keyewords``
section may be used.  For example, the bank of patterns for some keywords as
show below

.. code-block:: cpp

   "for"      => QUEX_TKN_KEYWORD_FOR(LexemeNull);
   "while"    => QUEX_TKN_KEYWORD_WHILE(LexemeNull);
   "until"    => QUEX_TKN_KEYWORD_UNTIL(LexemeNull);
   "break"    => QUEX_TKN_KEYWORD_BREAK(LexemeNull);
   "continue" => QUEX_TKN_KEYWORD_BREAK(LexemeNull);

is equivalent to 

.. code-block:: cpp

   keywords (uN) KEYWORD_ { 
      "for"; "while"; "until"; "break"; "continue"; 
   }

The precise definition of the ``keywords`` section follows.

.. describe:: keywords ['(' flags ')'] [brief-prefix] '{' list of (identifier ';') '}'

   Definition of a list of pattern-action pairs solely by a list of semi-colon
   separated keywords.  The regular expression for a keyword is taken as the
   last element of the token identifier name. For example,::
   
      keywords { word; } 

   is equivalent to

   .. code-block:: cpp

      word => QUEX_TKN_word;

   The optional flags ``u``, ``l``, ``L``, ``N``, and ``ì`` modify the token
   sending as follows.

   .. describe:: u

      lets the according token identifier be specified in uppercase letters
      of the original. That is, a keyword `key` is then reported as `QUEX_TKN_KEY`.

   .. describe:: l

      lets the according token identifier by specified in lowercase of the
      original. That is, a keyword `Key` is then reported as `QUEX_TKN_key`.

   .. describe:: L

      lets the `Lexeme` be passed to the token's sender. That is,
      the according pattern-action pair is

       .. code-block:: cpp

          key => QUEX_TKN_key(Lexeme);

   .. describe:: N

      lets the `LexemeNull` be passed to the token's sender. That is,
      the according pattern-action pair is

       .. code-block:: cpp

          key => QUEX_TKN_key(LexemeNull);

   .. describe:: i

      defines token identifies implicitly, such that they do not need to
      be mentioned in the ``token`` definition section.

   The optional *brief prefix* works in exact the same way as in ``brief``.



