#undef CAST_INLINE

void igAnimationState_UpdateLocalTime(igAnimationState *s, long long t) {
    long long r; float x;
    if (DAT_0048d8c0 != t || DAT_0048d8c8 != s->_timeScale) {
        x = (float)(unsigned int)(int)(t >> 18);
        x *= s->_timeScale;
        DAT_00562570 = __fixsfdi(x);
        DAT_0048d8c0 = t;
        DAT_0048d8c8 = s->_timeScale;
    }
    r = DAT_00562570 << 18;
    r += s->_timeBias;
    s->_localTime = r;
}

namespace Gap {
namespace Sg {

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

