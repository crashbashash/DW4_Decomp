namespace Gap {
namespace Core {

void igExternalIndexedEntry::readPreRead(igIGBFile *igb)
{
    setRef(((igDirectory *)(((int *)((igObjectList *)igb->_externalDirectoryList)->_data)[_directoryIndex]))->getRef(_entryIndex));
    igb->setRef(_index, (void *)_ref);
}
}
}

