unsigned char g_enbayaEnabled;

namespace Gap {
namespace Sg {

/* While Enbaya is on, an animation state is created as an igEnbayaAnimationState. The states the pool already holds are
 * released, and as many of the class now in force take their place. */
void igEnbayaAnimationState::setEnbayaEnabled(int mode) {
    if ((mode & 0xFF) != g_enbayaEnabled) {
        int count = 0;
        igAnimationStatePool *pool = igAnimationCombiner::statePool.p;
        if (pool != 0) {
            count = pool->getCount();
            pool->removeAll();
        }
        if (mode != 0) {
            _originalAnimationStateProxy = igAnimationState::getClassTypeSafe()->_abstractProxy;
            igMetaObject *stateMeta = igAnimationState::getClassTypeSafe();
            stateMeta->_abstractProxy = (int)getClassMeta;
            igMemoryPoolView *memoryPool = Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem);
            _contextPool.release();
            _contextPool.p = igEnbayaContextPool::_instantiateFromPool(memoryPool);
        } else {
            igAnimationState::getClassTypeSafe()->_abstractProxy = _originalAnimationStateProxy;
            _contextPool.clear();
        }
        if (igAnimationCombiner::statePool.p != 0) {
            igAnimationCombiner::statePool->igObjectList::setCount(count);
        }
        g_enbayaEnabled = mode;
    }
}

void igEnbayaAnimationState::userRegister() {
    setEnbayaEnabled(1);
}

void igEnbayaAnimationState::userUnregister() {
    setEnbayaEnabled(0);
}

void igEnbayaAnimationState::userPostLoad()
{
    if (g_enbayaEnabled != 0) {
        activate();
    }
}
}
}

unsigned char g_fastCacheDecodingEnabled;

namespace Gap {
namespace Sg {

/* Starts a decoder on the stream of the first track that has one. */
void igEnbayaAnimationState::activate()
{
    PgAnimationStream *stream;
    int i;
    igAnimationTrackList *tracks;
    int trackCount;
    igAnimationTrack *track;
    igEnbayaTransformSource *source;
    stream = 0;
    tracks = _animation->getTrackList();
    trackCount = tracks->getCount();
    for (i = 0; i < trackCount; i++) {
        track = tracks->get(i);
        if (track != 0 && (source = (igEnbayaTransformSource *)track->getSource()) != 0 && source->isOfType(igEnbayaTransformSource::getClassMeta()) != 0) {
            stream = source->getEnbayaAnimationSource()->_enbayaAnimationStream;
            break;
        }
    }
    if (stream != 0) {
        _context = _contextPool->allocate(_animation->getTrackList()->getCount());
        if (g_fastCacheDecodingEnabled == 0) {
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
