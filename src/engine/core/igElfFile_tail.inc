static void swapHalf(Elf32_Half *value)
{
    const unsigned char *bytes = (const unsigned char *)value;
    Elf32_Half swapped;
    ((unsigned char *)&swapped)[0] = bytes[1];
    ((unsigned char *)&swapped)[1] = bytes[0];
    *value = swapped;
}

static void swapWord(Elf32_Word *value)
{
    const unsigned char *bytes = (const unsigned char *)value;
    Elf32_Word swapped;
    ((unsigned char *)&swapped)[0] = bytes[3];
    ((unsigned char *)&swapped)[1] = bytes[2];
    ((unsigned char *)&swapped)[2] = bytes[1];
    ((unsigned char *)&swapped)[3] = bytes[0];
    *value = swapped;
}

static void swapHeader(Elf32_Ehdr *header)
{
    swapHalf(&header->e_type);
    swapHalf(&header->e_machine);
    swapWord(&header->e_version);
    swapWord(&header->e_entry);
    swapWord(&header->e_phoff);
    swapWord(&header->e_shoff);
    swapWord(&header->e_flags);
    swapHalf(&header->e_ehsize);
    swapHalf(&header->e_phentsize);
    swapHalf(&header->e_phnum);
    swapHalf(&header->e_shentsize);
    swapHalf(&header->e_shnum);
    swapHalf(&header->e_shstrndx);
}

static void swapSectionHeaders(Elf32_Shdr *sectionHeaders, int count)
{
    for (; count > 0; count--) {
        swapWord(&sectionHeaders->sh_name);
        swapWord(&sectionHeaders->sh_type);
        swapWord(&sectionHeaders->sh_flags);
        swapWord(&sectionHeaders->sh_addr);
        swapWord(&sectionHeaders->sh_offset);
        swapWord(&sectionHeaders->sh_size);
        swapWord(&sectionHeaders->sh_link);
        swapWord(&sectionHeaders->sh_info);
        swapWord(&sectionHeaders->sh_addralign);
        swapWord(&sectionHeaders->sh_entsize);
        sectionHeaders++;
    }
}

static void swapSymbols(Elf32_Sym *symbols, int count)
{
    for (; count > 0; count--) {
        swapWord(&symbols->st_name);
        swapWord(&symbols->st_value);
        swapWord(&symbols->st_size);
        swapHalf(&symbols->st_shndx);
        symbols++;
    }
}

namespace Gap {
namespace Core {

void igElfFile::reset()
{
    igProgramFile::reset();
    memset(&_header, 0, sizeof(_header));
    _sectionHeaderStringTableSize = 0;
    _sectionHeaderStringTable = 0;
    _sectionHeaderCount = 0;
    _sectionHeaders = 0;
    _symbolStringTableSize = 0;
    _symbolStringTable = 0;
    _symbolCount = 0;
    _symbols = 0;
}
}
}

/* Its first byte is 0x12 on a big-endian machine. */
short g_byteOrderProbe = 0x1234;

/* The byte order of this machine, as a file's e_ident[EI_DATA] gives it. */
static inline int hostDataEncoding()
{
    return *(char *)&g_byteOrderProbe == 0x12 ? ELFDATA2MSB : ELFDATA2LSB;
}

