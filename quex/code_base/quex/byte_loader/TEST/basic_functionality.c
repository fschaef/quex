/* PURPOSE: This tests checks on the basic member functions of a quex_ByteLoader
 *          implementation:
 *
 *                  .tell()
 *                  .seek(position)
 *                  .load()
 *                  .delete_self()
 *
 * The tests on the first three functions are implemented by function calls.
 * The propper functioning of 'delete_self' must be double checked by the 
 * consideration of valgrind's output.
 *
 * The code of this file is general, because it relies on the base class 
 * 'quex_ByteLoader'. The only macro that needs to be defined in 'TEST_FILE_SIZE'.
 * A test application needs to construct the derived class' object and call
 * 'verify_basic_functionality()' of this file. The test does not produce any
 * output and relies solely on 'hwut_verify()' macros.
 *
 * (C) Frank-Rene Schaefer                                                   */
#include <basic_functionality.h>
#include <hwut_unit.h>

static bool  verify_load(quex_ByteLoader* me, int Offset, int N, 
                         QUEX_TYPE_STREAM_POSITION position_limit);
static bool  test(quex_ByteLoader* me, int LoadN, size_t test_file_size);
static void  print_difference(const uint8_t* content, QUEX_TYPE_STREAM_POSITION position, 
                              int Offset, int N, 
                              QUEX_TYPE_STREAM_POSITION position_limit);

int  check_memory_count_n = 0;
static void check_memory_ownership_LEXER(const char*, quex_ByteLoader*); 
static void check_memory_ownership_EXTERNAL(const char*, quex_ByteLoader*);
extern void check_memory_ownership(const char*       Name, 
                                   quex_ByteLoader* byLexer, 
                                   quex_ByteLoader* byExt1,
                                   quex_ByteLoader* byExt2,
                                   quex_ByteLoader* byExt3,
                                   quex_ByteLoader* byExt4);

/* Maintain the content of the file, so that it may be compared whether the 
 * content that is loaded is always the same.                                */
static uint8_t* reference;

/* PositionDb for seeking in the non-binary stream on UTF8.                  */
size_t          test_file_size;

void
verify_basic_functionality(quex_ByteLoader* me, E_TestFileID test_file_id)
{
    switch( test_file_id ) {
    case E_TestFileID_test_99_txt:
        test_file_size = 99;
        break;
    case E_TestFileID_test_txt:
        test_file_size = 100;
        break;
    case E_TestFileID_test_utf8_txt_with_wchar_t:
        test_file_size = 9087; /* unit: sizeof(wchar_t) == 4 on unix */
        break;
    }

    test_file_size *= me->chunk_size_in_bytes;

    reference = (uint8_t*)malloc(test_file_size);
    if( ! test(me, 0, test_file_size) ) return;
    if( ! test(me, 1, test_file_size) ) return;
    if( ! test(me, 2, test_file_size) ) return;
    if( ! test(me, test_file_size-2, test_file_size) ) return;
    if( ! test(me, test_file_size-1, test_file_size) ) return;
    if( ! test(me, test_file_size, test_file_size) ) return;
    free(reference);
}

