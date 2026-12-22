igMetaObject *igVertexDataList_GetElementMeta(void) {
    return g_igVertexData_metaObject;
}

void igDataList_TrimCapacity(igDataList *list) {
    int count;

    count = list->_count;
    if (count < list->_capacity) {
        ((Gap::Core::igDataList *)list)->setCapacity(count, 8);
    }
}
