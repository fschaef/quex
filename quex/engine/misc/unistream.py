import io
from quex.engine.misc.tools import print_callstack

def UniStream(TextOrStream):
    """This class is to replace 'StringIO' from Python 2 in Python 3.

    GOAL: -- Have a string behave like a file (handle)
          -- provide current relative seek operations
          -- provide output as text (not bytes as in BytesIO)
    """
    if isinstance(TextOrStream, str): return UniStreamBytesIO(TextOrStream)
    else:                             return UniStreamStream(TextOrStream)

class UniStreamBase:
    pass

class UniStreamStream(UniStreamBase):
    def __init__(self, Stream):
        self.stream = Stream

    @property
    def name(self):
        if hasattr(self.stream, "name"): return self.stream.name
        else:                            return "<nameless stream>"

    def read(self, N=None):
        return self.stream.read(N)

    def readline(self):
        return self.stream.readline()

    def tell(self):
        return self.stream.tell()

    def seek(self, X, Y=io.SEEK_SET):
        return self.stream.seek(X, Y)

    def string_f(self):
        return isinstance(self.stream, io.StringIO)

class UniStreamBytesIO(UniStreamBase):
    def __init__(self, Text):
        self.stringio = io.StringIO(Text)

    @property
    def name(self):
        return "<nameless string>"

    def read(self, N=None):
        return self.stringio.read(N)

    def readline(self):
        return self.stringio.readline()

    def tell(self):
        return self.stringio.tell()

    def seek(self, X, Y=io.SEEK_SET):
        return self.stringio.seek(X, Y)

    def string_f(self):
        return True

