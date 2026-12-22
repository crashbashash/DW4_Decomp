#undef CAST_INLINE

namespace Gap {
namespace Sg {

/* The state's own clock: the time scaled, plus the bias. The last answer is kept: the states of many combiners are
 * asked for the same time and scale. */
void igAnimationState::updateLocalTime(long long currentAbsoluteTime) {
    static long long lastTime = -1;
    static float lastTimeScale = -1.0f;
    static long long lastScaledTime;
    if (lastTime != currentAbsoluteTime || lastTimeScale != _timeScale) {
        float time = (float)(unsigned int)(currentAbsoluteTime >> IG_UTILS_LONG_TIME_PRECISION_DROP);
        time *= _timeScale;
        lastScaledTime = (long long)time;
        lastTime = currentAbsoluteTime;
        lastTimeScale = _timeScale;
    }
    long long localTime = lastScaledTime << IG_UTILS_LONG_TIME_PRECISION_DROP;
    localTime += _timeBias;
    _localTime = localTime;
}

void igAnimationState::activate() {

}

void igAnimationState::deactivate() {

}

void igAnimationState::preVisit() {

}

void igAnimationState::postVisit() {

}
}
}

namespace Gap {
namespace Sg {

/* Draws the skin, the attached skins and the attached graphs, with the appearance's segment overrides in force. */
int igAppearance::traverse(igCommonTraversal *traversal) {
    int i;
    int result = 0;
    int overrideCount = _segmentOverrideNameList->_count;
    for (i = 0; i < overrideCount; i++) {
        igNode *graph = _segmentOverrideGraphList->get(i);
        traversal->pushSegmentOverride((const char *)overrideName(_segmentOverrideNameList, i), graph);
    }
    if (_skin != 0) {
        result = _skin->traverse(traversal);
    }
    for (i = 0; i < _attachedSkins->getCount(); i++) {
        _attachedSkins->get(i)->traverse(traversal);
    }
    for (i = 0; i < _attachedGraphs->getCount(); i++) {
        traversal->dispatch(_attachedGraphs->get(i));
    }
    for (i = 0; i < overrideCount; i++) {
        traversal->popSegmentOverride((const char *)overrideName(_segmentOverrideNameList, i));
    }
    return result;
}

void igAppearance::attachGraph(igNode *graph) {
    ((Gap::Core::igObjectList *)_attachedGraphs.p)->append((Gap::Core::igObject *)graph);
}

bool igAppearance::detachGraph(igNode *graph) {
    return ((Gap::Core::igObjectList *)((igTDataList< ::igObject *> *)_attachedGraphs.p))->removeAllByValue((Gap::Core::igObject *)graph, 0) > 0;
}
}
}

