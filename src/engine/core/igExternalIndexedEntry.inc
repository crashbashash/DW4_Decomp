namespace Gap {
namespace Core {

void igExternalIndexedEntry::readPreRead(igIGBFile *igb)
{
    setRef(igb->_externalDirectoryList->get(_directoryIndex)->getRef(_entryIndex));
    igb->setRef(_index, _ref);
}
}
}
