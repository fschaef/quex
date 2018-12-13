Samples Applications for Edit-Distance Functions
------------------------------------------------------------------------------

Edit distance functions produce patterns which are similar to
a nominal pattern. Operations such as 'insert', 'delete', 
'substitute', and 'transpose' model the deviations. Sample
applications are:

(1) Vowel tolerance in Arabic:

   (vowel-tolerance.c, vowel-tolerance.qx)

   In this example, it is shown how to analyze text in arabic
   with an arabitrarily precise vowelization. For that, the 
   '\EdDelete' operation is applied on the set of vowels as
   they are defined in Unicode.

------------------------------------------------------------------------------

