Lexatom Loaders
===============

Byte loaders provide plain, uninterpreted, and unformatted data from an
arbitrary input source.  A lexer, however, runs on integers stored in a
sequence of equally sized cells of memory, called the *buffer*. The integer
sequence needs to comply to the *input encoding* for which a lexer has been
designed (ASCII/Unicode by default) .  The bridge from the byte loader to the
lexer's buffer is provided by a *lexatom loader*.

Somewhere before 2000 CE, machine readable texts where mostly stored in
encodings where a letter was represented by an integer less than 255 which
could be stored in a single byte. Examples of such encodings are ASCII, the
ISO-8856-* variants, RUSCII, and CP037. In these cases, it is sufficient to
design the state transitions of a lexer, such that the numeric triggers
correspond to the encoding's values for the triggering characters. A state
transition on character ``a`` would correspond to a transition on the numeric
value of 97 (0x61). This concept can be extended to any encoding where
character representations are stored in code units of equal size. UTF32, for
example stores each character in four bytes. If the lexer's engine is generated
for encodings where a character corresponds 1 to 1 to its code units, then no
translation is required. Then, the *plain lexatom loader* can be applied which
solely passes the data from the byte loader into the lexer's buffer.  

Alternatively, Quex may generate a DFA with state transitions triggering on
numbers according to a fixed-size code unit encoding, such as ASCII or UTF32. A
*converting lexatom loader*, then, translates the incoming data before filling
the lexer's buffer. This approach is more flexible, since one and the same
engine may be fed with a variety of encodings only by switching the converter's
source encoding.  The core procedure of translating a byte stream into a stream
of lexatoms happens inside an object defined by the interface class called
``Converter``. The converting lexatom loader manages the placement of the
``Converter``\ s output, i.e. the lexatoms, into the lexer's buffer. Any 
implementation of a conversion must happen in a derived class of ``Converter``.
Quex provides pre-cooked converters for the GNU IConv library and
IBM's ICU library.

A lexer's constructor receives pointers to a ``ByteLoader`` and a ``Converter``
object. If a ``NULL``, ``nullptr``, or ``0`` is passed as ``Converter`` pointer
to the constructor, then plain lexatom loading is applied. It takes the
converter and plugs it into a converting lexatom loader to provide the lexer
buffer's input.  A lexer operating on the plain byte stream, is therefore
specified as shown in the example below.



In the following example, a lexer is provided with a converting lexatom loader
based on GNU's IConv library setup to decode UTF8 data streams to Unicode.
``LexerUnicode`` shall represent the name of the generated lexer in the
directory referenced by ``./``.

.. code-block:: cpp
    #include <LexerUnicode>  
    #include <./lib/quex/converter/iconv/Converter_IConv>  
    #include <./lib/quex/converter/iconv/Converter_IConv.i> 
    #include <./lib/quex/converter/iconv/Converter.i>       

    ...
    size_t           lexatomBitN = sizeof(LexerUnicode_lexatom_t)<<3;
    quex_Converter*  converter = quex_Converter_IConv_new(LextomBitN, "UTF8", NULL);
    LexerUnicode     lex("example.txt", converter);
    LexerUnicode_from_file_name(&lex, "example.txt", converter);
    ...

After the inclusion of the lexer's header ``LexerUnicode``, the required header
for the IConv converter is included. The next two includes paste the
implementation of the IConv converter and the base class ``Converter`` into the
current file.  The converter is allocated and constructed by a dedicated
``*_new`` function which operates analogously to the C++ new-operator.  It
receives the input encoding as well as the output encoding name. Once created,
         a pointer to a ``Converter`` can be passed to the constructor of the
         lexer. The only difference in C is the explicit constructor call, i.e.

.. code-block:: cpp
    ...
    LexerUnicode_from_file_name(&lex, "example.txt", converter);
    ...

When the lexer shall operate directly on the incoming byte stream, the
call is simply 
Passing a ``NULL`` or a ``nullptr`` instead of a 
converter, lets the lexer use a plain lexatom loader. Assuming that
the engine for ``LexerUtf8`` has been generated with ``--encoding UTF8``,
then ``LexerUtf8`` can consume the same input relying on plain
lexatom loading. Upon construction, nothing more is necessary than
the ``nullptr`` as converter.

.. code-block:: cpp
    LexerUtf8   lex("example.txt", nullptr);