namespace Gap {
namespace Core {

igResult igElfFile::open(const char *fileName)
{
    if (igProgramFile::open(fileName) == g_resultFailure) {
        return g_resultFailure;
    }
    if (_file->fread(&_header, sizeof(_header), 1) != 1) {
        igReport_Printf("Error reading: %s\n", _fileName.p);
        igReport_Flush();
        close();
        return g_resultFailure;
    }
    if (_header.e_ident[EI_DATA] != hostDataEncoding()) {
        swapHeader(&_header);
    }
    if (_header.e_ident[EI_MAG0] != ELFMAG0 || _header.e_ident[EI_MAG1] != ELFMAG1 ||
        _header.e_ident[EI_MAG2] != ELFMAG2 || _header.e_ident[EI_MAG3] != ELFMAG3) {
        igReport_Printf("Invalid file signature: %s\n", _fileName.p);
        igReport_Flush();
        close();
        return g_resultFailure;
    }
    if (_header.e_shoff == 0) {
        igReport_Printf("No section headers in: %s\n", _fileName.p);
        igReport_Flush();
        close();
        return g_resultFailure;
    }
    if (readBlock(_header.e_shoff, _header.e_shnum * _header.e_shentsize, (void **)&_sectionHeaders) == g_resultFailure) {
        return g_resultFailure;
    }
    if (_header.e_ident[EI_DATA] != hostDataEncoding()) {
        swapSectionHeaders(_sectionHeaders, _header.e_shnum);
    }
    _sectionHeaderCount = _header.e_shnum;
    if (_header.e_shstrndx != SHN_UNDEF) {
        Elf32_Shdr *section = getSectionHeader(_header.e_shstrndx);
        if (section != 0 && section->sh_type == SHT_STRTAB) {
            _sectionHeaderStringTableSize = section->sh_size;
            if (readBlock(section->sh_offset, section->sh_size, (void **)&_sectionHeaderStringTable) == g_resultFailure) {
                return g_resultFailure;
            }
        }
    }
    return g_resultSuccess;
}

igResult igElfFile::close()
{
    if (_sectionHeaders != 0) {
        free(_sectionHeaders);
    }
    if (_sectionHeaderStringTable != 0) {
        free(_sectionHeaderStringTable);
    }
    if (_symbolStringTable != 0) {
        free(_symbolStringTable);
    }
    if (_symbols != 0) {
        free(_symbols);
    }
    return igProgramFile::close();
}

Elf32_Shdr *igElfFile::getSectionHeader(int index)
{
    if (_sectionHeaders != 0 && index >= 0 && index <= _sectionHeaderCount) {
        return (Elf32_Shdr *)((char *)_sectionHeaders + index * _header.e_shentsize);
    }
    return 0;
}

/* The index of the `nth` section (from 0) of the given type, or -1. */
int igElfFile::findSectionHeader(int sectionType, int nth)
{
    for (int i = 0; i < _sectionHeaderCount; i++) {
        int type = getSectionHeader(i)->sh_type;
        if (type == sectionType && nth-- == 0) {
            return i;
        }
    }
    return -1;
}

Elf32_Sym *igElfFile::getSymbol(int index)
{
    if (_symbols != 0 && index >= 0 && index <= _symbolCount) {
        return &_symbols[index];
    }
    return 0;
}

/* Loads the symbol table (the first SHT_SYMTAB section) and its string table, which is the SHT_STRTAB
 * section after it, before it or two after it that is not the section-name table. */
igResult igElfFile::loadSymbols()
{
    int index = findSectionHeader(SHT_SYMTAB, 0);
    if (index == -1) {
        igReport_Printf("No symbol section in: %s\n", _fileName.p);
        igReport_Flush();
        close();
        return g_resultFailure;
    }
    Elf32_Shdr *symbols = getSectionHeader(index);
    Elf32_Shdr *before = getSectionHeader(index - 1);
    Elf32_Shdr *after = getSectionHeader(index + 1);
    Elf32_Shdr *next = getSectionHeader(index + 2);
    if (after != 0 && after->sh_type == SHT_STRTAB && after->sh_size != _sectionHeaderStringTableSize) {
        _symbolStringTableSize = after->sh_size;
        if (readBlock(after->sh_offset, after->sh_size, (void **)&_symbolStringTable) == g_resultFailure) {
            return g_resultFailure;
        }
    } else if (before != 0 && before->sh_type == SHT_STRTAB && before->sh_size != _sectionHeaderStringTableSize) {
        _symbolStringTableSize = before->sh_size;
        if (readBlock(before->sh_offset, before->sh_size, (void **)&_symbolStringTable) == g_resultFailure) {
            return g_resultFailure;
        }
    } else if (next != 0 && next->sh_type == SHT_STRTAB && next->sh_size != _sectionHeaderStringTableSize) {
        _symbolStringTableSize = next->sh_size;
        if (readBlock(next->sh_offset, next->sh_size, (void **)&_symbolStringTable) == g_resultFailure) {
            return g_resultFailure;
        }
    } else {
        igReport_Printf("Can't find symbol string table in: %s\n", _fileName.p);
        igReport_Flush();
        close();
        return g_resultFailure;
    }
    _symbolCount = symbols->sh_size / sizeof(Elf32_Sym);
    if (readBlock(symbols->sh_offset, symbols->sh_size, (void **)&_symbols) == g_resultFailure) {
        return g_resultFailure;
    }
    if (_header.e_ident[EI_DATA] != hostDataEncoding()) {
        swapSymbols(_symbols, _symbolCount);
    }
    return g_resultSuccess;
}

/* Fills `symbolTable` with the file's symbols (only the functions when `globalFunctionsOnly`), sized and
 * address-ranged from a first pass over them. */
igResult igElfFile::loadSymbolTable(igSymbolTable *symbolTable, bool globalFunctionsOnly)
{
    char name[264];
    unsigned int lowAddress = -1U;
    unsigned int highAddress = 0;
    int i;
    int count = 0;
    if (_symbolCount == 0 && loadSymbols() == g_resultFailure) {
        return g_resultFailure;
    }
    if (_symbolCount == 0) {
        igReport_Printf("No symbols in: %s", _fileName.p);
        igReport_Flush();
        return g_resultFailure;
    }
    if (!globalFunctionsOnly) {
        count = _symbolCount;
    }
    for (i = 0; i < _symbolCount; i++) {
        Elf32_Sym *symbol = getSymbol(i);
        unsigned int address = symbol->st_value;
        if (address == 0 || address == -1U) {
            continue;
        }
        if (globalFunctionsOnly) {
            int info = symbol->st_info;
            int bind = ELF32_ST_BIND(info);
            if (!(bind == STB_GLOBAL || bind == STB_WEAK) && bind != STB_LOCAL) {
                continue;
            }
            if (ELF32_ST_TYPE(info) != STT_FUNC) {
                continue;
            }
            count++;
        }
        if (address < lowAddress) {
            lowAddress = address;
        }
        if (highAddress < address) {
            highAddress = address;
        }
    }
    highAddress = (highAddress & ~1023) + 1024;
    symbolTable->setCapacity(count);
    symbolTable->setHashCapacity(count * 4);
    symbolTable->setAddressRange(lowAddress & ~1023, highAddress);
    symbolTable->activate();
    for (int j = 0; j < _symbolCount; j++) {
        Elf32_Sym *symbol = getSymbol(j);
        if (globalFunctionsOnly) {
            int info = symbol->st_info;
            int bind = ELF32_ST_BIND(info);
            if (bind != STB_GLOBAL && bind != STB_WEAK && bind != STB_LOCAL) {
                continue;
            }
            if (ELF32_ST_TYPE(info) != STT_FUNC) {
                continue;
            }
        }
        demangle(_symbolStringTable + symbol->st_name, name, 255, 0);
        symbolTable->append(name, symbol->st_value, symbol->st_size, 0);
    }
    return g_resultSuccess;
}
}
}

