namespace Gap {
namespace Attrs {

void igAttrPool::addNonSharableType(igMetaObject *meta)
{
    ((igObjectList *)(::igMetaObjectList *)_nonSharableMetaList.p)->appendUnique((igObject *)meta);
}
}
}

static inline void clearBytes(char *p, unsigned int n) {
    if (p != 0) {
        do {
            *p = 0;
            n--;
            p++;
        } while (n != 0);
    }
}

namespace Gap {
namespace Attrs {

void igAttrPool::resetFields(int flag)
{
    igMetaObject *metas[4];
    int i;

    igObject::resetFields(flag);
    clearBytes((char *)metas, sizeof(metas));
    metas[0] = Gap::Attrs::igTextureBindAttr::getClassTypeSafe();
    metas[1] = Gap::Attrs::igTextureAttr::getClassTypeSafe();
    metas[2] = Gap::Attrs::igLightAttr::getClassTypeSafe();
    metas[3] = Gap::Attrs::igLightStateAttr::getClassTypeSafe();
    for (i = 0; i < 4; i++) {
        addNonSharableType(metas[i]);
    }
}
}
}

