..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

Lexeme Related Variables
========================

Actions related to matches have access to set of variables that communicate the
matched lexeme [#f1]_. Their meaning is shown in :ref:`fig_lexeme_variables`.  Their
precise definitions are listed in :ref:`table_variables_implicit_lexemes`.

.. _fig_lexeme_variables:

.. figure:: ../../figures/lexeme-variables.*

   Variables related to the current match's lexeme.

.. _table_variables_implicit_lexemes:

.. table:: Implicit variables and their type, if they occur.

   ==============    ===================   ===========================================
   name              type                  meanining
   ==============    ===================   ===========================================
   ``Lexeme``        ``pointer(LEXATOM)``  pointer to beginning of zero-terminated
                                           begin of currently matched lexeme.

   ``LexemeBegin``   ``pointer(LEXATOM)``  pointer to beginning of currently matched
                                           lexeme (without terminating zero).

   ``LexemeEnd``     ``pointer(LEXATOM)``  pointer to first lexatom after the
                                           currently matched lexeme.

   ``LexemeL``       ``SIZE``              length of current lexeme in number of 
                                           lexatoms; shorthand for ``LexemeEnd 
                                           - LexemeBegin``.

   ``LexemeNull``    ``pointer(LEXATOM)``  global constant pointing to a lexeme
                                           of length zero [#f2]_.
   ==============    ===================   ===========================================

.. warning:: ``Lexeme``, ``LexemeBegin``, and ``LexemeEnd`` point  into 
        the lexer's buffer. It can only be assumed to be at its position 
        until the event of *buffer change*.  ``Lexeme`` can only be assumed 
        to be zero-terminated at the time when the match occurs, inside 
        the according action.  

        The default token class copies the lexeme. An alternative would be to
        store its length or the end of lexeme alongside. In that case, however,
        it must be guaranteed that the handler ``on_buffer_before_change``
        re-allocates a new habitat and updates the pointers properly.

The setting of these variables is only guaranteed, if they are mentioned by in
the according action explicitly by their name. The following code would be dysfunctional.

.. code-block:: cpp

        header {
        #  define CAMOUFLAGE Lexeme
        }
        mode EXAMPLE { 
           [a-z]+ { self.send_string(CAMOUFLAGE); } 
        }

``Lexeme`` is hidden behind ``CAMOUFLAGE`` inside the action related to
``[a-z]+``. Assuming, that ``Lexeme`` is not required, there is no reason to
pay the computational effort for zero termination. The aforementioned code is
not safe to work.

.. rubric:: Footnotes

.. [#f1] In C and C++, they are actually defined as preprocessor macros and 
         they are only active arround the generated code segments. If they 
         are not used, no computation time is consumed.  

.. [#f2] For performance reasons, token objects are not initialized before
         new content is assigned. In cases, where only the token-id is set,
         the content of the remaining token object member remain as they
         were when the token has been used the last time. This potentially 
         confusing behavior may be avoided by assigning some default values 
         at every match--such as the ``LexemeNull`` to the member ``.text``.