static void demangleName(const char *in, char *out, int size)
{
    const char *cursor = in;
    char inner[256];
    int pointers = 0;
    int copy;
    int parts;
    int length;
    int advance;
    int limit;
    int c;
    char *open;
    while ((c = *cursor) != 0) {
        char kind = c;
        if (kind == 'P') {
            cursor++;
            pointers++;
        } else if (kind == 'Q') {
            cursor++;
            parts = *cursor - '0';
            if (parts > 0 && parts < 10) {
                cursor++;
                while (parts-- != 0) {
                    length = 0;
                    while ((c = *cursor) >= '0' && c <= '9') {
                        length = c - '0' + length * 10;
                        cursor++;
                    }
                    limit = size - 1;
                    copy = length;
                    if (copy > limit) {
                        copy = limit;
                    }
                    strncpy(out, cursor, copy);
                    out[copy] = 0;
                    open = strchr(out, '<');
                    if (open != 0) {
                        length = open - out;
                        memcpy(inner, open + 1, copy + 1 - length);
                        advance = length + 1;
                        if (advance > 254) {
                            advance = 254;
                        }
                        if (advance > size) {
                            advance = size;
                        }
                        out += advance;
                        size -= advance;
                        *out = 0;
                        demangleName(inner, out, size);
                        advance = strlen(out);
                        size -= advance;
                        out += advance;
                        if (size > 1) {
                            *out = '>';
                            size--;
                            out++;
                        }
                        if (size > 1) {
                            *out = 0;
                            size--;
                            out++;
                        }
                    } else {
                        cursor += length;
                        out += copy;
                        size -= copy;
                    }
                    if (parts != 0 && size > 2) {
                        size -= 2;
                        out[0] = ':';
                        out[1] = ':';
                        out += 2;
                    }
                }
            }
            while (pointers && size > 1) {
                *out = '*';
                size--;
                pointers--;
                out++;
                *out = 0;
            }
        } else {
            cursor++;
        }
    }
    *out = 0;
}

