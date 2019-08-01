The Buffer
==========

A buffer is a fixed-size memory array of lexatom cells. Content filled into the
buffer is framed by sentinel lexatoms, i.e. buffer-limit-codes which are by
default zero. When the lexer hits those, it must consider to reload the buffer
in forward or backward direction. The content range extends from the first cell
of the buffer's memory +1 to the cell where the end-of-content pointer points
-1. The end-of-content pointer lies in between the front and the back of the
buffer's memory. The position of lexatoms inside a buffer relate to positions
in the input stream by the simple equation::

    position in stream = position of lexatom at the buffer's begin + delta

where *delta* is the offset of a lexatom's position to the beginning of the
filled region. A reload may cause the buffer to move its contents, so that at
this event all pointers to lexatoms become invalid. The same is true, for the
time of its destruction. Buffers are, by default, stored in read-write memory
so that the lexer can elegantly enter a temporary terminating zero at a
lexatom's end to facilitate copying.

