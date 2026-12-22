namespace Gap {
namespace Core {
igThreadManager *igThreadManager::_ThreadManager;

void igPsx2ThreadManager::initDefaults()
{
    igResult created = _sema->activate();
}

void igThreadManager::userRegister()
{
    _ThreadManager = _instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    igSmartPointer<igThread> master = igThread::_instantiateRefFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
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
