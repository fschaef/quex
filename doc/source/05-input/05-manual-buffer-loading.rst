Manual Input Provision
======================

By default, buffer loading happens offstage. That is, the lexer organizes the
buffer filling upon need and interacts with the input provider without user
interaction. This mechanisms is convenient, if the underlying infrastructure
can respond to load requests adequately in the same execution thread. In
situations, where waiting for input stalls a complete system, or where input is
provided during system interruption, offstage loading is no longer practical.
In that case, input is provided manually using *facades*, namely a ``Feeder``
or a ``Gavager``, or by pointing to a memory region.

Feeder and gavager facades are objects which manage a lexer's buffer filling
and delivers the tokens which the lexer produces.  The user does no longer
interact directly with the lexer.  The underlying analogy for the names 'feeder'
and 'gavager' stems from the idea of a bird that naturally searches for grains
and picks them. This is like a lexer equipped with automatic buffer loading.  A
bird feeder, now, puts the grains in front of the bird, but the bird still
decides when to pick them. A ``Feeder`` facade gives a lexer new content to be
added to its buffer, but it does not access the buffer directly.  With the cruel
method of gavage, the bird's beak is opened by force and the stomach is filled
by external force. Similarly, a ``Gavager`` facade provides access to
the input buffer, which is then be filled directly by the input infrastructure.

Practically, a ``Feeder`` and a ``Gavager`` are generated in the lexer's
namespace and prefixed with the lexer's name.  Lexers which are managed by a
feeder or gavager facade must be constructed with a null pointer for the byte
loader. Both filling processes rely on a spefic *terminating token-id*. When
the analyzer runs out of data and the last token being sent is the terminating
token-id, the process stops and the token-id is reported.  Otherwise, it
expects to be loaded with new content. This process is flexible enough to
interupt a lexical analysis step for the sake of further filling.  In other
words, data being fed to the lexer does not have to end at lexeme borders.

The ``Feeder`` Facade
#####################

A feeder receives data and offer it to the lexer. The lexer, then, puts frees
space, and puts it at a position which seems appropriate.   A ``Feeder``'s
constructor receives a pointer to a lexer and the spefic token-id which
signalizes the termination of lexical analysis.  In C, a feeder facade is
constructed as shown below. 

.. code-block:: cpp

    Lexer        lexer;
    Lexer_Feeder feeder;
    ...
    Lexer_from_ByteLoader(&lexer, (quex_ByteLoader*)0, converter);
    Lexer_Feeder_construct(&feeder, &lexer, QUEX_TKN_BYE);

In C++, is is done more elagantly:

.. code-block:: cpp

    Lexer          lexer((quex::ByteLoader*)0, converter);
    Lexer_Feeder   feeder(&lexer, QUEX_TKN_BYE);

In the above examples, the token-id ``QUEX_TKN_BYE`` signalizes the end of
analysis. When the end of data is reached and the last token is not
``QUEX_TKN_BYE`` terminating token, the lexer expects more data to be
loaded. New content to the lexer is provided with the ``.feed()`` member
function, for example the line

.. code-block:: cpp

   feeder.feed(&myBuffer[0], &myBuffer[N]);

feeds ``N`` elements from ``myBuffer`` into the lexer. Possibly, a converter
might actually prepare the data before it ends up in the analysis buffer. When
as ``.feed()`` returns, all buffer content moving and pointer adaption is done.
Everything is setup for lexical analysis. The analysis step is then initiated
with a call to ``.deliver()``. It delivers a pointer to the produced token or a
null pointer.

.. code-block:: cpp

   token = feeder.deliver();

The lexer signalizes the need for more data by returning a null pointer instead
of a pointer to a real token object.  A complete example for a reception cycle
is shown below.

.. code-block:: cpp

    #include "Lexer/lib/analyzer/adaptors/Feeder.i"
    ...
    Lexer          lexer((quex::ByteLoader*)0, converter);
    Lexer_Feeder   feeder(&lexer, QUEX_TKN_BYE);
    ...

    token = (Lexer_Token*)0;
    while(    (! token || token->id != QUEX_TKN_BYE) 
           && lexer.error_code == E_Error_None ) {
        if( ! token ) {
            received_n = receiver_get_pointer_to_received(&rx_content_p);
            feeder.feed(&rx_content_p[0], &rx_content_p[received_n]);
        }
        token = feeder.deliver();
        if( token ) {
            /* .. treat token ... */
        }
    }

