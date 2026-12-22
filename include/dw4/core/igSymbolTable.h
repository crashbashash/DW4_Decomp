#ifndef DW4_CORE_IGSYMBOLTABLE_H
#define DW4_CORE_IGSYMBOLTABLE_H

#include "dw4/core/igObject.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igIntListNoClean.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringTable.h"
#include "dw4/core/igUnsignedIntListNoClean.h"

namespace Gap {
namespace Core {
/* The program's symbols by address: from an address in the code to the function and its source file. 44 bytes. */
class igSymbolTable : public igObject {
public:
    int _capacity;                                 /* +8 */
    int _hashCapacity;                             /* +12 */
    unsigned int _lowAddress;                      /* +16 */
    unsigned int _highAddress;                     /* +20 */
    unsigned int _hashIncrement;                   /* +24 */
    igSmartPointer<igUnsignedIntListNoClean> _symbols; /* +28 */
    igSmartPointer<igIntListNoClean> _hashIndex;   /* +32 */
    igSmartPointer<igStringTable> _symbolNames;    /* +36 */
    igSmartPointer<igStringTable> _sourceFileNames; /* +40 */
    IG_OBJECT_DEFINE(igSymbolTable)
protected:
    static igMetaField *k_capacity;
public:
    static igMetaField *k_hashCapacity;
    static igMetaField *k_lowAddress;
    static igMetaField *k_highAddress;
    static igMetaField *k_hashIncrement;
    static igMetaField *k_symbols;
    static igMetaField *k_hashIndex;
    static igMetaField *k_symbolNames;
    static igMetaField *k_sourceFileNames;
    void setCapacity(int capacity);
    void setHashCapacity(int capacity);
    void setAddressRange(unsigned int lowAddress, unsigned int highAddress);
    void activate();
    virtual int getCount() const;
    virtual igResult setCount(int count);
    virtual igResult get(int index, char *symbolName, int symbolNameMaxLen, igCodeAddress &symbolAddress, int &symbolSize, char *sourceFileName, int sourceFileNameMaxLen);
    virtual int find(igCodeAddress address);
    virtual igResult find(igCodeAddress address, char *symbolName, int symbolNameMaxLen, igCodeAddress &symbolAddress, int &symbolSize, char *sourceFileName, int sourceFileNameMaxLen, int &sourceLine);
    virtual int appendUnique(const char *symbolName, igCodeAddress symbolAddress, int symbolSize, const char *sourceFileName);
    virtual int append(const char *symbolName, igCodeAddress symbolAddress, int symbolSize, const char *sourceFileName);
protected:
    virtual int hash(igCodeAddress address) const;
public:
    virtual bool addHashSymbol(igCodeAddress address, unsigned int size, int symbolOffset);
    virtual void rehash(int size);
private:
    inline void computeHashIncrement() { if (_hashCapacity != 0) { _hashIncrement = (_highAddress - _lowAddress) / _hashCapacity; if ((_highAddress - _lowAddress) % _hashCapacity != 0) _hashIncrement = _hashIncrement + 1; } else { _hashIncrement = 1; } } /* our name */
};
}
}

#endif
