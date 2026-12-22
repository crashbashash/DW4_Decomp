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

void igNonRefCountedObjectStack_TrimCapacity(igDataList *list) {
    int count = list->_count;
    if (count < list->_capacity)
        ((Gap::Core::igDataList *)list)->setCapacity(count, 4);
}

