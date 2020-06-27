Unary Modifications
===================

The ``\Sanitize`` command is an irreversible unary operation. It leaves
``\Empty`` unchanged and transforms ``\Nothing`` and ``\Universe`` into
``\Empty``. As mentioned earlier, ``\Empty`` does not expose any attribute of
dysfunctionality, and is therefore *functional*. The result of sanitization is
always a functional DFA. Consequently, the complement of any sanitized DFA is
always dysfunctional. In particular, the complement of the ``\Empy`` is
``\Universe``.  Indeed, sanitization of any singular DFA results in ``\Empty``
as displayed in :numref:`tab:syntax-modifications-sanity`.  

..  _tab:syntax-modifications-sanity:

.. table:: ``\Sanitize`` applied on singular DFAs.

  +-----------------+------------------------+---------------------------+
  |                 | Singular DFA           | Result of ``\Sanitize``   |
  +=================+========================+===========================+
  | functional      | ``\Empty``             | ``\Empty``                |
  +-----------------+------------------------+---------------------------+
  | dysfunctional   | ``\Nothing``           | ``\Emtpy``                |
  |                 +------------------------+---------------------------+
  |                 | ``\Universe``         | ``\Empty``                |
  +-----------------+------------------------+---------------------------+

