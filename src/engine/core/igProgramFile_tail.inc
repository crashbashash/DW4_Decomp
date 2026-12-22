namespace Gap {
namespace Core {

void igProgramFile::reset()
{
    _fileName = 0;
    _file = 0;
}

igResult igProgramFile::open(const char *fileName)
{
    reset();
    _fileName = fileName;
    _file = igFile::_instantiateRefFromPool(getMemoryPool());
    _file->setFileName(_fileName);
    if (_file->open(igFile::kReadBinary) == g_resultFailure) {
        igReport_Printf("Unable to open: %s\n", _fileName.p);
        igReport_Flush();
        return g_resultFailure;
    }
    return g_resultSuccess;
}

igResult igProgramFile::close()
{
    _file->close();
    reset();
    return g_resultSuccess;
}

/* Reads `size` bytes at `offset` into `*buffer`, which it allocates when it is null. */
igResult igProgramFile::readBlock(unsigned int offset, unsigned int size, void **buffer)
{
    if (_file->fseek(offset, 0) == -1) {
        igReport_Printf("Error seeking to offset 0x%x in: %s\n", offset, _fileName.p);
        igReport_Flush();
        close();
        return g_resultFailure;
    }
    if (*buffer == 0) {
        *buffer = malloc(size);
        if (*buffer == 0) {
            igReport_Printf("Error allocating buffer size 0x%x in: %s\n", size, _fileName.p);
            igReport_Flush();
            close();
            return g_resultFailure;
        }
    }
    memset(*buffer, 0, size);
    if (_file->fread(*buffer, size, 1) != 1) {
        igReport_Printf("Error reading: %s\n", _fileName.p);
        igReport_Flush();
        close();
        return g_resultFailure;
    }
    return g_resultSuccess;
}

/* igProgramFile vtable slot 27: status leaf. Ignores the object and writes the engine's current
 * failure-status word (the one an allocation failure publishes) through the output-first argument;
 * the same leaf as igPsx2Window slot 40. */
igResult igProgramFile::loadSymbols()
{
    return g_resultFailure;
}

/* igProgramFile vtable slot 28: status leaf, the same body as slot 27. */
igResult igProgramFile::loadSymbolTable(igSymbolTable *symbolTable, bool globalFunctionsOnly)
{
    return g_resultFailure;
}

/* igProgramFile vtable slot 29: status leaf, the same body as slot 27. */
igResult igProgramFile::demangle(const char *input, char *output, int outputMax, int options)
{
    return g_resultFailure;
}

void igProgramFile::dumpHeader()
{
}

void igProgramFile::dumpSectionHeaders()
{
}

void igProgramFile::dumpSymbols()
{
}
}
}

