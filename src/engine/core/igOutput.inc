namespace Gap {
namespace Core {

igFile *igOutput::_StdOut;

void igOutput::setStandardOutFile(igFile *file) {
    igFile *previous = _StdOut;
    if (previous != 0) {
        previous->release();
    }
    if (file != 0) {
        file->ref();
    }
    _StdOut = file;
}

igFile *igOutput::_StdErr;

void igOutput::setStandardErrorFile(igFile *file) {
    igFile *previous = _StdErr;
    if (previous != 0) {
        previous->release();
    }
    if (file != 0) {
        file->ref();
    }
    _StdErr = file;
}

void igOutput::toStandardOut(const char *format, ...) {
    va_list args;
    va_start(args, format);
    toStandardOutVaList(format, args);
}

bool igOutput::_FileForStdOut = true;
bool igOutput::_PrintfForStdOut = true;

void igOutput::toStandardOutVaList(const char *format, va_list ap) {
    char buffer[4096];
    int length;

    if (_StdOut != 0 && _FileForStdOut) {
        length = vsnprintf(buffer, sizeof(buffer), format, ap);
        if (length < 0 || length >= (int)sizeof(buffer)) {
            buffer[sizeof(buffer) - 1] = 0;
            length = sizeof(buffer);
        }
        _StdOut->fwrite(buffer, length, 1);
        if (_PrintfForStdOut) {
            printf("%s", buffer);
        }
    } else if (_PrintfForStdOut) {
        vprintf(format, ap);
    }
}

void igOutput::toStandardError(const char *format, ...) {
    va_list args;
    va_start(args, format);
    toStandardErrorVaList(format, args);
}

bool igOutput::_FileForStdErr = true;
bool igOutput::_FprintfForStdErr = true;

void igOutput::toStandardErrorVaList(const char *format, va_list ap) {
    char buffer[4096];
    int length;

    if (_StdErr != 0 && _FileForStdErr) {
        length = vsnprintf(buffer, sizeof(buffer), format, ap);
        if (length < 0 || length >= (int)sizeof(buffer)) {
            buffer[sizeof(buffer) - 1] = 0;
            length = sizeof(buffer);
        }
        _StdErr->fwrite(buffer, length, 1);
        if (_FprintfForStdErr) {
            fprintf(_impure_ptr->_stderr, "%s", buffer);
        }
    } else if (_FprintfForStdErr) {
        vfprintf(_impure_ptr->_stderr, format, ap);
    }
}

void igOutput::flushStandardOut() {
    if (_StdOut != 0) {
        _StdOut->fflush();
    }
    ::fflush(_impure_ptr->_stdout);
}

void igOutput::flushStandardError() {
    if (_StdErr != 0) {
        _StdErr->fflush();
    }
    ::fflush(_impure_ptr->_stderr);
}
}
}