ElfOperatorName g_elfSpecialNames[] = {
    { "__ct", 0 },
    { "__dt", 0 },
    { "__as", "operator=" },
    { "__eq", "operator==" },
    { "__ne", "operator!=" },
    { "__gt", "operator>" },
    { "__ge", "operator>=" },
    { "__lt", "operator<" },
    { "__le", "operator<=" },
    { "__rf", "operator&" },
    { "__pt", "operator*" },
    { "__ls", "operator<<" },
    { "__rs", "operator>>" },
    { 0, 0 },
};

namespace Gap {
namespace Core {

igResult igElfFile::demangle(const char *input, char *output, int outputMax, int options)
{
    char inner[256];
    char *start;
    char *sep;
    char *bracket;
    int parts;
    int c;
    int length;
    int copy;
    int limit;
    int advance;
    int nameLength;
    char *scan;
    int i;
    char *tail;
    sep = strstr(*input != 0 ? input + 1 : input,"__");
    start = output;
    if (sep != 0) {
        nameLength = sep - input;
    } else {
        nameLength = strlen(input);
        if (nameLength > outputMax - 1) {
            nameLength = outputMax - 1;
        }
        strncpy(output, input, nameLength);
        output[nameLength] = 0;
        return g_resultSuccess;
    }
    if (sep[2] == 'Q') {
        sep += 2;
        sep++;
        parts = *sep - '0';
        if (parts > 0 && parts < 10) {
            sep++;
            while (parts-- != 0) {
                length = 0;
                while ((c = *sep) >= '0' && c <= '9') {
                    length = c - '0' + length * 10;
                    sep++;
                }
                limit = outputMax - 1;
                copy = length;
                if (copy > limit) {
                    copy = limit;
                }
                strncpy(output, sep, copy);
                output[copy] = 0;
                bracket = strchr(output, '<');
                if (bracket != 0) {
                    length = bracket - output;
                    memcpy(inner, bracket + 1, copy + 1 - length);
                    advance = length + 1;
                    if (advance > 254) {
                        advance = 254;
                    }
                    if (advance > outputMax) {
                        advance = outputMax;
                    }
                    output += advance;
                    outputMax -= advance;
                    *output = 0;
                    demangleName(inner, output, outputMax);
                    advance = strlen(output);
                    outputMax -= advance;
                    output += advance;
                    if (outputMax > 1) {
                        *output = '>';
                        outputMax--;
                        output++;
                    }
                    if (outputMax > 1) {
                        *output = 0;
                        outputMax--;
                        output++;
                    }
                } else {
                    sep += length;
                    output += copy;
                    outputMax -= copy;
                }
                if (outputMax > 2) {
                    outputMax -= 2;
                    output[0] = ':';
                    output[1] = ':';
                    output += 2;
                }
            }
        }
    }
    *output = 0;
    tail = output - 1;
    if (strncmp(input,"__", 2) == 0) {
        while (start < tail && *tail == ':') {
            tail--;
        }
        scan = tail;
        if (*tail != 0) {
            tail++;
        }
        while (start < scan && *scan != ':') {
            scan--;
        }
        if (*scan == ':') {
            scan++;
        }
        if (strncmp(input,"__ct", nameLength) == 0) {
            nameLength = tail - scan;
            if (nameLength > outputMax - 1) {
                nameLength = outputMax - 1;
            }
            strncpy(output, scan, nameLength);
            output[nameLength] = 0;
            return g_resultSuccess;
        }
        if (strncmp(input,"__dt", nameLength) == 0) {
            nameLength = tail - scan;
            if (outputMax > 0) {
                *output = '~';
                outputMax--;
                output++;
            }
            if (nameLength > outputMax - 1) {
                nameLength = outputMax - 1;
            }
            strncpy(output, scan, nameLength);
            output[nameLength] = 0;
            return g_resultSuccess;
        }
        for (i = 0; g_elfSpecialNames[i].mangled != 0; i++) {
            if (strncmp(g_elfSpecialNames[i].mangled, input, nameLength) == 0 && g_elfSpecialNames[i].name != 0) {
                nameLength = strlen(g_elfSpecialNames[i].name);
                if (nameLength > outputMax - 1) {
                    nameLength = outputMax - 1;
                }
                strncpy(output, g_elfSpecialNames[i].name, nameLength);
                output[nameLength] = 0;
                return g_resultSuccess;
            }
        }
    }
    if (nameLength > outputMax - 1) {
        nameLength = outputMax - 1;
    }
    strncpy(output, input, nameLength);
    output[nameLength] = 0;
    return g_resultSuccess;
}
}
}

