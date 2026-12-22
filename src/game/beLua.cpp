#include "dw4/game/beLOA.h"
#include "dw4/game/beLua.h"
#include "dw4/game/beLuaInfo.h"
#include "dw4/game/beSystem.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/scenegraph/igTraversal.h"
#include "dw4/scenegraph/igCommonTraversal.h"
#include "dw4/game/beTime.h"
#include <stdio.h>
#include <string.h>

#pragma push
#pragma readonly_strings on

namespace Gap {
namespace Bec {

/* The attribute of the class in effect. */
static inline igAttr *currentAttr(const igCommonTraversal *traversal, const igMetaObject *meta) {
    return traversal->_attrStack->getTopOrDefault(meta);
}

static inline igAttrList *overrideAttrs(beLOA *node) { return *(igAttrList **)&node->_overrideAttrList; }

Gap::Sg::IG_TRAVERSAL_RETURN beLOA::traversalFunction(igTraversal *traversal, igObject *node) {
    return ((beLOA *)node)->traverse((igCommonTraversal *)traversal);
}

/* Fades the subtree by camera distance. Status 0 (opaque) / 2 (faded): the model-view
 * translation's squared length against _range starts a fade out (1) / in (3). Fading moves the
 * alpha _color[3] by _addAlpha per 1/60 s of traversal time towards _maxAlpha (out) or 1 (in).
 * At alpha 1 the override attributes are dropped; otherwise the blend state, blend function and
 * colour attributes are pushed around the children with the colour set to _color. */
Gap::Sg::IG_TRAVERSAL_RETURN beLOA::traverse(igCommonTraversal *traversal)
{
    igAttrStackManager *manager = traversal->_attrStack;
    long long now = traversal->_timeStack->get(0);
    float *alpha;
    float frames;
    switch (_status) {
    case 0:
    case 2: {
        igVec3f position;
        igModelViewMatrixAttr *modelView = (igModelViewMatrixAttr *)currentAttr(traversal, igModelViewMatrixAttr::getClassMeta());
        modelView->_m.getTranslation(position);
        if (position[0] * position[0] + position[1] * position[1] + position[2] * position[2] < _range) {
            if (_status == 0) {
                _status = 1;
            }
        } else if (_status == 2) {
            _status = 3;
        }
        break;
    }
    case 1:
        if (_color[3] > _maxAlpha) {
            alpha = &_color.vec[3];
            frames = (float)(now - _oldTime) / NANOSECONDS_PER_FRAME;
            *alpha -= frames * _addAlpha;
            if (*alpha < _maxAlpha) {
                *alpha = _maxAlpha;
                _status = 2;
            }
        }
        break;
    case 3:
        alpha = &_color[3];
        if (*alpha < 1.0f) {
            frames = (float)(now - _oldTime) / NANOSECONDS_PER_FRAME;
            if ((*alpha += frames * _addAlpha) > 1.0f) {
                *alpha = 1.0f;
                _status = 0;
            }
        }
        break;
    }
    if (_color[3] == 1.0f) {
        while (_overrideAttrList->getCount() != 0) {
            overrideAttrs(this)->remove(0);
        }
    } else {
        if (_overrideAttrList->getCount() == 0) {
            _overrideAttrList->append(_blendStateAttr);
            _overrideAttrList->append(_blendFunctionAttr);
            _overrideAttrList->append(_colorAttr);
        }
        _colorAttr->set(_color);
    }
    _oldTime = now;
    for (int i = 0; i < _overrideAttrList->getCount(); i++) {
        manager->pushOverride(overrideAttrs(this)->get(i));
    }
    const Gap::Sg::IG_TRAVERSAL_RETURN result = Gap::Sg::igTraverseGroup(traversal, this);
    for (int i = _overrideAttrList->getCount() - 1; i >= 0; i--) {
        manager->popOverride(overrideAttrs(this)->get(i));
    }
    if (result == Gap::Sg::IG_TRAVERSAL_STOP) {
        return Gap::Sg::IG_TRAVERSAL_STOP;
    }
    return Gap::Sg::IG_TRAVERSAL_CONTINUE;
}

void beLOA::userRegister() {
    igMetaObject *meta = getClassTypeSafe();
    igTraversal::_setFunction(igCommonTraversal::_getTraversalFunctions(), meta, traversalFunction);
}

/* Runs the loaded chunk called `name`, looked for in every beLuaInfo's data, or else the file of that name
 * in `directory` ("<stage>/lua" when none is given). */
int beLua::runNamedChunk(const char *name, const char *directory)
{
    igStringRef path;
    char stageDirectory[256];
    char fileName[256];
    int result = -1;

    if (directory == 0) {
        sprintf(stageDirectory, "%s/lua", _system->_stageName.p);
        path = stageDirectory;
    } else {
        path = directory;
    }
    int count = _infoList->_count;
    for (int i = 0; i < count; i++) {
        beLuaInfo *info = (beLuaInfo *)_infoList->get(i);
        int dataCount = info->_dataList_->getCount();
        for (int j = 0; j < dataCount; j++) {
            beLuaData *data = info->_dataList_->get(j);
            if (data->getName() != 0 && strcmp(data->getName(), name) == 0) {
                beLuaDataObject *object = data->_dataObject;
                result = _luaState->runBuffer(object->_data, object->_dataSize, name);
                break;
            }
        }
    }
    if (result == -1) {
        sprintf(fileName, "%s/%s", path.p, name);
        result = _luaState->runFile(fileName);
    }
    return result;
}

void beLua::resetLuaState() {
    igMemoryPool *pool = getMemoryPool();
    pool = g_useOwnerAllocator ? pool : igGetMemoryPool(kIGMemoryPoolHandleUser1);
    _luaState = beLuaState::_instantiateRefFromPool(pool);
}

void beLua::registerToInsight()
{
    _insight->schedule(this);
}

void beLua::unRegisterFromInsight()
{
    _insight->unschedule(this);
}

void beLua::begin() {
    _system = (beSystem *)_insight->getManagerByType(beSystem::getClassMeta());
    _luaState = 0;
}

void beLua::end()
{
}

bool beLua::appendInfo(igInfo *info) {
    if (info->isOfType(beLuaInfo::getClassMeta())) {
        _infoList->append((beBaseInfo *)info);
        return true;
    }
    return false;
}

void beLua::removeAllInfos() {
    _infoList->removeAll();
    _luaState = 0;
}

void beLua::update()
{
}
}
}

#pragma pop
