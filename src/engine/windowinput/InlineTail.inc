namespace Gap {
namespace Display {

void igInterfaceManager::addEventProducer(igEventProducer *device)
{
    _devices->append(device);
}
}
}

/* Retail's copy of igNonRefCountedObjectStack::getMeta, kept in this unit. */
igMetaObject *igNonRefCountedObjectStack_GetMeta(void) {
    return Gap::Utils::igNonRefCountedObjectStack::getClassMeta();
}

void igNonRefCountedObjectStack_TrimCapacity(igDataList *arg0) {
    int temp_a1;

    temp_a1 = arg0->_count;
    if (temp_a1 < arg0->_capacity) {
        ((Gap::Core::igDataList *)arg0)->setCapacity(temp_a1, 4);
    }
}

