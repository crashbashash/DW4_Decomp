#ifndef DW4_CORE_IGLOCATIONTABLE_H
#define DW4_CORE_IGLOCATIONTABLE_H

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
/* Code addresses with their function and their place in the source, each kept once. 32 bytes. */
class igLocationTable : public igObject {
public:
    int _capacity;                                 /* +8 */
    int _hashCapacity;                             /* +12 */
    igSmartPointer<igUnsignedIntListNoClean> _locations; /* +16 */
    igSmartPointer<igIntListNoClean> _hashIndex;   /* +20 */
    igSmartPointer<igStringTable> _symbolNames;    /* +24 */
    igSmartPointer<igStringTable> _sourceFileNames; /* +28 */
    IG_OBJECT_DEFINE(igLocationTable)
protected:
    static igMetaField *k_capacity;
public:
    static igMetaField *k_hashCapacity;
    static igMetaField *k_locations;
    static igMetaField *k_hashIndex;
    static igMetaField *k_symbolNames;
    static igMetaField *k_sourceFileNames;
    void setHashCapacity(int capacity);
    void setCapacity(int capacity);
    void activate();
    void deactivate();
    bool isActive() const;
    virtual int getCount() const;
    virtual igResult setCount(int count);
    virtual igResult get(int index, igCodeAddress &address, char *symbolName, int symbolNameMaxLen, int &symbolOffset, char *sourceFileName, int sourceFileNameMaxLen, int &sourceLine);
    virtual int find(igCodeAddress address);
    virtual igResult find(igCodeAddress address, char *symbolName, int symbolNameMaxLen, int &symbolOffset, char *sourceFileName, int sourceFileNameMaxLen, int &sourceLine);
    virtual int appendUnique(igCodeAddress address, const char *symbolName, int symbolOffset, const char *sourceFileName, int sourceLine);
    virtual int append(igCodeAddress address, const char *symbolName, int symbolOffset, const char *sourceFileName, int sourceLine);
protected:
    virtual int hash(igCodeAddress address) const;
public:
    virtual bool addHashLocation(igCodeAddress address, int locationOffset);
    virtual void rehash(int size);
};
}
}

#endif
