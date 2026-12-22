namespace Gap {
namespace Gfx {

/* The constants a shader can name: these, 40 vectors and 7 matrices (g_gfxShaderConstantNames), then the custom states'
 * fields. */
enum {
    SHADER_CONSTANT_COUNT = 47
};

/* The metaclass of the field a constant's value is kept in, 0 for a number without one. */
igMetaObject *igVisualContext::getShaderConstantMeta(unsigned int constant)
{
    if (constant < SHADER_CONSTANT_COUNT) {
        switch (constant) {
        /* the 40 vectors */
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
        case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19:
        case 20: case 21: case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29:
        case 30: case 31: case 32: case 33: case 34: case 35: case 36: case 37: case 38: case 39:
            return igVec4fMetaField::getClassMeta();
        /* the 7 matrices */
        case 40: case 41: case 42: case 43: case 44: case 45: case 46:
            return igMatrix44fMetaField::getClassMeta();
        default:
            return 0;
        }
    }
    igCustomStateFieldList *list = _customFields;
    if ((int)constant < list->getCount() + SHADER_CONSTANT_COUNT) {
        int index = constant - SHADER_CONSTANT_COUNT;
        igSmartPointer<igCustomStateField> field(list->get(index));
        if (field == 0) {
            return 0;
        }
        return field->_stateField->getMeta();
    }
    return 0;
}
}
}

static inline char &charAt(igStringObj *string, int index) {
    return string->_buffer[index];
}

namespace Gap {
namespace Gfx {

/* The name as the lists of custom states hold it: lower case, without underscores. */
static igStringRef normalizeStateName(const char *name) {
    igSmartPointer<igStringObj> text = igStringObj::_instantiateRefFromPool(igGetMemoryPool(kIGMemoryPoolHandleString));
    text->set(name);
    text->toLower();
    for (int i = text->_length - 1; i >= 0; i--) {
        if (charAt(text, i) == '_') {
            text->removeSub(i, 1);
        }
    }
    return igStringRef(text->getBuffer());
}

static inline void appendText(igStringObj *string, const char *text)
{
    unsigned int at = string->_length;
    string->insertBefore((char *)text, at, strlen(text));
}

/* Registers a custom state collection named `name` holding `count` state objects, then one custom
 * state field per vector or matrix field of the first object's class, named "<state>.<field>".
 * Both records go into the first free slot of their list, or are appended. Returns the
 * collection's handle. */
int igVisualContext::createCustomStateCollection(igCustomState **states, unsigned int count, const char *name)
{
    igStringRef stateName = normalizeStateName(name);
    igSmartPointer<igCustomStateCollection> collection = igCustomStateCollection::_instantiateRefFromPool(getMemoryPool());
    unsigned int i;
    collection->setName(stateName);
    const char *text = stateName;
    /* the light constants' collections carry flag 1 */
    if (strstr(text, "light.") == text) {
        collection->_flags = 1;
    }
    for (i = 0; i < count; i++) {
        collection->append(states[i]);
    }
    int handle = _customStates->find(0, 0);
    if (handle < 0) {
        handle = _customStates->getCount();
        _customStates->append(collection.p);
    } else {
        _customStates->set(handle, collection.p);
    }
    for (i = 0; (int)i < states[0]->getMeta()->getMetaFieldCount(); i++) {
        igMetaField *field = states[0]->getMeta()->getIndexedMetaField(i);
        if (igVec4fMetaField::getClassMeta() == field->getMeta() ||
            igMatrix44fMetaField::getClassMeta() == field->getMeta()) {
            igSmartPointer<igCustomStateField> stateField = igCustomStateField::_instantiateRefFromPool(getMemoryPool());
            stateField->_stateCollectionHandle = handle;
            stateField->_stateField = field;
            igSmartPointer<igStringObj> fullName = igStringObj::_instantiateRefFromPool(getMemoryPool());
            fullName->set(stateName.p);
            char dot = '.';
            fullName->insertBefore(&dot, fullName->_length, 1);
            {
                igStringRef fieldName = normalizeStateName(field->_fieldName.p);
                appendText(fullName, fieldName);
            }
            stateField->setName(fullName->getBuffer());
            int slot = _customFields->find(0, 0);
            if (slot < 0) {
                _customFields->append(stateField.p);
            } else {
                _customFields->set(slot, stateField.p);
            }
        }
    }
    return handle;
}

igCustomState *igVisualContext::getCustomState(int collection, unsigned int index)
{
    if (collection >= _customStates->getCount() || _customStates->get(collection) == 0) {
        return 0;
    }
    if (index >= (unsigned int)_customStates->get(collection)->getCount() || _customStates->get(collection)->get(index) == 0) {
        return 0;
    }
    return _customStates->get(collection)->get(index);
}

igResult igVisualContext::deleteCustomStateCollection(int collection)
{
    if (collection >= _customStates->getCount() || _customStates->get(collection) == 0) {
        return g_resultFailure;
    }
    for (int i = 0; i < _customFields->getCount(); i++) {
        igCustomStateField *field = _customFields->get(i);
        if (field && collection == field->_stateCollectionHandle) {
            _customFields->set(i, 0);
        }
    }
    _customStates->set(collection, 0);
    return g_resultSuccess;
}

void igVisualContext::clearCustomStates()
{
    _customFields->removeAll();
    _customStates->removeAll();
}

int igVisualContext::findCustomStateCollection(const char *name)
{
    igStringRef interned = normalizeStateName(name);
    int i = 0;
    if (_customStates->getCount() > 0) {
        for (; i < _customStates->getCount(); i++) {
            igSmartPointer<igCustomStateCollection> collection(_customStates->get(i));
            if (collection == 0) {
                continue;
            }
            if (collection->_name.p == interned.p) {
                return i;
            }
        }
    }
    return -1;
}
}
}

