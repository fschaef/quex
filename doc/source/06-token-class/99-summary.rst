Summary
=======

This chapter focussed on customization of token classes. The default token
class is practical when lexical analysis is separated from lexeme
interpretation. Then, a token only needs to carry the lexeme. If a token is
supposed to carry, for example the lexeme's interpretation as a floating point
number, other members are required. Further, the token class' implementation
relies on the operating systems memory allocation. Other, possibly more
efficient schemes, can be applied the customized implementations of the copy
and take-text functions. The first section showed how Quex can generate a token
class by means of a formal description in a ``token_type`` section. A second
section explained the requirements on a completely manually written token class
and how it needs to be included. The latter case becomes necessary, for
example, when token classes are provided by parsing frameworks.


