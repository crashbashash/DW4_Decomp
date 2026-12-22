namespace Gap {
namespace Core {

/* Adds the repositories of the registry's PLUGINS section, each entry a name and its locations. */
void igPluginHelper::loadDefaultRepositories()
{
    igRegistry *registry = (igRegistry *)g_objectSystem->configRegistry;
    int section = registry->findSection("PLUGINS", true);
    if (section >= 0) {
        unsigned int count = registry->getKeyCount(section);
        for (unsigned int i = 0; i < count; i++) {
            igStringObjRef name;
            if (!registry->getKeyName(section, i, name)) {
                continue;
            }
            igSmartPointer<igStringRefList> locations = igStringRefList::_instantiateRefFromPool(getMemoryPool());
            if (!registry->getValue(section, igStringObj_Text(name), locations, 0)) {
                continue;
            }
            for (int j = 0; j < locations->getCount(); j++) {
                appendRepository(igStringObj_Text(name), locations->get(j));
            }
        }
    }
}

void igPluginHelper::userDestruct()
{
    int count = _loadedPlugins->getCount();
    for (int i = 0; i < count; i++) {
        _libraryLoader->unload(igSmartPointer<igLibrary>(_loadedPlugins->get(i), kRetainReference));
    }
}

/* What a service thread is started with. */
struct QueueServiceArgs {
    igQueue::igQueueFunction *service;
    igQueue *queue;
};

/* The function of every service thread: hands each item it removes from the queue to the service until that fails. */
static void *serviceQueue(void *argument)
{
    QueueServiceArgs *args = (QueueServiceArgs *)argument;
    void *item;
    igQueue *queue = args->queue;
    igQueue::igQueueFunction *service = args->service;
    Memory_FreeBuffer(args);
    for (queue->remove(&item, true); service(item) == g_resultSuccess; queue->remove(&item, true)) {
    }
    return 0;
}

/* Starts a thread that serves the queue with `service`. */
igThread *igQueue::addServiceFunction(igQueueFunction *service, unsigned int stackSize)
{
    igMemoryPoolView *pool = (igMemoryPoolView *)getMemoryPool();
    QueueServiceArgs *args = (QueueServiceArgs *)pool->malloc(sizeof(QueueServiceArgs));
    args->service = service;
    args->queue = this;
    igThread *thread = igThread::_instantiateFromPool(pool);
    thread->setFunction(serviceQueue);
    thread->setFunctionArgument(args);
    thread->createStack(stackSize);
    if (thread->activate() == g_resultSuccess) {
        _serviceThreads->append(thread);
    }
    return thread;
}

igThreadManager *igThreadManager::_ThreadManager;

void igQueue::removeAllServiceFunctions()
{
    int count = _serviceThreads->getCount();
    for (int i = 0; i < count; i++) {
        igThread *thread = _serviceThreads->get(i);
        if (thread->isActive()) {
            igResult terminated = thread->terminate();
        }
        if (thread->isActive()) {
            igResult joined = igThreadManager::getThreadManager()->getCallingThread()->join(thread);
        }
        thread->release();
    }
    if (count > 0) {
        _serviceThreads->removeAll();
    }
}

void igQueue::releaseDefaults()
{
    removeAllServiceFunctions();
}
}
}

