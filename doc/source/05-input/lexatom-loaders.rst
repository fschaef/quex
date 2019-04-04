Lexatom Loaders
===============

Byte loaders provide plain, uninterpreted, and unformatted data from an
arbitrary input source.  A lexer runs on integers stored in a sequence of
equally sized cells of memory, called the *buffer*. A lexer expects a specific
encoding, by default ASCII/Unicode, which needs to be followed by the
integer sequence. The bridge from the byte loader to the lexer's buffer
is provided by a *lexatom loader*.

Somewhere before 2000 CE, texts where mostly stored in encodings where a letter
was represented by an integer less than 255 which could be stored in a single
byte. Examples of such encodings are ASCII and its variants, RUSCII and CP037.
In this case, the lexer only needs to be constructed to fit the particular
encoding. But, no translation or reformatting is required. For these cases
the *plain lexatom loader* is applied that solely passes the data from
the byte loader into the lexer's buffer.  

As long as the lexer is generated for a specific encoding, the buffer may be
filled without any conversions relying on the plain lexatom loader.
Alternatively, Quex may generate a lexer which runs on Unicode and let a
lexatom loader convert the incoming. Given a source encoding, the *converting
lexatom loader* translates it into Unicode before filling the lexer's buffer.
This approach is more flexible, since one and the same engine may be fed with a
variety of encodings only by switching the converter's source encoding. 

The interface by which the lexer loads lexatoms is defined by the class
``LexatomLoader``.  The two approaches of plain lexatom loading and converting
lexatom loading manifest in two derived classes namely:

.. describe:: ``LexatomLoader_Plain`` 

   This class only passes data trough and does not maintain any particular
   member object.

.. describe:: ``LexatomLoader_Converter``

    The converting lexatom loader, however, contains a ``Converter``
    object which does conversions and a stomach buffer to temporarily store data
    to be converted.

The interface for conversion is defined by ``Converter``. Any converter which
a converting lexatom loader may use, must be derived from it. The converter
either implements its own conversions or accesses an existing library. Quex
provides pre-cooked converters for the GNU IConv library and IBM's ICU library.

Factually, a lexatom loader's constructor receives a byte loader together with
a converter object. It should then be plugged into the lexer. For ther lexer's
user, though, the process is much simpler. He only needs to provide a pointer
to object of a derived class from ``Converter``, and the lexer does the rest.
If a ``NULL`` pointer is passed, a plain lexatom loader is initialized.

In the following example, a lexer is provided with a converting lexatom loader
based on IBM's ICU library setup to decode UTF8 datastreams to Unicode.
``LexerUnicode`` shall represent the name of the generated lexer in the directory
referenced by ``./``.

.. code-block:: cpp
    #include <./lib/quex/converter/iconv/Converter_IConv>
    #include <./lib/quex/converter/iconv/Converter_IConv.i>

    ...
    quex_Converter*  converter = quex_Converter_IConv_new("UTF8", NULL);
    LexerUnicode            lex("example.txt", converter);
    LexerUnicode_from_file_name(&lex, "example.txt", converter);
    ...

The converter is allocated and constructed by a dedicated ``_new``. It receives
the input encoding as well as the output encoding name. Once created, a pointer to 
a ``Converter`` can be passed to the constructor of the lexer. The only difference
in C is the explicit constructor call, i.e.

.. code-block:: cpp
    ...
    LexerUnicode_from_file_name(&lex, "example.txt", converter);
    ...

As mentioned earlier, passing a ``NULL`` or a ``nullptr`` instead of a 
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
       can be derived from ``Converter``. The interface consists of the
       following member functions implemented as pointers.


