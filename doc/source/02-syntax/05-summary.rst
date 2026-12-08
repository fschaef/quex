..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2023 Frank-Rene Schaefer; 
..

Summary
-------

Table :numref:`tab:basic-concepts-top-level-summary` summarizes all top-level sections 
of a source file as input to the lexical analyzer generator.

.. _tab:basic-concepts-top-level-summary:

.. table:: Main sections and their functionality.

  +----------+------------------------+--------------------------------------------------+
  | Subject  | Name                   | Functionality                                    |
  +==========+========================+==================================================+
  |          | ``start = ...;``       | Defines the initial mode for analysis.           |
  |          +------------------------+--------------------------------------------------+
  | Behavior | ``mode { }``           | Mode definition.                                 |
  |          +------------------------+--------------------------------------------------+
  |          | ``define { }``         | Pattern definition.                              |
  +----------+------------------------+--------------------------------------------------+
  | Token    | ``token { }``          | Definition of token identifiers.                 |
  |          +------------------------+--------------------------------------------------+
  |          | ``token_type { }``     | Definition of a token class.                     |
  +----------+------------------------+--------------------------------------------------+
  | Lexer    | ``body { }``           | Additional content to the lexer's class.         |
  | Class    +------------------------+--------------------------------------------------+
  |          | ``constructor { }``    | Additional code to the lexer's constructor.      |
  |          +------------------------+--------------------------------------------------+
  |          | ``reset { }``          | Additional code to the lexer's reset function.   |
  |          +------------------------+--------------------------------------------------+
  |          | ``destructor { }``     | Additional code to the lexer's destructor.       |
  |          +------------------------+--------------------------------------------------+
  |          | ``print { }``          | A print function to print a lexer's content.     |
  +----------+------------------------+--------------------------------------------------+
  | Memento  | ``memento { }``        | Additional content for a lexer's memento.        |
  | Class    +------------------------+--------------------------------------------------+
  |          | ``memento_pack { }``   | Code to be executed when a memento is packed.    |
  |          +------------------------+--------------------------------------------------+
  |          | ``memento_unpack { }`` | Code to be executed when a memento is unpacked.  |
  +----------+------------------------+--------------------------------------------------+
  | Code     | ``header { }``         | Code to be pasted at lexer's file head.          |
  |          +------------------------+--------------------------------------------------+
  |          | ``footer { }``         | Code to be pasted at lexer's file end.           |
  +----------+------------------------+--------------------------------------------------+
