namespace Gap {
namespace Core {

/* Read the pool info from its section of `registry` (the configuration registry by default). Without a
 * section, the defaults section names it under the info's own name. */
igResult igMemoryPoolInfo::loadFromRegistry(igRegistry *registry, const char *sectionName)
{
    igStringObjRef value;
    int sectionHandle = -1;
    if (registry == 0) {
        registry = ArkCore->getRegistry();
    }
    if (registry == 0) {
        return g_resultFailure;
    }
    if (sectionName == 0 || *sectionName == 0) {
        int defaults = registry->findSection(g_memoryPoolsSectionName, false);
        if (defaults == -1) {
            return g_resultFailure;
        }
        if (!registry->getValue(defaults, getName(), value, "", false)) {
            return g_resultFailure;
        }
        sectionName = value->getBuffer();
    }
    if (sectionName != 0 && *sectionName != 0) {
        sectionHandle = registry->findSection(sectionName, false);
        if (sectionHandle == -1) {
            return g_resultFailure;
        }
    }
    if (loadFromRegistry(registry, sectionHandle) == g_resultSuccess) {
        return g_resultSuccess;
    }
    return g_resultFailure;
}
}
}

char *g_memoryPoolInfoNameKey = "Name";
char *g_memoryPoolInfoHandleKey = "Handle";
char *g_memoryPoolInfoAliasedToKey = "AliasedTo";
char *g_memoryPoolInfoSizeKey = "Size";
char *g_memoryPoolInfoMaxSizeKey = "MaxSize";
char *g_memoryPoolInfoAddressKey = "Address";
char *g_memoryPoolInfoClassKey = "Class";
char *g_memoryPoolInfoArenaTypeKey = "ArenaType";
char *g_memoryPoolInfoSourceKey = "Source";
char *g_memoryPoolInfoScopeKey = "Scope";
char *g_memoryPoolInfoDebugOptionsKey = "DebugOptions";
char *g_memoryPoolInfoReleaseOptionsKey = "ReleaseOptions";
char *g_memoryPoolInfoDebugCheckingKey = "DebugChecking";
char *g_memoryPoolInfoReleaseCheckingKey = "ReleaseChecking";
char *g_memoryPoolInfoDebugMessagesKey = "DebugMessages";
char *g_memoryPoolInfoReleaseMessagesKey = "ReleaseMessages";
char *g_memoryPoolInfoEventTrackerCapacityKey = "EventTrackerCapacity";

namespace Gap {
namespace Core {

igResult igMemoryPoolInfo::loadFromRegistry(igRegistry *registry, int sectionHandle)
{
    if (registry == 0) {
        registry = ArkCore->getRegistry();
    }
    if (registry == 0) {
        return g_resultFailure;
    }
    registry->getValue(sectionHandle, g_memoryPoolInfoNameKey, _name, _name, false);
    registry->getValue(sectionHandle, g_memoryPoolInfoHandleKey, _handleName, _handleName, false);
    registry->getValue(sectionHandle, g_memoryPoolInfoAliasedToKey, _aliasedTo, _aliasedTo, false);
    registry->getValue(sectionHandle, g_memoryPoolInfoSizeKey, _size, _size, false);
    registry->getValue(sectionHandle, g_memoryPoolInfoMaxSizeKey, _maxSize, _maxSize, false);
    registry->getValue(sectionHandle, g_memoryPoolInfoAddressKey, _address, _address, false);
    registry->getValue(sectionHandle, g_memoryPoolInfoClassKey, _class, _class, false);
    registry->getValue(sectionHandle, g_memoryPoolInfoArenaTypeKey, _arenaType, _arenaType, false);
    registry->getValue(sectionHandle, g_memoryPoolInfoSourceKey, _source, _source, false);
    registry->getValue(sectionHandle, g_memoryPoolInfoScopeKey, _scope, _scope, false);
    registry->getValue(sectionHandle, g_memoryPoolInfoDebugOptionsKey, _debugOptions, _debugOptions, false);
    registry->getValue(sectionHandle, g_memoryPoolInfoReleaseOptionsKey, _releaseOptions, _releaseOptions, false);
    registry->getValue(sectionHandle, g_memoryPoolInfoDebugCheckingKey, _debugChecking, _debugChecking, false);
    registry->getValue(sectionHandle, g_memoryPoolInfoReleaseCheckingKey, _releaseChecking, _releaseChecking, false);
    registry->getValue(sectionHandle, g_memoryPoolInfoDebugMessagesKey, _debugMessages, _debugMessages, false);
    registry->getValue(sectionHandle, g_memoryPoolInfoReleaseMessagesKey, _releaseMessages, _releaseMessages, false);
    registry->getValue(sectionHandle, g_memoryPoolInfoEventTrackerCapacityKey, _eventTrackerCapacity, _eventTrackerCapacity, false);
    return g_resultSuccess;
}

void igMemoryPoolInfo::trimCapacity()
{
    igInfo::trimCapacity();
    _handleName = 0;
    _aliasedTo = 0;
    _size = 0;
    _maxSize = 0;
    _address = 0;
    _class = 0;
    _arenaType = 0;
    _source = 0;
    _scope = 0;
    _debugOptions = 0;
    _releaseOptions = 0;
    _debugChecking = 0;
    _releaseChecking = 0;
    _debugMessages = 0;
    _releaseMessages = 0;
    _eventTrackerCapacity = 0;
}
}
}

/* A string field as printed: an unset one prints as the empty text. */
namespace Gap {
namespace Core {

/* A string field as printed: an unset one prints as the empty text. */
#define TEXT_OR_NONE(text) ((text) != 0 ? (const char *)(text) : "")
void igMemoryPoolInfo::dump()
{
    IG_PRINTF(("igMemoryPoolInfo:          %s\n", TEXT_OR_NONE(_name != 0 ? (const char *)_name : (const char *)emptyString)));
    IG_PRINTF(("    _handleName:           %s\n", TEXT_OR_NONE(_handleName)));
    IG_PRINTF(("    _aliasedTo:            %s\n", TEXT_OR_NONE(_aliasedTo)));
    IG_PRINTF(("    _size:                 %d\n", _size));
    IG_PRINTF(("    _maxSize:              %d\n", _maxSize));
    IG_PRINTF(("    _address:              0x%08x\n", _address));
    IG_PRINTF(("    _class:                %s\n", TEXT_OR_NONE(_class)));
    IG_PRINTF(("    _arenaType:            %s\n", TEXT_OR_NONE(_arenaType)));
    IG_PRINTF(("    _source:               %s\n", TEXT_OR_NONE(_source)));
    IG_PRINTF(("    _scope:                %s\n", TEXT_OR_NONE(_scope)));
    IG_PRINTF(("    _debugOptions:         %s\n", TEXT_OR_NONE(_debugOptions)));
    IG_PRINTF(("    _releaseOptions:       %s\n", TEXT_OR_NONE(_releaseOptions)));
    IG_PRINTF(("    _debugChecking:        %s\n", TEXT_OR_NONE(_debugChecking)));
    IG_PRINTF(("    _releaseChecking:      %s\n", TEXT_OR_NONE(_releaseChecking)));
    IG_PRINTF(("    _debugMessages:        %s\n", TEXT_OR_NONE(_debugMessages)));
    IG_PRINTF(("    _releaseMessages:      %s\n", TEXT_OR_NONE(_releaseMessages)));
    IG_PRINTF(("    _eventTrackerCapacity: %d\n", _eventTrackerCapacity));
}
#undef TEXT_OR_NONE
}
}
#undef TEXT_OR_NONE

