namespace Gap {
namespace Core {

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
    igMemory::igFree((Gap::igMemoryRef)args);
    for (queue->remove(&item, true); service(item) == g_resultSuccess; queue->remove(&item, true)) {
    }
    return 0;
}

/* Starts a thread that serves the queue with `service`. */
igThread *igQueue::addServiceFunction(igQueueFunction *service, unsigned int stackSize)
{
    igMemoryPool *pool = getMemoryPool();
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