static bool
test(quex_ByteLoader* me, int LoadN, size_t test_file_size)
{
    int  i;
    QUEX_TYPE_STREAM_POSITION position = 0;
    QUEX_TYPE_STREAM_POSITION position_told = 0;
    QUEX_TYPE_STREAM_POSITION position_limit;
    QUEX_TYPE_STREAM_POSITION previous;
    bool                      end_of_stream_f = false;

    me->seek(me, 0);
    memset(reference, 0x5A, test_file_size);
    position_limit = (QUEX_TYPE_STREAM_POSITION)me->load(me, reference, test_file_size, &end_of_stream_f);
    /* for(i=0; i<=position_limit; ++i) { printf("%i: %02x;\n", i, (int)reference[i]); } */

    hwut_verify(position_limit == (QUEX_TYPE_STREAM_POSITION)(test_file_size));

    for(i=0; i < 65536 ; ++i) {
        /* Choose a position from 0 to size + 3. Choose a position beyond the
         * possible maximum, so that the error handling check is included.   */
        previous = position;
        position = ((position + (QUEX_TYPE_STREAM_POSITION)i) * 997) % (position_limit + (QUEX_TYPE_STREAM_POSITION)3);

        /* Take care of the 'chunk-size-granularity' */
        position = position - position % (QUEX_TYPE_STREAM_POSITION)me->chunk_size_in_bytes;
        hwut_verify(position <= position_limit + (QUEX_TYPE_STREAM_POSITION)3);

        /* printf("%i %i\n", (int)position, (int)(position - previous));     */
        /* Investigate with gnuplot:
         * > hist(x,width)=width*floor(x/width)
         * > gnuplot> plot "tmp.dat" u (hist($2,1)):(1.0) smooth freq w boxes
         *   $1: histogram of position; 
         *   $2: historgram of differences.                                  */
        (void)previous;

        /* SEEK */
        me->seek(me, position);

        if( position > position_limit ) {
            continue;
        }

        /* TELL */
        position_told = me->tell(me);
        hwut_verify(position == position_told);

        /* LOAD */
        if( ! verify_load(me, position, LoadN, position_limit) ) return false;
    }
    printf("# <terminated: load_n: %i; sub-tests: %i; checksum: %i;>\n",
           (int)LoadN, (int)i, (int)position);
    return true;
}

static bool
verify_load(quex_ByteLoader* me, int Offset, int N, QUEX_TYPE_STREAM_POSITION position_limit)
/* Loads 'N' bytes and compares the loaded content with what is stored 
 * in the reference storage.                                                 */
{                                                                            
    static uint8_t     buffer[65536<<4];                                  
    uint8_t*    content = &buffer[4];                          
    ptrdiff_t   loaded_n;                                      
    ptrdiff_t   load_n  = N * me->chunk_size_in_bytes;                                      
    bool        end_of_stream_f;
    QUEX_TYPE_STREAM_POSITION before, after;
    

    hwut_verify(N < position_limit + (QUEX_TYPE_STREAM_POSITION)3);                                                   
                                                                             
    /* Set borders to detect overwrite.                                      */
    memset(&content[-4], 0x5A, 4);
    memset(&content[load_n], 0x5A, 4);

    hwut_verify(content[-4] == 0x5A);
    hwut_verify(content[-3] == 0x5A);
    hwut_verify(content[-2] == 0x5A);
    hwut_verify(content[-1] == 0x5A);
    hwut_verify(content[load_n+0] == 0x5A);
    hwut_verify(content[load_n+1] == 0x5A);
    hwut_verify(content[load_n+2] == 0x5A);
    hwut_verify(content[load_n+3] == 0x5A);

    before   = me->tell(me);
    loaded_n = me->load(me, content, load_n, &end_of_stream_f);
    after    = me->tell(me);

    if( (QUEX_TYPE_STREAM_POSITION)(Offset + load_n) < position_limit ) {
        hwut_verify(! end_of_stream_f);
    }
    if( ! end_of_stream_f && loaded_n ) {
        hwut_verify(after >= before);
        if( me->binary_mode_f ) {
            hwut_verify(after - before == (QUEX_TYPE_STREAM_POSITION)loaded_n);
            hwut_verify(Offset + loaded_n == me->tell(me));
        }
    }

    hwut_verify(loaded_n <= QUEX_MIN(position_limit, (QUEX_TYPE_STREAM_POSITION)load_n));

    /* Make sure that the content corresponds to the reference data.         */
    if( memcmp((void*)&reference[Offset], (void*)content, (size_t)loaded_n) != 0) {
        print_difference(content, me->tell(me), Offset, loaded_n, position_limit);
        return false;
    }

    /* Make sure nothing has been written beyond borders.                    */
    hwut_verify(content[-4] == 0x5A);
    hwut_verify(content[-3] == 0x5A);
    hwut_verify(content[-2] == 0x5A);
    hwut_verify(content[-1] == 0x5A);
    hwut_verify(content[load_n+0] == 0x5A);
    hwut_verify(content[load_n+1] == 0x5A);
    hwut_verify(content[load_n+2] == 0x5A);
    hwut_verify(content[load_n+3] == 0x5A);
    return true;
}

