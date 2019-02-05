..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

Tags
====

Previous sections elaborated on the most essential mode characteristics as they
are pattern-action pairs and incidence handlers. This section introduces mode
tags and what they accomplish. Mode tags follow the ':' in the mode definition 
after the base mode list, if there is any. Mode tags are specified in arrow 
brackets. The tag ``something`` in mode 'EXAMPLE' below demonstrates a typical
mode tag appearance.::

      mode EXAMPLE : BASE0 BASE1 BASE2 
         <some_tag: ...> 
      {
      } 

The following list may serve as explanation and reference of all available mode
tags.

.. dada:: <counter: ...>

   Specifies the line and column number counting behavior. This is discussed
   in detail in :ref:`line-and-column-counting`.

.. data:: <indentation: ...> 

   A mode that is equipped with this tag contains an indentation base scope 
   detection, i.e. the offset rule. An empty tag is enough. The ellipsis
   stands for possible definitions of indentation spaces, newlines, newline 
   suppressors, bad indentation characters, etc. Indentation based scopes
   are handled in a dedicated section (see :ref:`sec:indentation-scopes`).

   TODO: mention, that 'comment' may be defined more than once.
   TODO: mention, that comments mentioned in 'indentation' are considered
         'indenting whitespace'. Comments outside (skippers, mode patterns)
         trigger an indentation at the moment they occur.
   TODO: comments that are indentating whitespace are subject to buffer 
         handling, i.e. the buffer must be large enough to hold them.
         (normal indentation is not subject, it is completely skipped).

   TODO: skippers, indentation, etc. can now use arbitrary REs
   TODO: comments require skip_range and the like to be defined 
         additionally.


.. data::   <inheritable: arg> 

   The tag ``inheritable`` has been discussed in section :ref:`sec:inheritance`.

.. data::  <exit: arg0 arg1 ... argN>      

.. data::  <entry: arg0 arg1 ... argN>      

   The tags ``entry`` and ``exit`` have been discussed :ref:`sec:transitions`.