In C, constructor calls are explicit and pointers to objects are passed
along upon a call to member functions. 


The ``Gavager`` Facade
######################

The buffer filling with a ``Gavager`` happens in two steps. In a first step,
a gavager provides access to the lexer's internal buffer. When the input
infrastructure has filled it with data it calls ``.gavage()`` in order to
seal the feeding process and adapt pointers and references. This is shown
in the example below.

.. code-block::

    gavager.access((void**)&begin_p, (const void**)&end_p); 
    
    received_n = myReceiver_receive_here(begin_p, end_p);

    gavager.gavage(&gavager, received_n);

The call to ``.access()`` adapts the pointers ``begin_p`` and ``end_p``.  After
the call, the pointer ``begin_p`` points to the beginning of the region to be
filled.  The pointer ``end_p`` points, then, to the first address after the
available region to be filled. The call to ``.gavage()`` makes the necessary
adaption inside the lexer to prepare the next analysis step. As with feeding, a
call to ``.deliver()`` triggers the analysis and delivers a token pointer.
When the pointer is a null pointer, the lexer needs more data.  The following
code fragment is a complete example of a gavage approach.

.. code-block:: cpp 

    #include "plain/lib/analyzer/adaptors/Gavager.i"
    ...
    Lexer               lexer((quex::ByteLoader*)0, converter);
    Lexer_Gavager       gavager(&lexer, QUEX_TKN_BYE);
    ...

    token = (Lexer_Token*)0;
    while(    (! token || token->id != QUEX_TKN_BYE) 
           && lexer.error_code == E_Error_None ) {

        if( ! token ) {
            gavager.access((void**)&begin_p, (const void**)&end_p); 
            received_n = receiver_receive_in_this_place(begin_p, end_p);
            gavager.gavage(received_n);
        }

        token = gavager.deliver();
        if( token ) {
            printf("   TOKEN: %s\n", token->get_string().c_str());
        }
    }

Except for the calls to ``.access()`` and ``.gavage()`` the code is equivalent
to the code for the ``Feeder`` facade. The methods of feeding and gavaging
provide the lexer with contigous data, such that an analysis step may be interrupted
and continued after new data has arrived.

Pointing to buffer
##################

When memory is so scarce, that the input data must be processed directly at the
place where it is received, then *pointing to buffer* must be applied. There is
no managing facade for this.  No longer can it be assumed that subsequent calls
to the filler deliver a contigous data stream. This method is only feasible, if
lexeme end at borders of incoming data chunks.

There is actually a constructor, that takes a memory chunk to be analyzed. In C++,
for a generated lexer ``Lexer``, this is

.. code-block:: cpp

    Lexer(Lexer_lexatom_t*   Begin, 
           size_t            Size,
           Lexer_lexatom_t*  EndOfContentP = 0x0);

``Begin`` points to the beginning of the memory, ``Size`` tells the number of
elements in the buffer, and ``EndOfContentP`` points behind the last element of
content. In C, the constructor call is explicit. 

.. code-block:: cpp

    void Lexer_from_memory(Lexer*            me,
                           Lexer_lexatom_t*  Begin, 
                           size_t            Size,
                           Lexer_lexatom_t*  EndOfFileP); 

New memory, though, can be provided without a creating a new lexer. This
happens by a call to a reset function, namely ``.reset_memory()``. A complete
token reception cycle in C is shown below.

.. code-block:: cpp

    lexer->reset_memory(lexer, (Lexer_lexatom_t*)&memory[0], Size, 
                        (Lexer_lexatom_t*)&memory[Size-1]);

    do {
        lexer->receive(lexer, &token_p);
        /* ... process token ... */ 
    } while( token_p->id != QUEX_TKN_BYE );

In C++, the lexer object does not have to be passed to the member function.
When memory is provided manually, it is essential that the begin and end of the
memory is marked with the *buffer-terminating lexatom*, which is 0, by default.


