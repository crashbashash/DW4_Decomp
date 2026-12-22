namespace Gap {
namespace Core {

void igPsx2File::initDefaults()
{
    _prefix = defaultPrefix;
}

bool igStackMemoryPool::usesAlchemyRawMemory()
{
    return _isAlchemyMemory;
}

bool igStackMemoryPool::usesRawMemory() const
{
    return true;
}

igResult igStackMemoryPool::setMaxSize(long long bytes)
{
    return g_resultFailure;
}

bool igStackMemoryPool::implementsGetMemorySize() const
{
    return true;
}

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
    _isActive = false;
}

igResult igMallocMemoryPool::setRawMemoryForPool(void *rawMemory, long long bytes, bool isAlchemyMemory)
{
    return g_resultFailure;
}

bool igMallocMemoryPool::usesAlchemyRawMemory()
{
    return false;
}

void *igMallocMemoryPool::getRawMemoryForPool() const
{
    return 0;
}

bool igMallocMemoryPool::usesRawMemory() const
{
    return false;
}

bool igAliasMemoryPool::implementsGetMemorySize() const
{
    return true;
}
}
}