static const char *lookupValueName(int value, const ElfValueName *table)
{
    const char *name;
    while ((name = table->name) != 0) {
        if (table->value == value) {
            return name;
        }
        table++;
    }
    return "";
}

static char *formatFlags(int flags, const ElfValueName *names, char *out)
{
    *out = 0;
    for (int i = 0; i < 32; i++) {
        int flag = flags & (1 << i);
        if (flag != 0) {
            const char *name = lookupValueName(flag, names);
            if (*name != 0) {
                const char *separator = *out != 0 ? "" : ", ";
                sprintf(&out[strlen(out)], "%s%s", separator, name);
            }
        }
    }
    return out;
}

ElfValueName g_elfClassNames[] = {
    { ELFCLASSNONE, "ELFCLASSNONE" },
    { ELFCLASS32, "ELFCLASS32" },
    { ELFCLASS64, "ELFCLASS64" },
    { 0, 0 },
};
ElfValueName g_elfDataNames[] = {
    { ELFDATANONE, "ELFDATANONE" },
    { ELFDATA2LSB, "ELFDATA2LSB" },
    { ELFDATA2MSB, "ELFDATA2MSB" },
    { 0, 0 },
};
ElfValueName g_elfTypeNames[] = {
    { ET_NONE, "ET_NONE" },
    { ET_REL, "ET_REL" },
    { ET_EXEC, "ET_EXEC" },
    { ET_DYN, "ET_DYN" },
    { ET_CORE, "ET_CORE" },
    { ET_LOPROC, "ET_LOPROC" },
    { ET_HIPROC, "ET_HIPROC" },
    { 0, 0 },
};
ElfValueName g_elfMachineNames[] = {
    { ET_NONE, "ET_NONE" },
    { EM_M32, "EM_M32" },
    { EM_SPARC, "EM_SPARC" },
    { EM_386, "EM_386" },
    { EM_68K, "EM_68K" },
    { EM_88K, "EM_88K" },
    { EM_860, "EM_860" },
    { EM_MIPS, "EM_MIPS" },
    { EM_MIPS_RS4_BE, "EM_MIPS_RS4_BE" },
    { 0, 0 },
};