static inline const char *nameOf(const igCustomStateField *field) {
    return field->_name.p ? field->_name.p : emptyString;
}

static NamedValue g_gfxShaderConstantNames[] = {
    { "constant.zero", 0 },
    { "constant.blendhelper", 1 },
    { "material.ambient", 2 },
    { "material.diffuse", 3 },
    { "material.specular", 4 },
    { "material.emission", 5 },
    { "material.shininess", 6 },
    { "light.point.ambient", 7 },
    { "light.point.diffuse", 8 },
    { "light.point.specular", 9 },
    { "light.point.ambientmaterial", 10 },
    { "light.point.diffusematerial", 11 },
    { "light.point.specularmaterial", 12 },
    { "light.point.position", 13 },
    { "light.point.attenuation", 14 },
    { "light.directional.ambient", 15 },
    { "light.directional.diffuse", 16 },
    { "light.directional.specular", 17 },
    { "light.directional.direction", 18 },
    { "light.directional.half", 19 },
    { "light.directional.ambientmaterial", 20 },
    { "light.directional.diffusematerial", 21 },
    { "light.directional.specularmaterial", 22 },
    { "light.spot.ambient", 23 },
    { "light.spot.diffuse", 24 },
    { "light.spot.specular", 25 },
    { "light.spot.position", 26 },
    { "light.spot.direction", 27 },
    { "light.spot.attenuation", 28 },
    { "light.spot.ambientmaterial", 29 },
    { "light.spot.diffusematerial", 30 },
    { "light.spot.specularmaterial", 31 },
    { "lightmodel.sceneambient", 32 },
    { "lightmodel.sceneambientmaterial", 33 },
    { "lightmodel.lightingambient", 34 },
    { "lightmodel.lightingambientnonspot", 35 },
    { "fog.color", 36 },
    { "fog.parameters", 37 },
    { "point.size", 38 },
    { "point.attenuation", 39 },
    { "matrix.model", 40 },
    { "matrix.view", 41 },
    { "matrix.modelview", 42 },
    { "matrix.projection", 43 },
    { "matrix.mvp", 44 },
    { "matrix.texture", 45 },
    { "matrix.blending", 46 },
};

namespace Gap {
namespace Gfx {

int igVisualContext::getShaderConstantIndex(const char *name)
{
    igStringRef interned = normalizeStateName(name);
    int i = 0;
    if (_customFields->getCount() > 0) {
        for (i = 0; i < _customFields->getCount(); i++) {
            igSmartPointer<igCustomStateField> field(_customFields->get(i));
            if (field.p && nameOf(field.p) == interned.p) {
                return i + SHADER_CONSTANT_COUNT;
            }
        }
    }
    for (i = 0; i < SHADER_CONSTANT_COUNT; i++) {
        if (strcmp(g_gfxShaderConstantNames[i].name, interned.p) == 0) {
            return g_gfxShaderConstantNames[i].value;
        }
    }
    return -1;
}

int igVisualContext::createVertexShader(const void *function, unsigned int length, igSmartPointer<igVertexDataList> inputs, void *constants)
{
    return -1;
}

int igVisualContext::createPixelShader(const void *function, unsigned int length, igSmartPointer<igObject> samplers, void *constants)
{
    return -1;
}

int igVisualContext::getShaderConstantCollection(int constant)
{
    if (constant >= SHADER_CONSTANT_COUNT) {
        return ((igCustomStateField **)_customFields->_data)[constant - SHADER_CONSTANT_COUNT]->_stateCollectionHandle;
    }
    return -1;
}
}
}
