int igPsx2IopRpcConnection_GetMeta(void)
{
    return (int)g_igPsx2IopRpcConnection_metaObject;
}

namespace Gap {
namespace Core {

void igPsx2File::initDefaults()
{
    _prefix = defaultPrefix;
}
}
}

int igPsx2CallStackTracer_GetMeta(void)
{
    return (int)g_igPsx2CallStackTracer_metaObject;
}

int igStandardQueue_GetMeta(void) {
    return (int)g_igStandardQueue_metaObject;
}

igMetaObject *igStackMemoryPool_GetMeta(void) {
    return g_igStackMemoryPool_metaObject;
}

unsigned char igStackMemoryPool_IsAlchemyMemory(igStackMemoryPool *self) {
    return self->_isAlchemyMemory;
}

/* igStackMemoryPool vtable slot 29 (+0x74): constant leaf returning 1. The igArenaMemoryPool and
 * igMallocMemoryPool versions return 0 and igPageMemoryPool returns 1. */
int igStackMemoryPool_IsSecondaryAllocator(igStackMemoryPool *self) {
    return 1;
}

void igStackMemoryPool_SetMaxSize(int *status_out) {
    *status_out = g_resultFailure.v;
}

int Gap__Core__igStackMemoryPool__vfunc_83(void) {
    return 1;
}

int igProgramFile_GetMeta(void)
{
    return (int)g_igProgramFile_metaObject;
}

int igElfFile_GetMeta(void) {
    return (int)g_igElfFile_metaObject;
}

int igSymbolTable_GetMeta(void) {
    return (int)g_igSymbolTable_metaObject;
}

int igStringTable_GetMeta(void) {
    return (int)g_igStringTable_metaObject;
}

igMetaObject *igQueue_GetMeta(void) {
    return g_igQueue_metaObject;
}

int igPluginHelper_GetMeta(void) {
    return (int)g_igPluginHelper_metaObject;
}

igMetaObject *igMemoryPoolContextInfo_GetMeta(void) {
    return g_igMemoryPoolContextInfo_metaObject;
}

int MemoryContext_GetMeta(void) {
    return g_MemoryContext_metaObject;
}

int igMemoryDictionary_GetMeta(void) {
    return (int)g_igMemoryDictionary_metaObject;
}

int igLocationTable_GetMeta(void) {
    return (int)g_igLocationTable_metaObject;
}

int igEventTracker_GetMeta(void) {
    return (int)g_igEventTracker_metaObject;
}

int igDriverDatabase_GetMeta(void) {
    return (int)g_igDriverDatabase_metaObject;
}

int igCallStackTracer_GetMeta(void) {
    return (int)g_igCallStackTracer_metaObject;
}

igMetaObject *igCallStackTable_GetMeta(void) {
    return g_igCallStackTable_metaObject;
}

int igMemoryDescriptorMetaField_GetMeta(void) {
    return (int)g_igMemoryDescriptorMetaField_metaObject;
}

int igMemoryDescriptorMetaField_GetDescriptor(void) {
    return (int)g_igMemoryDescriptorMetaField_descriptor;
}

int igMallocMemoryPool_GetMeta(void) {
    return (int)g_igMallocMemoryPool_metaObject;
}

void igMallocMemoryPool_ReleaseDefaults(igMemoryPoolView *self) {
    g_igMallocMemoryPool_instanceCount = (g_igMallocMemoryPool_instanceCount + -1);
    igMemoryPool_ReleaseDefaults(self);
}

void igMallocMemoryPool_Reset(void) {

}

/* Deactivates the pool: clears the reflected _isActive flag (igBoolMetaField, +112). */
void igMallocMemoryPool_Deactivate(igMallocMemoryPool *self) {
    self->_isActive = 0;
}

void igMallocMemoryPool_SetRawMemory(int *statusOut) {
    *statusOut = g_resultFailure.v;
}

int igMallocMemoryPool_IsAlchemyMemory(void) {
    return 0;
}

int igMallocMemoryPool_GetRawMemory(void) {
    return 0;
}

int igMallocMemoryPool_IsSecondaryAllocator(void) {
    return 0;
}

int igArenaMemoryPool_GetMeta(void) {
    return (int)g_igArenaMemoryPool_metaObject;
}

int igPageMemoryPool_GetMeta(void) {
    return (int)g_igPageMemoryPool_metaObject;
}

int igAliasMemoryPool_GetMeta(void) {
    return (int)g_igAliasMemoryPool_metaObject;
}

int Gap__Core__igAliasMemoryPool__vfunc_83(void) {
    return 1;
}

igMetaObject *igDependencyMetaField_GetMeta(void) {
    return g_igDependencyMetaField_metaObject;
}

int igDependencyMetaField_GetDescriptor(void) {
    return (*(int *)&g_igDependencyMetaField_descriptor);
}

int igErrorHandler_GetMeta(void) {
    return (int)g_igErrorHandler_metaObject;
}

int igObjectStringMap_GetMeta(void) {
    return (int)g_igObjectStringMap_metaObject;
}

int igPluginRepository_GetMeta(void) {
    return (int)g_igPluginRepository_metaObject;
}

igMetaObject *igPluginRepositoryList_GetMeta(void) {
    return g_igPluginRepositoryList_metaObject;
}

int igStringObj_GetMeta(void) {
    return (int)g_igStringObj_metaObject;
}

igMetaObject *igStringObjList_GetMeta(void) {
    return g_igStringObjList_metaObject;
}

igMetaObject *igThreadList_GetMeta(void) {
    return g_igThreadList_metaObject;
}

igMetaObject *igNonRefCountedThreadList_GetMeta(void) {
    return g_igNonRefCountedThreadList_metaObject;
}

igMetaObject *igNonRefCountedThreadList_GetElementMeta(void) {
    return g_igThread_metaObject;
}

int igPluginRepositoryList_GetElementMeta(void) {
    return (int)g_igPluginRepository_metaObject;
}

igMetaObject *igStringObjList_GetElementMeta(void) {
    return g_igStringObj_metaObject;
}

igMetaObject *igThreadList_GetElementMeta(void) {
    return g_igThread_metaObject;
}