namespace Gap {
namespace Core {

void igElfFile::dumpHeader()
{
    igReport_Printf("    ELF header:\n");
    igReport_Flush();
    igReport_Printf("        e_ident[EI_NIDENT]:\n");
    igReport_Flush();
    igReport_Printf("            EI_MAG0:    0x%2x\n", _header.e_ident[EI_MAG0]);
    igReport_Flush();
    igReport_Printf("            EI_MAG1:    '%c'\n", _header.e_ident[EI_MAG1]);
    igReport_Flush();
    igReport_Printf("            EI_MAG2:    '%c'\n", _header.e_ident[EI_MAG2]);
    igReport_Flush();
    igReport_Printf("            EI_MAG3:    '%c'\n", _header.e_ident[EI_MAG3]);
    igReport_Flush();
    igReport_Printf("            EI_CLASS:   %s\n", lookupValueName(_header.e_ident[EI_CLASS], g_elfClassNames));
    igReport_Flush();
    igReport_Printf("            EI_DATA:    %s\n", lookupValueName(_header.e_ident[EI_DATA], g_elfDataNames));
    igReport_Flush();
    igReport_Printf("            EI_VERSION: %d\n", _header.e_ident[EI_VERSION]);
    igReport_Flush();
    igReport_Printf("            EI_PAD:\n");
    igReport_Flush();
    igReport_Printf("        e_type:\t        %s\n", lookupValueName(_header.e_type, g_elfTypeNames));
    igReport_Flush();
    igReport_Printf("        e_machine:      %s\n", lookupValueName(_header.e_machine, g_elfMachineNames));
    igReport_Flush();
    igReport_Printf("        e_version:      %d\n", _header.e_version);
    igReport_Flush();
    igReport_Printf("        e_entry:        0x%08x\n", _header.e_entry);
    igReport_Flush();
    igReport_Printf("        e_phoff:        0x%08x\n", _header.e_phoff);
    igReport_Flush();
    igReport_Printf("        e_shoff:        0x%08x\n", _header.e_shoff);
    igReport_Flush();
    igReport_Printf("        e_flags:        0x%08x\n", _header.e_flags);
    igReport_Flush();
    igReport_Printf("        e_ehsize:       0x%08x\n", _header.e_ehsize);
    igReport_Flush();
    igReport_Printf("        e_phentsize:    0x%08x\n", _header.e_phentsize);
    igReport_Flush();
    igReport_Printf("        e_phnum:        0x%08x\n", _header.e_phnum);
    igReport_Flush();
    igReport_Printf("        e_shentsize:    0x%08x\n", _header.e_shentsize);
    igReport_Flush();
    igReport_Printf("        e_shnum:        0x%08x\n", _header.e_shnum);
    igReport_Flush();
    igReport_Printf("        e_shstrndx:     0x%08x\n", _header.e_shstrndx);
    igReport_Flush();
    igReport_Printf("\n");
    igReport_Flush();
}

void igElfFile::dumpSectionHeaders()
{
    igReport_Printf("    Section headers:  %d (0x%x)\n", _sectionHeaderCount, _sectionHeaderCount);
    igReport_Flush();
    for (int i = 0; i < _sectionHeaderCount; i++) {
        dumpSectionHeader(i, getSectionHeader(i));
    }
}
}
}

ElfValueName g_elfSectionTypeNames[] = {
    { SHT_NULL, "SHT_NULL" },
    { SHT_PROGBITS, "SHT_PROGBITS" },
    { SHT_SYMTAB, "SHT_SYMTAB" },
    { SHT_STRTAB, "SHT_STRTAB" },
    { SHT_RELA, "SHT_RELA" },
    { SHT_HASH, "SHT_HASH" },
    { SHT_DYNAMIC, "SHT_DYNAMIC" },
    { SHT_NOTE, "SHT_NOTE" },
    { SHT_NOBITS, "SHT_NOBITS" },
    { SHT_REL, "SHT_REL" },
    { SHT_SHLIB, "SHT_SHLIB" },
    { SHT_DYNSYM, "SHT_DYNSYM" },
    { SHT_LOPROC, "SHT_LOPROC" },
    { SHT_HIPROC, "SHT_HIPROC" },
    { SHT_LOUSER, "SHT_LOUSER" },
    { SHT_HIUSER, "SHT_HIUSER" },
    { 0, 0 },
};
ElfValueName g_elfSectionFlagNames[] = {
    { SHF_WRITE, "SHF_WRITE" },
    { SHF_ALLOC, "SHF_ALLOC" },
    { SHF_EXECINSTR, "SHF_EXECINSTR" },
    { SHF_MASKPROC, "SHF_MASKPROC" },
    { 0, 0 },
};

