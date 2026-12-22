namespace Gap {
namespace Core {

void igPsx2ThreadManager::initDefaults()
{
    igResult created = _sema->activate();
}

void igThreadManager::userRegister()
{
    _ThreadManager = _instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    igSmartPointer<igThread> master(igThread::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem)));
    master->_isMaster = true;
    master->setThreadToCurrent();
    _ThreadManager->addThread(master);
}

void igThreadManager::userUnregister()
{
    igThread *thread = _ThreadManager->getCallingThread();
    _ThreadManager->removeThread(thread);
    thread->release();
    _ThreadManager->release();
    _ThreadManager = 0;
}
}
}

