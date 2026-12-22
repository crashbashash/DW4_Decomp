namespace Gap {
namespace Sg {

/* Gives the targets with a weight, and the weights, to everything that is morphed. */
void igMorphInstance2::updateCoefficientList() {
    _nonNullCoefficientIndex->removeAll();
    unsigned int coefficientCount = _coefficient->getCount();
    for (unsigned int i = 0; i < coefficientCount; i++) {
        if (igAbsf(_coefficient->get(i)) > IGMINVALUE) {
            _nonNullCoefficientIndex->append(i);
        }
    }
    igMorphDataList *morphList = _morphGeometry->_morphList;
    unsigned int targetCount = _nonNullCoefficientIndex->getCount();
    for (int j = 0; j < morphList->getCount(); j++) {
        igMorphData *morph = morphList->get(j);
        morph->setTargetCount(targetCount);
        for (unsigned int k = 0; k < targetCount; k++) {
            int target = _nonNullCoefficientIndex->get(k);
            morph->setCoefficient(k, _coefficient->get(target));
            morph->setTarget(k, target);
        }
    }
}

void igMorphInstance2::update(long long time) {
    if (_morphSequence != 0) {
        _morphSequence->update(_coefficient, time);
    }
    updateCoefficientList();
}
}
}
