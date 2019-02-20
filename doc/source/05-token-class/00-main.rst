
The design of a token class may take to
approaches: 

 #. Storing the *uninterpreted* lexeme.

 #. Storing the *interpreted* lexeme, i.e. the information that it
    represents such as a concrete number instead of the sequence of 
    characters that make it up.

Following the first approach is cleaner in the sense that it separates
the lexer's tokenisation from *lexeme interpretation* to be done in a 
separate unit. The second approach, however, may be advantageous with
respect to the required copying and memory footprint of tokens. Quex's
default token class has a 'text' and 'number' member. If this is too
much or not enough, token classes can be designed freely to fit specific 
design purposes.
