#include "dw4/game/beLayerCtl.h"
#include "dw4/game/beLayerInfo.h"
#include "dw4/game/beMessenger.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/scenegraph/igLightStateSet.h"
#include "dw4/viewer/igViewerSceneInfoManager.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igObject.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igNamedObject.h"
#include <string.h>
#include "dw4/support/emptyString.h"
#include "dw4/game/receivers.h"

/* beLayerCtl sorts the scene root's children into named layers. ORDER builds an igSwitch,
 * "LayerSwt", under the root's light state set (or its "LAYERPARENT" child), gives it one igGroup
 * per beLayerGroup of the receiver's info plus a "NONE" group, and moves every other root child
 * into the layer of the same name (NONE when no layer matches). SWITCH, REMOVE, GETNAMELIST and
 * GETLAYERNODE then address the layers by name. */

namespace Gap {
namespace Bec {

void beLayerCtl::prepare() {
    _isOrdered = 0;
    if (_layerSwt) {
        while (_layerSwt->getChildCount() > 0) {
            _layerSwt->removeChild(0);
        }
        _layerSwt = 0;
    }
}

void beLayerCtl::onAddRam(beBaseInfoRam *ram)
{
    _messenger->registerReceiver(ram, "LAYERCTL", 0, ANY_RAM);
}

igMetaObject *beLayerCtl::getInfoMeta()
{
    return beLayerInfo::getClassMeta();
}

void beLayerCtl::updateRam(beBaseInfoRam *ram)
{
}

bool beLayerCtl::onMessage(beBaseInfoRam *ram, beMessengerWork *work) {
    beLayerInfo *info = (beLayerInfo *)ram->_parentInfo;
    switch (_messenger->resolveEnumValue(getMessageMetaEnum(), work->_message)) {
    case ORDER: {
        igViewerSceneInfoManager *viewer = (igViewerSceneInfoManager *)_insight->getManagerByType(igViewerSceneInfoManager::getClassMeta());
        igGroup *root = viewer->_parameters->_scene;
        if (!_isOrdered) {
            _layerSwt = igSwitch::_instantiateRefFromPool(poolFor(this, kIGMemoryPoolHandleUser0));
            _layerSwt->setName("LayerSwt");
            igGroup *lights = 0;
            for (int i = 0; i < root->getChildCount(); i++) {
                igNode *node = root->getChild(i);
                igMetaObject *lightMeta = igLightStateSet::getClassMeta();
                if (lightMeta == node->getMeta()) lights = (igGroup *)node;
            }
            if (lights == 0) return 0;
            igGroup *parent = 0;
            for (int j = 0; j < lights->getChildCount(); j++) {
                igGroup *node = (igGroup *)lights->getChild(j);
                if (node->getName() != 0 && strcmp("LAYERPARENT", node->getName()) == 0) { parent = node; break; }
            }
            if (parent != 0) parent->appendChild(_layerSwt);
            else lights->appendChild(_layerSwt);
            _isOrdered = 1;
        }
        beLayerGroupList *groups = info->_groups;
        if (groups == 0) return 1;
        for (int g = 0; g < groups->getCount(); g++) {
            igSmartPointer<igGroup> layer = igGroup::_instantiateRefFromPool(userPool(this));
            layer->setName(groups->get(g)->getName());
            _layerSwt->appendChild(layer);
        }
        igSmartPointer<igGroup> none = igGroup::_instantiateRefFromPool(userPool(this));
        none->setName("NONE");
        _layerSwt->appendChild(none);
        int index = 0;
        while (index < root->getChildCount()) {
            igNode *node = root->getChild(index);
            if (node->getName() == 0) node->setName("NONE");
            if (strcmp("ROOTATTR", node->getName()) == 0 || igLightStateSet::getClassMeta() == node->getMeta()) {
                index++;
            } else {
                const char *name = node->getName();
                igGroup *target = 0;
                for (int k = 0; k < _layerSwt->getChildCount(); k++) {
                    igGroup *layer = (igGroup *)_layerSwt->getChild(k);

                    if (strcmp(name, layer->getName()) == 0) { target = layer; break; }
                }
                if (target != 0) target->appendChild(node);
                else none->appendChild(node);
                root->removeChild(node);
            }
        }
        _messenger->appendBool(1);
        break;
    }
    case SWITCH: {
        if (_messenger->getStringCount() < 2) return 0;
        const char *layerName = _messenger->getString(0);
        const char *control = _messenger->getString(1);
        if (strcmp(layerName, "ALL") == 0) {
            switch (_messenger->resolveEnumValue(getSwtCtlMetaEnum(), control)) {
            case CLR: _layerSwt->deactivateAllChildren(); break;
            case SET: _layerSwt->activateAllChildren(); break;
            case FLIP: break;
            }
        } else {
            for (int i = 0; i < _layerSwt->getChildCount(); i++) {
                if (strcmp(_layerSwt->getChild(i)->getName(), layerName) == 0) {
                    switch (_messenger->resolveEnumValue(getSwtCtlMetaEnum(), control)) {
                    case CLR: _layerSwt->deactivateChild(i); break;
                    case SET: _layerSwt->activateChild(i); break;
                    case FLIP: {
                        igSwitch *layers = _layerSwt;
                        if (layers->_childMask->isOn(i)) layers->deactivateChild(i);
                        else layers->activateChild(i);
                        break; }
                    }
                    break;
                }
            }
        }
        break;
    }
    case REMOVE: {
        if (_messenger->getStringCount() <= 0) return 0;
        const char *layerName = _messenger->getString(0);
        int i;
        for (i = 0; i < _layerSwt->getChildCount(); i++) {
            if (strcmp(_layerSwt->getChild(i)->getName(), layerName) == 0) {
                _layerSwt->removeChild(i);
                break;
            }
        }
        break;
    }
    case GETNAMELIST: {
        int i;
        for (i = 0; i < _layerSwt->getChildCount(); i++)
            _messenger->appendString(_layerSwt->getChild(i)->getName());
        break;
    }
    case GETLAYERNODE: {
        if (_messenger->getStringCount() <= 0) return 0;
        const char *layerName = _messenger->getString(0);
        int found = -1;
        int i;
        for (i = 0; i < _layerSwt->getChildCount(); i++) {
            if (strcmp(_layerSwt->getChild(i)->getName(), layerName) == 0) { found = i; break; }
        }
        if (found != -1) {
            _messenger->clearObjects();
            _messenger->appendObject(_layerSwt->getChild(found));
            _messenger->appendBool(1);
        }
        break;
    }
    case INFO:
    default:
        break;
    }
    return 1;
}
}
}
