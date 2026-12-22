bool g_enbayaEnabled;

namespace Gap {
namespace Sg {

igSmartPointer<igEnbayaContextPool> igEnbayaAnimationState::_contextPool;
PgAnimationContextImp *igEnbayaAnimationState::_currentContext;
igGetMetaObjectFunction *igEnbayaAnimationState::_originalAnimationStateProxy;

/* While Enbaya is on, an animation state is created as an igEnbayaAnimationState. The states the pool already holds are
 * released, and as many of the class now in force take their place. */
void igEnbayaAnimationState::setEnbayaEnabled(bool mode) {
    if (mode != g_enbayaEnabled) {
        int count = 0;
        igAnimationStatePool *pool = igAnimationCombiner::statePool;
        if (pool != 0) {
            count = pool->getCount();
            pool->removeAll();
        }
        if (mode) {
            _originalAnimationStateProxy = igAnimationState::getClassTypeSafe()->_abstractProxy;
            igMetaObject *stateMeta = igAnimationState::getClassTypeSafe();
            stateMeta->_abstractProxy = getClassMeta;
            igMemoryPool *memoryPool = igGetMemoryPool(kIGMemoryPoolHandleSystem);
            _contextPool = igEnbayaContextPool::_instantiateRefFromPool(memoryPool);
        } else {
            igAnimationState::getClassTypeSafe()->_abstractProxy = _originalAnimationStateProxy;
            _contextPool.clear();
        }
        if (igAnimationCombiner::statePool != 0) {
            igAnimationCombiner::statePool->igObjectList::setCount(count);
        }
        g_enbayaEnabled = mode;
    }
}

void igEnbayaAnimationState::userRegister() {
    setEnbayaEnabled(true);
}

void igEnbayaAnimationState::userUnregister() {
    setEnbayaEnabled(false);
}

void igEnbayaAnimationState::postFileRead()
{
    if (g_enbayaEnabled) {
        activate();
    }
}
}
}

bool g_fastCacheDecodingEnabled;

namespace Gap {
namespace Sg {

/* Starts a decoder on the stream of the first track that has one. */
void igEnbayaAnimationState::activate()
{
    PgAnimationStream *stream = 0;
    igAnimationTrackList *tracks = _animation->getTrackList();
    int trackCount = tracks->getCount();
    for (int i = 0; i < trackCount; i++) {
        igEnbayaTransformSource *source;
        igAnimationTrack *track = tracks->get(i);
        if (track != 0 && (source = (igEnbayaTransformSource *)track->getSource()) != 0 && source->isOfType(igEnbayaTransformSource::getClassMeta())) {
            stream = source->getEnbayaAnimationSource()->_enbayaAnimationStream;
            break;
        }
    }
    if (stream != 0) {
        _context = _contextPool->allocate(_animation->getTrackList()->getCount());
        if (!g_fastCacheDecodingEnabled) {
            _fastCacheDecodingState = 0;
        }
        _context->initialize(PgAnimationStreamImp::create(stream), _fastCacheDecodingState);
    }
}

void igEnbayaAnimationState::deactivate()
{
    PgAnimationContextImp *context = _context;
    if (context != 0) {
        _contextPool->deallocate(context, _animation->getTrackList()->getCount());
    }
}

void igEnbayaAnimationState::preVisit()
{
    _currentContext = _context;
}

void igEnbayaAnimationState::postVisit()
{
    _currentContext = 0;
    PgAnimationContextImp *context = _context;
    if (context != 0 && context->_tracksInFastCache) {
        context->storeFastCache();
    }
}
}
}
