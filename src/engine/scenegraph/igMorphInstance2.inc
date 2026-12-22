namespace Gap {
namespace Sg {

/* Gives the targets with a weight, and the weights, to every blender. */
void igMorphInstance2::updateCoefficientList() {
    _activeTargetList->removeAll();
    unsigned int coefficientCount = _coefficientList->getCount();
    for (unsigned int i = 0; i < coefficientCount; i++) {
        if (igAbsf(_coefficientList->get(i)) > IGMINVALUE) {
            _activeTargetList->append(i);
        }
    }
    igMorphBlenderList *blenders = _morphGeometry->_blenderList;
    unsigned int targetCount = _activeTargetList->getCount();
    for (int j = 0; j < blenders->getCount(); j++) {
        igMorphBlender *blender = blenders->get(j);
        blender->setTargetCount(targetCount);
        for (unsigned int k = 0; k < targetCount; k++) {
            int target = _activeTargetList->get(k);
            blender->setCoefficient(k, _coefficientList->get(target));
            blender->setTarget(k, target);
        }
    }
}

void igMorphInstance2::update(long long time) {
    if (_morphSequence != 0) {
        _morphSequence->update(_coefficientList, time);
    }
    updateCoefficientList();
}
}
}