static void
print_difference(const uint8_t* content, QUEX_TYPE_STREAM_POSITION position, 
                 int Offset, int loaded_n, QUEX_TYPE_STREAM_POSITION position_limit)
{
    int i=0;
    printf("position: %-3i; offset: %-3i; loaded_n: %-2i;\n", (int)position, Offset, loaded_n);

    /*-----------------------------*/
    printf("loaded: %i               [", loaded_n);
    for(i=0; i <loaded_n; ++i) printf("%02X.", content[i]);
    printf("]\n");
    /*-----------------------------*/
    /*-----------------------------*/
    printf("reference: %i ", loaded_n);
    for(i=0; i <4; ++i) {
        if( Offset - 4 + i >= 0 ) printf("%02X.", reference[Offset-4+i]);
        else                      printf("--.");
    }
    for(i=0; i <loaded_n; ++i) printf("%02X.", reference[Offset+i]);
    for(i=0; i <4; ++i) {
        if( Offset + loaded_n + i < position_limit ) printf("%02X.", reference[Offset+loaded_n+i]);
        else                                         printf("--.");
    }
    /*-----------------------------*/
    printf("\n");
    printf("complete reference:\n%04i: ", 0);
    for(i=0; (QUEX_TYPE_STREAM_POSITION)i <= position_limit; ++i) {
        printf("%02X", reference[i]);
        if     ( i % 16 == 15 ) printf("\n%04i: ", i+1);
        else if( i % 4  == 3 )  printf(":");
        else                    printf(".");
    }
    printf("\n");
}

void 
check_memory_ownership(const char*       Name,
                       quex_ByteLoader* byLexer, 
                       quex_ByteLoader* byExt1,
                       quex_ByteLoader* byExt2,
                       quex_ByteLoader* byExt3,
                       quex_ByteLoader* byExt4)
{
    char full_name[128];
    sprintf(&full_name[0], "%s/%s", Name, "*_new(...)");
    check_memory_ownership_LEXER(full_name, byLexer);
    sprintf(&full_name[0], "%s/%s", Name, "*_construct(...)");
    check_memory_ownership_EXTERNAL(&full_name[0], byExt1);
    if( byExt2 ) {
        sprintf(&full_name[0], "%s/%s", Name, "local variable");
        check_memory_ownership_EXTERNAL(&full_name[0], byExt2);
    }
    if( byExt3 ) {
        sprintf(&full_name[0], "%s/%s", Name, "operator new");
        check_memory_ownership_EXTERNAL(&full_name[0], byExt3);
    }
    if( byExt4 ) {
        sprintf(&full_name[0], "%s/%s", Name, "placement new");
        check_memory_ownership_EXTERNAL(&full_name[0], byExt4);
    }
}

static void 
check_memory_ownership_LEXER(const char* Name, 
                             quex_ByteLoader* me)
{
    quex_ByteLoader* dummy = me;
    printf("%s\n   ", Name);
    hwut_verify_verbose(me->ownership == E_Ownership_LEXICAL_ANALYZER);
    printf("   ");
    quex_ByteLoader_delete(&dummy);
    printf("   ");
    hwut_verify_verbose(dummy == (void*)0);

    ++check_memory_count_n;
}

static void 
check_memory_ownership_EXTERNAL(const char* Name, 
                                quex_ByteLoader* me)
{
    quex_ByteLoader* dummy = me;
    printf("%s\n   ", Name);
    hwut_verify_verbose(me->ownership == E_Ownership_EXTERNAL);
    printf("   ");
    quex_ByteLoader_delete(&dummy);  // shall not delete
    printf("   ");
    hwut_verify_verbose(dummy == (void*)0);

    ++check_memory_count_n;
}

