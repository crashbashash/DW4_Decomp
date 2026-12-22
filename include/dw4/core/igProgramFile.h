#ifndef DW4_CORE_IGPROGRAMFILE_H
#define DW4_CORE_IGPROGRAMFILE_H

#include "dw4/core/igObject.h"
#include "dw4/core/igFile.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* A program's executable, opened to read its symbols. 16 bytes. */
class igProgramFile : public igObject {
public:
    igStringRef _fileName;                         /* +8 */
    igSmartPointer<igFile> _file;                  /* +12 */
    IG_OBJECT_DEFINE(igProgramFile)
protected:
    static igMetaField *k_fileName;
public:
    static igMetaField *k_file;
    virtual void reset();
    virtual igResult open(const char *fileName);
    virtual igResult close();
    virtual igResult readBlock(unsigned int offset, unsigned int size, void **buffer);
    virtual igResult loadSymbols();
    virtual igResult loadSymbolTable(igSymbolTable *symbolTable, bool globalFunctionsOnly);
    virtual igResult demangle(const char *input, char *output, int outputMax, int options);
    virtual void dumpHeader();
    virtual void dumpSectionHeaders();
    virtual void dumpSymbols();
};
}
}

#endif