namespace Gap {
namespace Core {

void igElfFile::dumpSectionHeader(int index, Elf32_Shdr *sectionHeader)
{
    char flagText[128];

    igReport_Printf("    Section header [%d]:\n");
    igReport_Flush();
    igReport_Printf("        sh_name:\t     0x%x \"%s\"\n", sectionHeader->sh_name, _sectionHeaderStringTable + sectionHeader->sh_name);
    igReport_Flush();
    igReport_Printf("        sh_type:\t     %s\n", lookupValueName(sectionHeader->sh_type, g_elfSectionTypeNames));
    igReport_Flush();
    igReport_Printf("        sh_flags:        0x%08x (%s)\n", sectionHeader->sh_flags, formatFlags(sectionHeader->sh_flags, g_elfSectionFlagNames, flagText));
    igReport_Flush();
    igReport_Printf("        sh_addr:         0x%08x\n", sectionHeader->sh_addr);
    igReport_Flush();
    igReport_Printf("        sh_offset:       0x%08x\n", sectionHeader->sh_offset);
    igReport_Flush();
    igReport_Printf("        sh_size:         0x%08x\n", sectionHeader->sh_size);
    igReport_Flush();
    igReport_Printf("        sh_link:         0x%08x\n", sectionHeader->sh_link);
    igReport_Flush();
    igReport_Printf("        sh_info:         0x%08x\n", sectionHeader->sh_info);
    igReport_Flush();
    igReport_Printf("        sh_addralign:    0x%08x\n", sectionHeader->sh_addralign);
    igReport_Flush();
    igReport_Printf("        sh_entsize:      0x%08x\n", sectionHeader->sh_entsize);
    igReport_Flush();
    igReport_Printf("\n");
    igReport_Flush();
}

void igElfFile::dumpSymbols()
{
    igReport_Printf("    Symbols:  %d (0x%x)\n", _symbolCount, _symbolCount);
    igReport_Flush();
    for (int i = 0; i < _symbolCount; i++) {
        dumpSymbol(i, getSymbol(i));
    }
}
}
}

ElfValueName g_elfSymbolBindNames[] = {
    { STB_LOCAL, "STB_LOCAL" },
    { STB_GLOBAL, "STB_GLOBAL" },
    { STB_WEAK, "STB_WEAK" },
    { STB_LOPROC, "STB_LOPROC" },
    { STB_HIPROC, "STB_HIPROC" },
    { 0, 0 },
};
ElfValueName g_elfSymbolTypeNames[] = {
    { STT_NOTYPE, "STT_NOTYPE" },
    { STT_OBJECT, "STT_OBJECT" },
    { STT_FUNC, "STT_FUNC" },
    { STT_SECTION, "STT_SECTION" },
    { STT_FILE, "STT_FILE" },
    { STT_LOPROC, "STT_LOPROC" },
    { STT_HIPROC, "STT_HIPROC" },
    { 0, 0 },
};

namespace Gap {
namespace Core {

void igElfFile::dumpSymbol(int index, Elf32_Sym *symbol)
{
    Elf32_Shdr *section = getSectionHeader(symbol->st_shndx);
    const char *sectionName;
    if (section != 0) {
        sectionName = _sectionHeaderStringTable + section->sh_name;
    } else {
        sectionName = "";
    }
    igReport_Printf("    Symbol [%d]:\n", index);
    igReport_Flush();
    igReport_Printf("        st_name:\t     0x%x \"%s\"\n", symbol->st_name, _symbolStringTable + symbol->st_name);
    igReport_Flush();
    igReport_Printf("        st_value:        0x%08x\n", symbol->st_value);
    igReport_Flush();
    igReport_Printf("        st_size:         0x%08x\n", symbol->st_size);
    igReport_Flush();
    igReport_Printf("        st_info:         0x%08x\n", symbol->st_info);
    igReport_Flush();
    igReport_Printf("            bind:            %s\n", lookupValueName(ELF32_ST_BIND(symbol->st_info), g_elfSymbolBindNames));
    igReport_Flush();
    igReport_Printf("            type:            %s\n", lookupValueName(ELF32_ST_TYPE(symbol->st_info), g_elfSymbolTypeNames));
    igReport_Flush();
    igReport_Printf("        st_other:        0x%08x\n", symbol->st_other);
    igReport_Flush();
    igReport_Printf("        st_shndx:        0x%08x \"%s\"\n", symbol->st_shndx, sectionName);
    igReport_Flush();
    igReport_Printf("\n");
    igReport_Flush();
}
}
}
