namespace Gap {
namespace Sg {

/* Draws the skin, the attached skins and the attached graphs, with the appearance's segment overrides in force. */
IG_TRAVERSAL_RETURN igAppearance::traverse(igCommonTraversal *traversal) {
    int i;
    IG_TRAVERSAL_RETURN result = IG_TRAVERSAL_CONTINUE;
    int overrideCount = _segmentOverrideNameList->_count;
    for (i = 0; i < overrideCount; i++) {
        igNode *graph = _segmentOverrideGraphList->get(i);
        traversal->pushSegmentOverride(_segmentOverrideNameList->get(i)->getBuffer(), graph);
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
        traversal->popSegmentOverride(_segmentOverrideNameList->get(i)->getBuffer());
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
