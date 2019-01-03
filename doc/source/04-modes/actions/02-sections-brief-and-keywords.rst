``brief`` and ``keywords``
--------------------------

The mode subsections ``brief`` and ``keywords`` enable a concise specification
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
convenient ``keywords`` section may be used.  For example, the list of
pattern-pairs as shown below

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

   Defines a list of pattern-action pairs by a list of semi-colon separated
   keywords.  The regular expression for a keyword is taken as the last element
   of the token identifier name. With the given *brief prefix* the token
   identifier name is composed as describe for the ``brief`` section. For
   example,::
   
      keywords MINE_ { "Word"; } 

   is equivalent to

   .. code-block:: cpp

      word => QUEX_TKN_MINE_Word;

   The optional flag ``u`` and ``l`` adapt the token id name as follows.

   .. describe:: u

      Uses the keywords string in *upper case* for token id naming. 
      That is, a keyword `Word` is reported as `QUEX_TKN_WORD`.

   .. describe:: l

      Uses the keywords string in *lower case* for token id naming. 
      That is, a keyword `Word` is reported as `QUEX_TKN_word`.

   The flags ``L``, ``N`` and ``i`` work the same way as for the ``brief``
   section.  
