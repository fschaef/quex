#! /usr/bin/env python
import sys
sys.path.append("../")

import utf8
import io

def map_unicode_to_utf8(UCS_character_code):
    """Returns a utf8 string that correspond to the unicode character
       passed by UCS_character_code.
    """
    return "".join(map(chr, utf8.unicode_to_utf8(UCS_character_code)))


# the unequal sign from the utf-8 manpage
txt = chr(0xE2) + chr(0x89) + chr(0xA0)

# unicode character (C) from the utf-8 man-page
txt += chr(0xC2) + chr(0xA9)

cstr = io.StringIO(txt)

print("E2.89.A0 -> %x" % utf8.read_one(cstr))
print("C2.A9    -> %x" % utf8.read_one(cstr))

print("%x -> %s" % (0x2260, ["%x" % x for x in map_unicode_to_utf8(0x2260)]))
print("%x -> %s" % (0xA9,   ["%x" % x for x in map_unicode_to_utf8(0xA9)]))

txt = open("test-utf8.txt").read()[1:]
cstr = io.StringIO(txt)

# print map(lambda x: "%x" % x, utf8.read(cstr,10000))
