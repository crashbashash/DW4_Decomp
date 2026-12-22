namespace Gap {
namespace Core {

void igExternalInfoEntry::readSetup(igIGBFile *igb)
{
    igInfo *info;

    info = ((igDirectory *)(*(int *)(igb->_externalDirectoryList->_data + (_directoryIndex * 4))))->getInfo(_infoName.p);
    if (info != 0) {
        igb->setRef(_index, info->resolve(_key.p));
        return;
    }
    igb->setRef(_index, 0);
}
}
}

/* Adds a directory entry that finds `object` again on load through `info`, under `key`; an object
 * already in the directory is not added twice. */
bool igDirectory_AddExternalInfoRef(igDirectory *directory, igInfo *info, const char *key, igObject *object) {
    int index = directory->binaryFind((igRefMetaField *)igDirEntry::k_ref, object);
    if (index >= 0 && index < directory->_count && (igObject *)directory->getRef(index) == object) {
        return 0;
    }
    igSmartPointer<igExternalInfoEntry> entry = igExternalInfoEntry::_instantiateRefFromPool(directory->getMemoryPool());
    entry->setDirectoryIndex(directory->_externalDirectoryList->find(info->_directory, 0));
    entry->setInfoName(info->_name.p != 0 ? info->_name.p : (char *)emptyString);
    entry->setKey(key);
    entry->setRef(object);
    entry->_index = index;
    insertObject((igDataList *)directory, index, entry.get());
    return 1;
}
