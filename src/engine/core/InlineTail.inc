namespace Gap {
namespace Core {

void igPsx2File::initDefaults()
{
    _prefix = defaultPrefix;
}
}
}

namespace Gap {
namespace Core {

bool igStackMemoryPool::usesAlchemyRawMemory()
{
    return _isAlchemyMemory;
}

bool igStackMemoryPool::usesRawMemory() const
{
    return 1;
}

igResult igStackMemoryPool::setMaxSize(long long bytes)
{
    return g_resultFailure;
}

bool igStackMemoryPool::implementsGetMemorySize() const
{
    return 1;
}
}
}

igMetaObject *igMemoryPoolContextInfo_GetMeta(void) {
    return g_igMemoryPoolContextInfo_metaObject;
}

int MemoryContext_GetMeta(void) {
    return g_MemoryContext_metaObject;
}

int igEventTracker_GetMeta(void) {
    return (int)g_igEventTracker_metaObject;
}

namespace Gap {
namespace Core {

void igMallocMemoryPool::releaseDefaults()
{
    _instanceCount--;
    igMemoryPool::releaseDefaults();
}

void igMallocMemoryPool::reset()
{

}

void igMallocMemoryPool::deactivate()
{
    _isActive = 0;
}

igResult igMallocMemoryPool::setRawMemoryForPool(void *rawMemory, long long bytes, bool isAlchemyMemory)
{
    return g_resultFailure;
}

bool igMallocMemoryPool::usesAlchemyRawMemory()
{
    return 0;
}

void *igMallocMemoryPool::getRawMemoryForPool() const
{
    return 0;
}

bool igMallocMemoryPool::usesRawMemory() const
{
    return 0;
}

bool igAliasMemoryPool::implementsGetMemorySize() const
{
    return 1;
}
}
}
