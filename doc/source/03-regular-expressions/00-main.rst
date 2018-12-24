Pattern Definition
==================

Pattern matching state machines are specified in terms of regular expressions
:cite:`Friedl2006mastering`.  The syntax follows a scheme that has been
popularized by the tool 'lex' :cite:`Lesk1975lex`. It includes elements of
*extended POSIX regular expressions* :cite:`Spencer1994regex` and POSIX bracket
expressions. This facilitates the migration from and to other lexical analyzer
generators and test environments.  Additionally, some non-standard commands for
the definition of character sets are provided which access the *Unicode
Properties* database [#f1]_.

The first section introduces basic elements of regular expressions. A short
discussion on character set operations follows. Another section explains the
means to query the Unicode database.  Then, a section elaborates on pre- and
post-contexts conditions for regular expressions. Two sections on *DFA algebra*
and *cut/concatenate arithmetic* seal the discussion on regular expression
syntax.

.. toctree::
   
    01-basic-re.rst
    02-character-sets.rst
    03-unicode-properties.rst
    04-context.rst
    05-edit-distance.rst
    06-dfa-algebra.rst
    07-anti-pattern.rst 
    07-subset-pruning.rst

.. rubric:: Footnotes

.. [#f1] The syntax used follows *Unicode Regular Expressions* (Unicode UTR #18) 
         only partly.

