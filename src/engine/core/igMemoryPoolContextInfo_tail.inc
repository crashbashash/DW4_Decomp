namespace Gap {
namespace Core {

int igMemoryPoolContextInfo::getMemoryPoolInfoCount() const
{
    return _memoryPoolInfos->getCount();
}

igMemoryPoolInfo *igMemoryPoolContextInfo::getMemoryPoolInfo(int index)
{
    return _memoryPoolInfos->get(index);
}

void igMemoryPoolContextInfo::adoptMemoryPoolInfo(igMemoryPoolInfo *memoryPoolInfo)
{
    if (memoryPoolInfo != 0) {
        _memoryPoolInfos->append(memoryPoolInfo);
        memoryPoolInfo->release();
    }
}

void igMemoryPoolContextInfo::addMemoryPoolInfo(igMemoryPoolInfo *memoryPoolInfo)
{
    _memoryPoolInfos->append(memoryPoolInfo);
}

void igMemoryPoolContextInfo::removeMemoryPoolInfo(igMemoryPoolInfo *memoryPoolInfo)
{
    _memoryPoolInfos->removeByValue(memoryPoolInfo, 0);
}

void igMemoryPoolContextInfo::removeAllMemoryPoolInfos()
{
    _memoryPoolInfos->removeAll();
}

igMemoryPoolInfo *igMemoryPoolContextInfo::findMemoryPoolInfo(const char *name)
{
    int count = _memoryPoolInfos->getCount();
    for (int i = 0; i < count; i++) {
        igMemoryPoolInfo *info = _memoryPoolInfos->get(i);
        if (info != 0 && strcmp(info->getName(), name) == 0) {
            return info;
        }
    }
    return 0;
}

/* Handle names compare without their "kIGMemoryPool" and "Handle" prefixes. */
igMemoryPoolInfo *igMemoryPoolContextInfo::findMemoryPoolInfoByHandleName(const char *handleName)
{
    int count = _memoryPoolInfos->getCount();
    if (handleName == 0 || *handleName == 0) {
        return 0;
    }
    if (strncmp(handleName, "kIGMemoryPool", 13) == 0) {
        handleName += 13;
    }
    if (strncmp(handleName, "Handle", 6) == 0) {
        if (strlen(handleName) != 6) {
            handleName += 6;
        }
    }
    for (int i = 0; i < count; i++) {
        igMemoryPoolInfo *info = _memoryPoolInfos->get(i);
        if (info != 0) {
            const char *infoHandle = info->_handleName;
            if (infoHandle != 0 && *infoHandle != 0) {
                if (strncmp(infoHandle, "kIGMemoryPool", 13) == 0) {
                    infoHandle += 13;
                }
                if (strncmp(infoHandle, "Handle", 6) == 0) {
                    if (strlen(handleName) != 6) {
                        infoHandle += 6;
                    }
                }
                if (strcmp(infoHandle, handleName) == 0) {
                    return info;
                }
            }
        }
    }
    return 0;
}

/* The smart pointer is declared and never assigned: retail clears its slot on entry and releases it on
 * every return, so the source had the local with its use compiled out. */
/* The smart pointer is declared and never assigned: retail clears its slot on entry and releases it on every
 * return, so the source had the local with its use compiled out. */
igResult igMemoryPoolContextInfo::loadFromRegistry(igRegistry *registry, const char *sectionName)
{
    igSmartPointer<igObject> unused;
    int sectionHandle;
    if (registry == 0) {
        registry = ArkCore->getRegistry();
    }
    if (registry == 0) {
        return g_resultFailure;
    }
    if (sectionName == 0 || *sectionName == 0) {
        sectionName = g_memoryPoolsSectionName;
    }
    sectionHandle = registry->findSection(sectionName, false);
    if (sectionHandle == -1) {
        return g_resultFailure;
    }
    if (loadFromRegistry(registry, sectionHandle) == g_resultSuccess) {
        return g_resultSuccess;
    }
    return g_resultFailure;
}
}
}

static inline const char *poolInfoName(igMemoryPoolInfo *info) {
    return info->_name != 0 ? (const char *)info->_name : (const char *)emptyString;
}

namespace Gap {
namespace Core {

/* Read every key of section `index` of `ini` (the memory pools section by default) as a memory pool info:
 * the key names the info and its value names the section the info reads its settings from. An info the
 * context already holds is reset first; a new one is added once it has read. An info that takes over
 * another info's handle replaces it. */
/* Read every key of the section (the memory pools section by default) as a memory pool info: the key names the
 * info and its value names the section the info reads its settings from. An info the context already holds is reset
 * first; a new one is added once it has read. An info that takes over another info's handle replaces it. */
igResult igMemoryPoolContextInfo::loadFromRegistry(igRegistry *registry, int sectionHandle)
{
    if (registry == 0) {
        registry = ArkCore->getRegistry();
    }
    if (registry == 0) {
        return g_resultFailure;
    }
    if (sectionHandle == -1) {
        sectionHandle = registry->findSection(g_memoryPoolsSectionName, false);
        if (sectionHandle == -1) {
            return g_resultFailure;
        }
    }
    unsigned int count = registry->getKeyCount(sectionHandle);
    igSmartPointer<igStringObj> key;
    igSmartPointer<igStringObj> infoSection;
    igSmartPointer<igMemoryPoolInfo> poolInfo;
    for (unsigned int i = 0; i < count; i++) {
        if (!registry->getKeyName(sectionHandle, i, key)) {
            break;
        }
        if (registry->getValue(sectionHandle, key->getBuffer(), infoSection, "", false)
            && infoSection.p != 0 && infoSection->_length != 0) {
            bool created;
            poolInfo = findMemoryPoolInfo(key->getBuffer());
            if (poolInfo.p == 0) {
                poolInfo = igMemoryPoolInfo::_instantiateRefFromPool(getMemoryPool());
                created = true;
            } else {
                poolInfo->setAliasedTo(0);
                poolInfo->_size = 0;
                poolInfo->_maxSize = 0;
                poolInfo->_address = 0;
                poolInfo->setClass(0);
                poolInfo->setArenaType(0);
                poolInfo->setSource(0);
                poolInfo->setScope(0);
                created = false;
            }
            igMemoryPoolInfo *info = poolInfo;
            if (info->loadFromRegistry(registry, infoSection->getBuffer()) == g_resultSuccess) {
                if (poolInfo->getName() == 0 || *poolInfo->getName() == 0) {
                    poolInfo->setName(key->getBuffer());
                }
                const char *handle = poolInfo->_handleName;
                if (handle != 0 && *handle != 0) {
                    igMemoryPoolInfo *previous = findMemoryPoolInfoByHandleName(handle);
                    if (previous != poolInfo.p) {
                        removeMemoryPoolInfo(previous);
                    }
                }
            }
            if (created) {
                addMemoryPoolInfo(poolInfo);
            }
        }
    }
    return g_resultSuccess;
}

/* Print the context's name, then each of its memory pool infos after a blank line. */
/* Print the context's name, then each of its memory pool infos after a blank line. */
void igMemoryPoolContextInfo::dump()
{
    int count = getMemoryPoolInfoCount();
    int i;
    igMemoryPoolInfo *info;
    IG_PRINTF(("igMemoryPoolContextInfo:  %s\n", getName()));
    for (i = 0; i < count; i++) {
        if ((info = getMemoryPoolInfo(i)) != 0) {
            IG_PRINTF((newline_2));
            info->dump();
        }
    }
}
}
}
