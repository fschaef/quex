Token Class Generation
######################

The top-level section ``token_type`` may contain a formal description of a
token class to be generated. A Quex-generated token class has the advantage
that it complies automatically to all requirements of a lexical analyzer
engine. The default token classes for C and C++ are also defined in a
``token_type`` section and located in ``CppDefault.qx`` and ``CDefault.qx`` in
Quex's code base.  Inside the ``token_type`` section, the following subsections
specify the class and its surrounding. 

data::name  space::space::space::name;

   Defines the name and name space of the token class. Nested namespaces are
   separated by ``::`` from utmost to innermost name space. The right-most name
   specifies the name of the token class.

data::file_name file-name;

   Defines the name of the file into which the token class is to be written.

The most essential part of a token class/struct definition are the member
variables.  There are three categories, namely ``standard``, ``distinct``, and
``union``. Each category has its own subsection for variable definition.  A
variable definition inside such a subsection follows the following schemes.

    .. code-block:: cpp

           x : uint32_t;
           y : char[8];
           z : CShape*;

The first definition specifies a member called ``x`` which is of type
``uint32_t``. The member ``y`` is defined as a character array which may carry
at maximum 8 characters, and member ``z`` is supposed to point to an object of
class/struct ``CShape``. The order of member definitions corresponds to the
order in which they are defined in code. In C and C++ this directly affects the
order of memory packaging.

data::standard { ... }

    In this sections one ore more of the standard members, namely ``id``,
    ``line_n``, or ``column_n`` may be defined. The following example shows the
    definition of these members for the default token class.

    .. code-block:: cpp

       standard {
           id       : uint32_t;
           line_n   : size_t;
           column_n : size_t;
       }

    Any other name specified for a ``standard`` member causes an error. The 
    minimum information carried by a token is the token identifier ``id``. To
    signalize explicitly that this is not present, the ``noid`` flag must be
    set.

data::noid;

    The ``noid`` flag specifies, that the token class does not carry a token id.


data::union { ... }

    In C/C++ it is possible to occupy one and the same piece of memory with
    more than one variable by means of so called ``union``-s. This only works
    if the members are set mutually exclusively. Consider the following example. 

    .. code-block:: cpp

       union {
            name  : uint8_t[16];
            value : float;
       }
    
    The members ``name`` and ``value`` together occupy only the amount of bytes
    required for the largest member (16byte), instead of the sum of all sizes.
    Since, they occupy the same memory, any assignment to ``name`` changes the
    setting of ``value`` and in general also vice versa.  

data::distinct { ... }

    If two ore more members may be used at the same time in the same token,
    ``union`` is not appropriate. Such member variables need each one a
    distinct space in memory. Members of this type must be specified in a
    ``distinct`` subsection. 

Any variable defined in ``standard``, ``distinct``, or ``union`` may be used
in named arguments of brief token senders, such as ``value`` in 

.. code-block::cpp

   mode EXAMPLE {
       ...
       {MY_PATTERN} => QUEX_TKN_EXAMPLE(value=12); 

A token is constructed, copied and destructed by means of the ``constructor``,
``copy``, and ``destructor`` sections. In those sections the implicit
argument ``self`` refers to the token of concern. 

data::constructor { ... }

    The codes in brackets is executed upon construction time. In C++,
    constructors of class members are called implicitly and do not require
    explicit calls. Class members which require allocation upon assignment must
    be tagged with a value that tells about their 'virginity'. This way, the
    destructor is able to remove referred content.

data::copy { ... }

    This section defines how a token ``self`` is copied from another, provided
    by ``Other``.

data::destructor { ... }

    This section defines the destruction of a token. In C++, destructors of
    members are called implicitly and do not require explicit calls. Class
    members that require allocation and still have their 'virginity' must not
    be deleted/freed.

data::inheritable;

    If this flag is specified, the token class is setup to be inheritable (C++)
    and a virtual destructor is implemented. Consequently, the token object
    contains a virtual function table which requires extra memory (which is
    about 8 byte on a 64bit machine).  

data::take_text { ... }

    Implicit arguments: 
    ::data self -- reference to the token
    ::data LexemeNull -- the global zero-terminated lexeme object of zero size.
    ::data Begin (LEXER_lexatom_t) -- points to beginning of the text to be absorbed.
    ::data End (LEXER_lexatom_t) -- points behind the last lexeme to be absorbed.

    The ``take_text`` function is concerned with the assignment of a character
    string to a token class member. It is, for example, used for the
    implementation of brief token senders, where lexeme is passed to the token.

.. note::

   Copying each lexeme into a token relying on the operating system's memory
   allocation may have an impact computational performance. On approach to to
   avoid this, is to use the 'tiny stdlib' which comes along with Quex. It
   allocates a large chunk of memory at once from which malloc allocates tiny
   chunks quickly without OS interaction.  Another approach is to only refer to
   lexemes in the buffer, without copying them (not relying on the terminating
   zero).  Then, however, the lexemes must be reallocated when the buffer content
   changes, see mode event handler ``on_buffer_before_change``.

data::body { ... }

    The content of this section is pasted into the body of the token class'
    defintion without modification.  Here, it is possible to define additional
    members, ``friend`` declarations, ``static`` member functions or anyhting
    else that may appear in a class/struct definition.

data::repetition_n = member-name;

    Specifies the token member which carries the repetition number, in case
    that the token shall be repeatable without creating a token instance for
    each repetition. Only those tokens can be repeated which are tagged with
    ``\repeatable`` in the token id section. By default, the repetition number
    is stored in member ``number``, i.e. 

    .. code-block::cpp

       repetition_n = number; 

    A token-id marked as ``\repeatable`` shall not use the repetition counter
    ``number`` for any other purpose. Only for non-repeatable tokens, that
    member is freely usable. To avoid such situations, it may make sense to 
    have the repetition number stored in a dedicated member.

data::header { ... }
data::footer { ... }

    Code inside the brackets following the ``header`` keyword is pasted at
    the beginning of the token definition file. ``footer`` content is pasted
    at the end of the token definition file.

.. note::

   Any type name used must be made available!  This means, that definitions or
   header files which define used names must be mentioned in the ``header``
   code section.

If the command line option ``--token-class-only`` is specified, Quex only
generates a token class. Such a token class may either be used as a starting
point for further manual definition, or as a token class to be used by multiple
lexical analyzers. The command

.. code-block:: bash

    > quex --token-class-only

Generates a default token class in ``Lexer/Lexer-token`` for C++. The header of
the token class file contains a special section that provides command line
arguments telling Quex about the class' particularities. For the default token
class it looks like the fragment below.

.. code-block:: cpp

    /* <<<QUEX-OPTIONS>>>
     *   --token-class                    Token
     *   --lexatom-type                   uint8_t
     *   --token-id-type                  uint32_t
     *   --token-line-n-type              size_t
     *   --token-column-n-type            size_t
     *   --token-repetition-n-member-name number
     *   --token-class-support-take-text
     * <<<QUEX-OPTIONS>>>
     */

A region framed by the tags ``<<<QUEX-OPTIONS>>>`` is interpreted as if it was
specified on the command line. This way, the generator facilitates the usage of
the token class in multiple lexical analyzers.

.. rubric:: Footnotes

.. [#f1] The ``take_text()`` function becomes obligatory, when the *string 
         accumulator* is used.
         
