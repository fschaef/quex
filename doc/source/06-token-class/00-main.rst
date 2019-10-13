Token Class Design
==================

The purpose of a lexical analyzer is to find meaning in a sequential stream of
lexatoms. Meaning is expressed in terms of tokens, i.e.  instances of a token
class (or, a ``struct`` in C). The minimum amount of meaning a token may carry
is information about the *category* which it matched. A numeric representation
of this category is called a token identified, i.e. a *token-id*. A ``+`` sign,
for example, may match the regular expression ``\+`` and trigger the
creation of a token with the *token-id* ``OPERATOR_PLUS``. For many
patterns, such as arithmetic operators ``+``, ``-``, or brackets ``(`` and
``)``, only the category is relevant. Other patterns, such as numbers and names
carry further information which emerges from *interpretation*. The lexeme
``"0x42"`` in the C programming language, for example, matches a pattern
designed for hexadecimal numbers. Its interpretation is an object of type
integer with the decimal value of 66.

.. _table_default_token_class

.. table:: Members of the default token class.

   ==============  ===================  ======================================
   name            type                 meanining
   ==============  ===================  ======================================
   id              uint32_t             token identifier 
   text            LEXER_lexatom_t*     zero-terminated lexeme string
   number          size_t               general use integer number  
   column_n        size_t               (optional) column number of lexeme
   line_n          size_t               (optional) line number of lexeme
   ==============  ===================  ======================================

Depending ones understanding of lexical analysis, it may consist solely of
*pattern matching*, or of *pattern matching* and *lexeme interpretation*.  The
according design decission determines whether a token class carries interpreted
data, or not. Quex's default token class expresses a preference towards a
separation between pattern matching, to be accomplished by the lexer, and
interpretation. Its members are shown in :ref:`table_default_token_class`.
Besides the mandatory token-id ``id``, it carries a member ``text`` to carry a
lexeme and an integer member ``number``. The later may be used for auxiliary
information about the lexeme or the token. When column and/or line number
counting is activated, the generated token class, also, provides the members
``line_n`` and ``column_n`` which tell about the location of a token's
occurrence. 

The default token class  is applicable to any conceivable language, because it
is able to carry all necessary information about a matching pattern and its
lexeme.  Its generality is a direct consequence of the separation of lexical
analysis from lexeme interpretation.  If lexeme interpretation is supposed to
happen as part of the lexical analysis process, i.e. at matching time, then the
token needs to carry more information.  Also, the token structure becomes
language dependent.  In that case, a customized token class must be provided.
It can either completely be written manually, or Quex may be instructed to
generate a token class based on some basic information.  

.. toctree::
   :maxdepth: 4

   01-generated.rst
   02-manual.rst
   99-summary.rst