In constrast to a byte loader, a lexatom loader implements procedures that go
beyond the plain passing through of data from one API to another.  Lexatom
loaders maintain consistency of the input source, the lexer's buffer, and
possibly an intermediate translation buffer. It is responsible for consistent
loading and stream navigation on lexatom level. While the converting lexatom
loader orchistrates the complete procedure it relies on a ``Converter`` object
to perform its main task. For applications requiring conversion procedures 
beyond the ones provided one must implement a derived class of ``Converter``.

Customization
#############

When lexatom loading is more than plain passing through, it converts a data
stream from one representation into another. Customization means, therefore,
customization of a lexatom loader's ``Converter``. Section
:ref:`sec_byte_loader` described the usage of the base class as the
first member of a derived struct.  In the same way, new structs/classes
can be derived from ``Converter``. The main interface consists of the 
conversion function, namely

.. code-block::cpp 

    E_LoadResult    convert(Converter*          me, 
                            uint8_t**  source, const uint8_t* SourceEnd, 
                            void**     drain,  const void*    DrainEnd);

    bool    initialize(Converter*     me, 
                       const char*    FromCodingName, 
                       E_CodeUnitSize DrainElementSize, const char* ToCodingName);

    /* Tries to convert all lexatoms given in 'source' with the coding
     * specified earlier to _open(...). 'source' and 'drain' are passed as
     * pointers to pointers so that the pointers can be changed. This way the
     * converter can inform the user about the state of conversion from source
     * to drain buffer.
     *
     * BEFORE:         *source              SourceEnd
     *                 |                    |
     *          [      .....................]   source buffer
     *
     *               *drain         DrainEnd
     *               |              |
     *          [....               ] drain buffer
     *
     *       At the beginning, 'source' points to the first lexatom to be
     *       converted. 'drain' points to the place where the first converted
     *       lexatom is to be written to.
     *  
     * AFTER:                          *source                              
     *                                 |     
     *          [                      .....]   source buffer
     *
     *                        *drain 
     *                        |      
     *          [.............      ] drain buffer
     *
     *       After conversion, 'source' points immediately behind the last 
     *       lexatom that was subject to conversion. 'drain' points behind the
     *       last lexatom that resulted from the conversion. 
     *  
     * RETURNS:  true  --> Drain buffer is filled as much as possible with 
     *                     converted lexatoms.
     *           false --> More source bytes are needed to fill drain buffer. */

    ptrdiff_t (*stomach_byte_n)(struct QUEX_NAME_LIB(Converter_tag)*);
    void      (*stomach_clear)(struct QUEX_NAME_LIB(Converter_tag)*);
    /* [OPTIONAL] can be set to '0x0'. 
     *
     * This function is called whenever a conversion discontinuity appears.
     * Such cases appear only when the user navigates through the input
     * stream (seek_lexatom_index(...)), or with long pre-conditions when
     * the buffer size is exceeded. 
     *
     * For 'normal' converters this function can be set to '0x0'. If a converter
     * has an internal 'statefulness' that is difficult to be tamed, then use
     * this function to reset the converter. Actually, the initial reason
     * for introducing the function pointer was the strange behavior of the 
     * ICU Converters of IBM(R).                                              */

    bool    (*initialize)(struct QUEX_NAME_LIB(Converter_tag)*, 
                          const char* FromCodingName, 
                          const char* ToCodingName);
    /* Allows a 'delayed' initialization. E.g., if 'initialize_by_bom_id()' 
     * failed, a default 'FromCodingName' may be applied.                     */

    bool    (*initialize_by_bom_id)(struct QUEX_NAME_LIB(Converter_tag)* me,
                                    E_ByteOrderMark                    BomId);
    /* Initializes the converter according the given BomId. An error during is 
     * reported as 'false'.                                                   */

    void    (*print_this)(struct QUEX_NAME_LIB(Converter_tag)*);
    /* Prints current state of 'this' converter.                              */

    void    (*delete_self)(struct QUEX_NAME_LIB(Converter_tag)*);
    /* Closes the conversion handle produced with initialize(...).      
     * Deletes the object of the derived class.                               */

    int     byte_n_per_lexatom;

    /* Some encodings (such as UTF-8) occupy different number of bytes for
     * different lexatoms. Others, such as ASCII or UCS-4 use the same number
     * of bytes for all lexatoms of the lexatom set. Using the flag, the buffer
     * filler can adapt the seek algorithm for navigation in the lexatom
     * stream.                                                                */

    int     input_code_unit_size;                      /* -1 => undetermined. */
    /* Converters convert input streams of a specific codec. Examples: The 
     * 'code unit' of UTF8 is a byte, the code unit of UTF16 is 2byte.        */

    bool    virginity_f;


