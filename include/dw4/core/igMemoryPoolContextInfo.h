#ifndef DW4_CORE_IGMEMORYPOOLCONTEXTINFO_H
#define DW4_CORE_IGMEMORYPOOLCONTEXTINFO_H

#include "dw4/core/igInfo.h"
#include "dw4/core/igMemoryPoolInfoList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Core {
/* The pools a program starts with, as its registry file describes them. 24 bytes. */
class igMemoryPoolContextInfo : public igInfo {
public:
    igSmartPointer<igMemoryPoolInfoList> _memoryPoolInfos; /* +20 */
    IG_OBJECT_DEFINE(igMemoryPoolContextInfo)
private:
    static igMetaField *k_memoryPoolInfos;
public:
    inline const igMemoryPoolInfoList *getMemoryPoolInfos() const { return _memoryPoolInfos; }
    int getMemoryPoolInfoCount() const;
    igMemoryPoolInfo *getMemoryPoolInfo(int index);
    void adoptMemoryPoolInfo(igMemoryPoolInfo *memoryPoolInfo);
    void addMemoryPoolInfo(igMemoryPoolInfo *memoryPoolInfo);
    void removeMemoryPoolInfo(igMemoryPoolInfo *memoryPoolInfo);
    void removeAllMemoryPoolInfos();
    igMemoryPoolInfo *findMemoryPoolInfo(const char *name);
    igMemoryPoolInfo *findMemoryPoolInfoByHandleName(const char *handleName);
    virtual igResult loadFromRegistry(igRegistry *registry, const char *sectionName);
    virtual igResult loadFromRegistry(igRegistry *registry, int sectionHandle);
    virtual void dump();
};
}
}

#endif
