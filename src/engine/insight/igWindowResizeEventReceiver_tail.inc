namespace Gap {
namespace Insight {

bool igWindowResizeEventReceiver::windowResizeEvent(int width, int height)
{
    igSmartPointer<igViewportResizedMessage> message = igViewportResizedMessage::_instantiateRefFromPool(getMemoryPool());
    message->_origin = g_vec2Zero;
    message->_size = igVec2f((float)width, (float)height);
    _insightCore->_messenger->postMessage(message);
    return false;
}

void igInsightCore::registerManager(igInfoManager *manager)
{
    if (!isRegistered(manager)) {
        _managerList->append(manager);
        manager->_insight = this;
        manager->registerToInsight();
    }
}

void igInsightCore::unRegisterManager(igInfoManager *manager)
{
    if (isRegistered(manager)) {
        manager->unRegisterFromInsight();
        manager->_insight = 0;
        _managerList->remove(manager);
    }
}
/* Whether the core already holds manager in its manager list. */
int igInsightCore::isRegistered(igInfoManager *manager)
{
    return _managerList->find(manager) >= 0;
}

void igInsightCore::schedule(igInfoManager *manager)
{
    if (!_scheduler->isScheduled(manager))
        _scheduler->schedule(manager);
}

void igInsightCore::unschedule(igInfoManager *manager)
{
    if (_scheduler->isScheduled(manager))
        _scheduler->unschedule(manager);
}

void igInsightCore::registerAllPlugins()
{
    igMetaObject *meta;
    int count = igMetaObject_CountTree(meta = (igMetaObject *)igInsightPlugin::getClassTypeSafe());
    for (int i = 0; i < count; i++) {
        igMetaObject *type = (igMetaObject *)igMetaObject_GetTreeNode(meta, i);
        igSmartPointer<igInsightPlugin> plugin(
            (igInsightPlugin *)igMetaObject_CreateInstanceRef(type, getMemoryPool()).get(), kRetainReference);
        if (plugin)
            registerPlugin(plugin);
    }
}

void igInsightCore::registerPlugin(igInsightPlugin *plugin)
{
    _plugins->append(plugin);
    plugin->registerPlugin(this);
}

void igInsightCore::unregisterPlugin(igInsightPlugin *plugin)
{
    plugin->unregisterPlugin(this);
    _plugins->removeByValue(plugin, 0);
}

void igInsightCore::unregisterAllPlugins()
{
    for (int i = _plugins->getCount() - 1; i >= 0; i--)
        unregisterPlugin(_plugins->get(i));
}

void igInsightCore::appendRenderer(igRenderer *renderer)
{
    renderer->setVisualContext(_visualContext);
    _rendererList->append(renderer);
}

void igInsightCore::removeRenderer(igRenderer *renderer)
{
    igResult removed = _rendererList->remove(renderer);
    if (removed == g_resultSuccess)
        renderer->setVisualContext(0);
}

igInfoManager *igInsightCore::getManagerByType(igMetaObject *type)
{
    for (unsigned int i = 0; i < _managerList->getCount(); i++) {
        igInfoManager *manager = _managerList->get(i);
        if (manager->getMeta() == type)
            return manager;
    }
    return 0;
}
void igInsightCore::appendRendererDependency(igObject *before, igObject *after)
{
    _rendererList->appendDependency(before, after);
}
}
}

