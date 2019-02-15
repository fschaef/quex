..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

Pitfalls
=========

The robustness of lexical analysis relies upon the distinct relationship
between cause and effect.  Furthermore, a robust design must *prevent
surprises* that potentially jeopardize the safety of a system [#f1]_.
Preventing unexpected behavior, however, requires awareness about the
indwelling sources of astonishment in the underlying process. This section
investigates such pitfalls and explains their origin. 

.. toctree::

    01-pattern-matching.rst
    02-stall-conditions.rst

.. rubric:: Footnotes

   [#f1] Interestingly, the engineering approach that associates *lack of 
         determinism* with *malfunction* seems to exist also in biological 
         organisms.  There is evidence, that the processing of novelty and 
         processing of error share a common substrate in the human brain 
         :cite:`Wessel2012SurpriseAE`. 
