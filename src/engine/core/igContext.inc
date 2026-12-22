namespace Gap {
namespace Core {
void igContext::makeCurrent() {
}

bool igContext::isCurrent() const
{
    return true;
}

/* Lists the extensions of a context: every class derived from igContextExt. */
void igContext::generateExtList() {
    if (_pExtList == 0) {
        _pExtList = igContextExtInfoList::_instantiateFromPool(getMemoryPool());
        _pExtList->release();
        getMeta();
        igMetaObject *meta = igMetaObject::findType("igContextExt");
        _iNumExts = meta->getDerivedTypeCount() - 1;
        _pExtList->setCapacity(_iNumExts);
        _pExtList->setCount(_iNumExts);
        for (int i = 0; i < _iNumExts; i++) {
            igMetaObject *node = meta->getDerivedType(i + 1);
            igContextExtInfo *info = igContextExtInfo::_instantiateFromPool(getMemoryPool());
            info->_pMeta = node;
            info->_pName = (const char *)node->_name;
            info->_pVendorName = 0;
            _pExtList->set(i, info);
            info->release();
        }
    }
}

const igContextExtInfoList *igContext::getExtList()
{
    if (_pExtList == 0) {
        generateExtList();
    }
    if (_iNumExts <= 0) {
        return 0;
    }
    return _pExtList;
}

const igMetaObject *igContext::getExtMeta(char *pExtName)
{
    int i;
    bool searching;

    igContextExtInfo *info = 0;
    if (_pExtList == 0) {
        generateExtList();
    }
    i = 0;
    if (_iNumExts <= 0) {
        return 0;
    }
    searching = true;
    while (i < _iNumExts && searching) {
        info = _pExtList->get(i);
        if (strcmp(info->_pName, pExtName) == 0) {
            searching = false;
        } else {
            i++;
        }
    }
    if (searching == true) {
        return 0;
    }
    return info->_pMeta;
}

igContextExt *igContext::getExt(char *pExtName)
{
    const igMetaObject *meta = getExtMeta(pExtName);
    if (meta == 0) {
        return 0;
    }
    igContextExt *extension = findExtInstance(meta);
    if (extension == 0) {
        extension = (igContextExt *)meta->createInstance(getMemoryPool());
        if (extension != 0) {
            if (!extension->checkContextRequirements(this)) {
                extension->release();
                extension = 0;
            } else {
                _pExtInstances->append(extension);
                extension->release();
                extension->setContext(this);
            }
        }
    }
    return extension;
}

igContextExt *igContext::findExtInstance(const igMetaObject *extMeta)
{
    for (int i = 0; i < _pExtInstances->_count; i++) {
        if (_pExtInstances->get(i)->isOfType(extMeta) != 0) {
            return _pExtInstances->get(i);
        }
    }
    return 0;
}
}
}
