..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

Stall Conditions
----------------

A lexer may possibly stall, if mode transitions happen without progress in
the input stream. This can happen in the following ways. 

  * ``undo()`` is applied without any mode transition.

      The following lexer undoes ``go`` as soon as it is matched, matches
      it again, and undoes it again. This continues infinitely.

      .. code-block:: cpp

        mode X { "go" { self.undo(); } }

  * ``undo()`` in a sequence of iterating mode transitions.

      The lexer below undoes the input, as soon as ``go`` appears in mode 
      ``X``, i.e. restarts right before ``go`` and enters ``Y``. ``Y`` 
      does the same thing before re-entering ``X``. This continues infinitely.

      .. code-block:: cpp

         mode X { "go" { self.undo(); self.enter_mode(Y); } }
         mode Y { "go" { self.undo(); self.enter_mode(X); } }

  * Mode transitions happen inside ``on_entry`` or ``on_exit`` handlers. 
  
      Below, a lexer is defined, that immediately transits to ``X`` upon
      entry of ``Y``. ``X`` on the other hand immediately transits
      to ``Y`` upon entry. This continous infinitely.

      .. code-block:: cpp

         mode X { 
            on_entry { self.enter_mode(Y); }
            "go" { self.enter_mode(Y); }
         }
         mode Y { 
            on_entry { self.enter_mode(X); }
         }

These issues can be avoided. First, ``undo()`` is only to be used with regards
to applying a different interpreter mode to analyze the current input. The
pattern that triggers the transition shall not have any lexeme in common with a
pattern that triggers ``undo()`` in a target mode. The following lexer still
stalls because pattern ``"GO"|"go"`` in mode ``X`` shares the lexeme ``go``
with pattern ``[a-z]+`` in mode ``Y``.

.. code-block:: cpp

   mode X { "GO"|"go" { self.undo(); self.enter_mode(Y); } }
   mode Y { [a-z]+    { self.undo(); self.enter_mode(X); } }

Second, mode transitions in ``on_entry`` or ``on_exit`` are best avoided
completely. Finally, the statement ``self.enter_mode(X)`` becomes obfuscated if
it would result in anything else than a mode transition to ``X``.


