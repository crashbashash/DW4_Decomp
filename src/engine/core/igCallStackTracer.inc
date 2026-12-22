namespace Gap {
namespace Core {
igCallStack igCallStackTracer::traceCallStack(unsigned int numLevels, unsigned int startLevel)
{
    setCount(1);
    set(0, 0);
    return getArray();
}

bool igCallStackTracer::supportsSymbols()
{
    if (ArkCore->getSymbolTable() != 0 && ArkCore->getSymbolTable()->getCount() != 0) {
        return true;
    }
    return false;
}

igResult igCallStackTracer::ConvertAddressToString(igCodeAddress address, const char *format, char *output, int maxLength)
{
    char symbolName[256];
    char sourceFileName[256];
    int symbolOffset;
    int sourceLine;
    igResult resolved = ConvertAddressToComponents(address, symbolName, sizeof(symbolName) - 1, symbolOffset, sourceFileName, sizeof(sourceFileName) - 1, sourceLine);
    FormatLocationString(address, symbolName, symbolOffset, sourceFileName, sourceLine, format, output, maxLength);
    return resolved;
}

igResult igCallStackTracer::ConvertAddressToComponents(igCodeAddress address, char *symbolName, int symbolNameMaxLen,
                                                         int &symbolOffset, char *sourceFileName,
                                                         int sourceFileNameMaxLen, int &sourceLine)
{
    igSymbolTable *symbols = ArkCore->getSymbolTable();
    if (symbols != 0 && symbols->getCount() != 0) {
        igCodeAddress symbolAddress = 0;
        int symbolSize = 0;
        if (symbols->find(address, symbolName, symbolNameMaxLen, symbolAddress, symbolSize, sourceFileName,
                          sourceFileNameMaxLen, sourceLine) == g_resultSuccess) {
            symbolOffset = address - symbolAddress;
            return g_resultSuccess;
        }
    }
    if (symbolName != 0) {
        char text[20];
        sprintf(text, "0x%08x", address);
        strncpy(symbolName, text, symbolNameMaxLen);
    }
    symbolOffset = 0;
    if (sourceFileName != 0) {
        *sourceFileName = 0;
    }
    sourceLine = 0;
    return g_resultFailure;
}

const char *igCallStackTracer::_DefaultFormat;

/* Formats one call-stack entry. Each format character is a field, optionally followed by a quoted
 * printf specification: a address, s function, o offset, l line, p source path, f source file name;
 * "..." is literal text and \n \r \t are escapes. */
igResult igCallStackTracer::FormatLocationString(igCodeAddress address, const char *symbolName, int symbolOffset,
                                                  const char *sourceFileName, int sourceLine, const char *format,
                                                  char *output, int maxLength)
{
    igResult result = g_resultSuccess;
    char spec[256];
    char text[256];
    if (format == 0 || *format == 0) {
        format = _DefaultFormat;
    }
    if (format == 0 || *format == 0) {
        format = "s+o'0x%x'";
    }
    if (maxLength != 0) *output = 0;
    while (*format != '\0') {
        char field = *format;
        int character;
        spec[0] = 0;
        format++;
        if (field != '"' && *format == '\'') {
            int length = 0;
            format++;
            while (*format && *format != '\'' && length < 255) {
                if (*format == '\\') {
                    format++;
                    switch (*format) {
                    case 'n': spec[length++] = '\n'; break;
                    case 'r': spec[length++] = '\r'; break;
                    case 't': spec[length++] = '\t'; break;
                    }
                } else {
                    spec[length++] = *format;
                }
                format++;
            }
            spec[length] = 0;
            if (*format == '\'') {
                format++;
            }
        }
        text[0] = 0;
        switch (field) {
        case 'a':
            sprintf(text, spec[0] != 0 ? spec : "0x%08x", address);
            break;
        case 'f': {
            const char *backslash = strrchr(sourceFileName, '\\');
            const char *slash = strrchr(sourceFileName, '/');
            const char *name;
            if (backslash != 0 && slash != 0) {
                name = slash < backslash ? backslash : slash;
            } else {
                name = backslash != 0 ? backslash : slash;
            }
            if (name != 0) {
                name++;
            } else {
                name = sourceFileName;
            }
            if (name != 0 && *name != 0) {
                sprintf(text, spec[0] != 0 ? spec : "%s", name);
            }
            break;
        }
        case 'l':
            sprintf(text, spec[0] != 0 ? spec : "%d", sourceLine);
            break;
        case 'o':
            sprintf(text, spec[0] != 0 ? spec : "%d", symbolOffset);
            break;
        case 'p':
            if (sourceFileName != 0 && *sourceFileName != 0) {
                sprintf(text, spec[0] != 0 ? spec : "%s", sourceFileName);
            }
            break;
        case 's':
            sprintf(text, spec[0] != 0 ? spec : "%s", symbolName);
            break;
        case '\\':
            switch (*format++) {
            case 'n': strcpy(text, "\n"); break;
            case 'r': strcpy(text, "\r"); break;
            case 't': strcpy(text, "\t"); break;
            }
            break;
        case '"':
            while (*format && (character = *format) != '"') {
                if (character == '\\') {
                    format++;
                    switch (*format) {
                    case 'n': strcat(text, "\n"); break;
                    case 'r': strcat(text, "\r"); break;
                    case 't': strcat(text, "\t"); break;
                    }
                } else {
                    sprintf(text + strlen(text), "%c", character);
                }
                format++;
            }
            if (*format == '"') {
                format++;
            }
            break;
        default:
            sprintf(text, "%c", field);
            break;
        }
        strncat(output, text, maxLength);
    }
    if (maxLength > 1) {
        output[maxLength - 1] = 0;
    }
    return result;
}

/* igArkCore calls these two by way of the event tracker, before and during the program's exit. They are for a platform whose tracer
 * has to prepare for being used after main; the PS2's does not. */
void igCallStackTracer::preExitSetup()
{
}

void igCallStackTracer::inExitSetup()
{
}
}
}
