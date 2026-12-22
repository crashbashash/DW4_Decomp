#ifndef DW4_CORE_IGELFFILE_H
#define DW4_CORE_IGELFFILE_H

#include "dw4/core/igProgramFile.h"
#include "dw4/core/igElf.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"

namespace Gap {
namespace Core {
/* An executable in the ELF format: its header, its sections and its symbols. 100 bytes. */
class igElfFile : public igProgramFile {
public:
    Elf32_Ehdr _header;                            /* +16 */
    int _sectionHeaderStringTableSize;             /* +68 */
    char *_sectionHeaderStringTable;               /* +72 */
    int _sectionHeaderCount;                       /* +76 */
    Elf32_Shdr *_sectionHeaders;                   /* +80 */
    int _symbolStringTableSize;                    /* +84 */
    char *_symbolStringTable;                      /* +88 */
    int _symbolCount;                              /* +92 */
    Elf32_Sym *_symbols;                           /* +96 */
    IG_OBJECT_DEFINE(igElfFile)
protected:
    static igMetaField *k_header;
public:
    static igMetaField *k_sectionHeaderStringTableSize;
    static igMetaField *k_sectionHeaderStringTable;
    static igMetaField *k_sectionHeaderCount;
    static igMetaField *k_sectionHeaders;
    static igMetaField *k_symbolStringTableSize;
    static igMetaField *k_symbolStringTable;
    static igMetaField *k_symbolCount;
    static igMetaField *k_symbols;
    virtual void reset();
    virtual igResult open(const char *fileName);
    virtual igResult close();
    inline int getSectionCount() const { return _sectionHeaderCount; }
    Elf32_Shdr *getSectionHeader(int index);
    int findSectionHeader(int sectionType, int nth);
    Elf32_Sym *getSymbol(int index);
    virtual igResult loadSymbols();
    virtual igResult loadSymbolTable(igSymbolTable *symbolTable, bool globalFunctionsOnly);
    virtual igResult demangle(const char *input, char *output, int outputMax, int options);
    virtual void dumpHeader();
    virtual void dumpSectionHeaders();
    void dumpSectionHeader(int index, Elf32_Shdr *sectionHeader);
    virtual void dumpSymbols();
    void dumpSymbol(int index, Elf32_Sym *symbol);
};
}
}

#endif
