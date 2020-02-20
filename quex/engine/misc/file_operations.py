import codecs
import os
import sys

def open_file_or_die(FileName, Mode="r", Env=None, CodecCheckF=True, Encoding="utf-8-sig"):
    fh = __open_safely(FileName, Mode, Encoding)
    if fh is None:
        # NOTE: Use 'print()' instead of 'quex.engine.misc.error.log()'
        #       => avoid circular import
        print("Cannot open file '%s'" % FileName)
        if Env is not None:
            print("Is environment variable '%s' set propperly?" % Env) 
        sys.exit(-1)
    return fh

def get_file_content_or_die(FileName, Mode="r"):
    fh  = open_file_or_die(FileName, Mode)
    txt = fh.read()
    fh.close()
    return txt

def write_safely_and_close(FileName, txt):
    fh = open_file_or_die(FileName, Mode="w", CodecCheckF=False)
    if os.linesep != "\n": txt = txt.replace("\n", os.linesep)
    # NOTE: According to bug 2813381, maybe due to an error in python,
    #       there appeared two "\r" instead of one "\r\r".
    while txt.find("\r\r") != -1:
        txt = txt.replace("\r\r", "\r")
    fh.write(txt)
    fh.close()

# 'Bad' byte order marks (we only treat UTF8)
Bad_BOM_list = [ 
    codecs.BOM_BE, 
    codecs.BOM_LE, 
    codecs.BOM_UTF16, 
    codecs.BOM_UTF16_BE, 
    codecs.BOM_UTF16_LE, 
    codecs.BOM_UTF32, 
    codecs.BOM_UTF32_BE, 
    codecs.BOM_UTF32_LE
]

def __ensure_directory_for_file_exists(FileName):
    directory = os.path.dirname(FileName)
    if not directory:
        return True

    elif not os.path.isdir(directory):
        try:    os.makedirs(directory)
        except: return None
        return True
    else:
        return True

def __open_safely(FileName, Mode, Encoding):
    file_name = FileName.replace("//","/")
    file_name = os.path.normpath(file_name)

    if "w" in Mode:
        if not __ensure_directory_for_file_exists(file_name):
            return None

    return open(file_name, Mode, encoding=Encoding)
    print("#RESET try'")
## try:    return open(file_name, Mode, encoding=Encoding)
## except: return None

