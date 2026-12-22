#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/attrs/igTextureBindAttrDispatchView.h"
#include "dw4/core/igobject_release.h"
#include "dw4/game/beTextureCtrl.h"
#include "dw4/game/beTextureCtrlInfo.h"
#include "dw4/game/beTextureCtrlWork.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"
#include "dw4/attrs/igTextureBindAttr.h"
#include "dw4/support/emptyString.h"
#include "dw4/support/list-services.h"

extern "C" igMetaObject *beTextureCtrl_GetMeta(void);

namespace Gap {
namespace Bec {

void beTextureCtrl::prepare() {
    _isFirstTime = 1;
    _work = 0;
}

igMetaObject *beTextureCtrl::getInfoMeta()
{
    return Gap::Bec::beTextureCtrlInfo::getClassMeta();
}

void beTextureCtrl::onAddRam(beBaseInfoRam *ram) {
    if (_work == 0) {
        void *pool = getMemoryPool();
        pool = g_useOwnerAllocator ? pool : Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
        _work = beTextureCtrlWork::_instantiateRefFromPool((igMemoryPoolView *)pool);
    }
    beTextureCtrlInfo *info = (beTextureCtrlInfo *)ram->_parentInfo;
    if (info->_isTexture != 0) {
        int count = info->_dataList_->getCount();
        for (int i = 0; i < count; i++) {
            _work->_textureList->append(info->_dataList_->get(i));
        }
    } else {
        int count = info->_dataList_->getCount();
        for (int i = 0; i < count; i++) {
            _work->_attributeList->append(info->_dataList_->get(i));
        }
    }
}

/* On the first frame, binds to each attribute set the texture whose name its entry gives. */
void beTextureCtrl::updateRam(beBaseInfoRam *ram) {
    if (_isFirstTime != 0) {
        if (((beTextureCtrlInfo *)ram->_parentInfo)->_isTexture == 0) {
            int attributeCount = _work->_attributeList->getCount();
            for (int attributeIndex = 0; attributeIndex < attributeCount; attributeIndex++) {
                beTextureCtrlAttr *entry = (beTextureCtrlAttr *)_work->_attributeList->get(attributeIndex);
                beTextureCtrlData *texture = (beTextureCtrlData *)_work->_textureList->search((igStringMetaField *)igNamedObject::k_name, entry->getName());
                if (texture != 0) {
                    void *pool = getMemoryPool();
                    pool = g_useOwnerAllocator ? pool : Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
                    igSmartPointer<igTextureBindAttr> attr(igTextureBindAttr::_instantiateFromPool((igMemoryPoolView *)pool));
                    attr->setTexture(texture->_tex);
                    igAttrSet *attrSet = entry->_attrSet;
                    int boundCount = attrSet->_attributes->getCount();
                    for (int boundIndex = 0; boundIndex < boundCount; boundIndex++) {
                        igAttr *existing = attrSet->_attributes->get(boundIndex);
                        if (igTextureBindAttr::getClassMeta() == existing->getMeta()) {
                            attrSet->_attributes->removeByValue(existing, 0);
                            break;
                        }
                    }
                    attrSet->_attributes->append(attr);
                }
            }
        }
        _isFirstTime = 0;
    }
}
}
}

igMetaObject *beTextureCtrl_GetMeta(void)
{
    return Gap::Bec::beTextureCtrl::getClassMeta();
}
