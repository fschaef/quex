#include <stdio.h>
#include "support/C/hwut_unit.h"
#include "ut/tiny_stdlib"
#include "ut/tiny_stdlib.i"


static uint8_t habitat[1024];
static size_t  habitat_size;

static void habitat_init(size_t ContentSize);
static void habitat_check();
static void fill(const uint8_t* A, char first, size_t N);
static bool all_same_value(const uint8_t* A, const uint8_t Value, size_t N);

int main(int argc, char** argv)
{
    uint8_t   buffer[64];
    uint8_t*  source = &buffer[0];
    uint8_t*  drain;
    ptrdiff_t n, offset;
    int       count_n;

    hwut_info("Tiny Standard Library replacement: Copy & Move;\n"
              "CHOICES: memcpy, memmove, memset, memcmp, strcmp, strcpy, strlen;");

    hwut_if_choice("memcpy") {
        drain = &habitat[8];
        for(n=0; n != 4 ; ++n) {
            habitat_init(n);
            fill(source, 'a', n);
            quex_memcpy(drain, source, n);
            hwut_verify(memcmp(drain, source, n) == 0);
            habitat_check();
            ++count_n;
        }
    }
    hwut_if_choice("memmove") {
        for(offset=-3; offset != 4; ++offset) {
            if( offset >= 0 ) { source = &habitat[8];             drain = &habitat[8+offset]; }
            else              { source = &habitat[8+abs(offset)]; drain = &habitat[8]; }
            for(n=0; n != 4 ; ++n) {
                habitat_init(n+abs(offset));
                fill(source, 'a', n);
                fill(buffer, 'a', n);
                quex_memmove(drain, source, n);
                hwut_verify(memcmp(drain, buffer, n) == 0);
                habitat_check();
                ++count_n;
            }
        }
    }
    hwut_if_choice("memset") {
        drain = &habitat[8];
        for(n=0; n != 4 ; ++n) {
            habitat_init(n);
            fill(drain, 'a', n);
            quex_memset(drain, 0x42+n, n);
            hwut_verify(all_same_value(drain, 0x42+n, n));
            habitat_check();
            ++count_n;
        }
    }
    hwut_if_choice("memcmp") {
        hwut_verify(quex_memcmp("", "", 0)   == 0); ++count_n;
        hwut_verify(quex_memcmp("a", "a", 1) == 0); ++count_n;
        hwut_verify(quex_memcmp("a", "b", 1) <  0); ++count_n;
        hwut_verify(quex_memcmp("b", "a", 1) >  0); ++count_n;
        hwut_verify(quex_memcmp("aa", "aa", 2) == 0); ++count_n;
        hwut_verify(quex_memcmp("aa", "ab", 2) <  0); ++count_n;
        hwut_verify(quex_memcmp("ab", "aa", 2) >  0); ++count_n;
    }
    hwut_if_choice("strcmp") {
        hwut_verify(quex_strcmp("", "")      == 0); ++count_n;
        hwut_verify(quex_strcmp("a", "a")    == 0); ++count_n;
        hwut_verify(quex_strcmp("a", "b")    <  0); ++count_n;
        hwut_verify(quex_strcmp("b", "a")    >  0); ++count_n;
        hwut_verify(quex_strcmp("aa", "aa")  == 0); ++count_n;
        hwut_verify(quex_strcmp("aa", "ab")  <  0); ++count_n;
        hwut_verify(quex_strcmp("ab", "aa")  >  0); ++count_n;
        hwut_verify(quex_strcmp("aa", "aaa") <  0); ++count_n;
        hwut_verify(quex_strcmp("aaa", "aa") >  0); ++count_n;
        hwut_verify(quex_strcmp("ab",  "aba") <  0); ++count_n;
        hwut_verify(quex_strcmp("aba", "ab")  >  0); ++count_n;
    }
    hwut_if_choice("strcpy") {
        drain = &habitat[8];
        for(n=0; n != 4 ; ++n) {
            habitat_init(n+1);
            fill(source, 'a', n);
            source[n] = 0; /* terminating zero */
            hwut_verify(drain == (const uint8_t*)quex_strcpy((char*)drain, (const char*)source));
            hwut_verify(memcmp(drain, source, n+1) == 0);
            habitat_check();
            ++count_n;
        }
    }
    hwut_if_choice("strlen") {
        hwut_verify(quex_strlen("") == 0); ++count_n;
        hwut_verify(quex_strlen("1") == 1); ++count_n;
        hwut_verify(quex_strlen("22") == 2); ++count_n;
        hwut_verify(quex_strlen("333") == 3); ++count_n;
    }

    printf("<terminated: %s %i ok>\n", argv[1], count_n);
    return 0;
}

static void fill(const uint8_t* A, char first, size_t N) 
{ char* p; for(p=(char*)A; p != (const char*)&A[N] ; ++p) { *p = (char)first + (char)(p-(const char*)A); } }

static bool all_same_value(const uint8_t* A, const uint8_t Value, size_t N) 
{ const uint8_t* p; for(p=A; p != &A[N]; ++p) { if( *p != Value ) return false; } return true; }
static void habitat_init(size_t ContentSize) {
    habitat_size = ContentSize + 16;
    hwut_verify(habitat_size < sizeof(habitat));
    memset(&habitat[0],             0x5A, 8);           /* Light barries '5A', to check that none touches. */
    memset(&habitat[8],             0xAA, ContentSize); /* .. 'AA' for the middle.                         */
    memset(&habitat[ContentSize+8], 0xA5, 8);           /* .. 'A5' for the end.                            */
}
static void habitat_check() {
    hwut_verify(all_same_value(&habitat[0],              0x5A, 8));
    hwut_verify(all_same_value(&habitat[habitat_size-8], 0xA5, 8));
}

