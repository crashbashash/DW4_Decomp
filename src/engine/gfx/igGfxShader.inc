namespace Gap {
namespace Gfx {

/* The metaclass of the field a constant's value is kept in, 0 for a number without one. The constants a shader can name are the
 * ones of IG_GFX_STATE, then the custom states' fields. */
igMetaObject *igVisualContext::getShaderConstantMeta(unsigned int constant)
{
    if (constant < IG_GFX_STATE_COUNT) {
        switch (constant) {
        case IG_GFX_STATE_CONSTANT_ZERO: case IG_GFX_STATE_CONSTANT_BLENDHELPER: case IG_GFX_STATE_MATERIAL_AMBIENT:
        case IG_GFX_STATE_MATERIAL_DIFFUSE: case IG_GFX_STATE_MATERIAL_SPECULAR: case IG_GFX_STATE_MATERIAL_EMISSION:
        case IG_GFX_STATE_MATERIAL_SHININESS: case IG_GFX_STATE_LIGHT_POINT_AMBIENT: case IG_GFX_STATE_LIGHT_POINT_DIFFUSE:
        case IG_GFX_STATE_LIGHT_POINT_SPECULAR: case IG_GFX_STATE_LIGHT_POINT_AMBIENTMATERIAL:
        case IG_GFX_STATE_LIGHT_POINT_DIFFUSEMATERIAL: case IG_GFX_STATE_LIGHT_POINT_SPECULARMATERIAL:
        case IG_GFX_STATE_LIGHT_POINT_POSITION: case IG_GFX_STATE_LIGHT_POINT_ATTENUATION:
        case IG_GFX_STATE_LIGHT_DIRECTIONAL_AMBIENT: case IG_GFX_STATE_LIGHT_DIRECTIONAL_DIFFUSE:
        case IG_GFX_STATE_LIGHT_DIRECTIONAL_SPECULAR: case IG_GFX_STATE_LIGHT_DIRECTIONAL_DIRECTION:
        case IG_GFX_STATE_LIGHT_DIRECTIONAL_HALF: case IG_GFX_STATE_LIGHT_DIRECTIONAL_AMBIENTMATERIAL:
        case IG_GFX_STATE_LIGHT_DIRECTIONAL_DIFFUSEMATERIAL: case IG_GFX_STATE_LIGHT_DIRECTIONAL_SPECULARMATERIAL:
        case IG_GFX_STATE_LIGHT_SPOT_AMBIENT: case IG_GFX_STATE_LIGHT_SPOT_DIFFUSE: case IG_GFX_STATE_LIGHT_SPOT_SPECULAR:
        case IG_GFX_STATE_LIGHT_SPOT_POSITION: case IG_GFX_STATE_LIGHT_SPOT_DIRECTION: case IG_GFX_STATE_LIGHT_SPOT_ATTENUATION:
        case IG_GFX_STATE_LIGHT_SPOT_AMBIENTMATERIAL: case IG_GFX_STATE_LIGHT_SPOT_DIFFUSEMATERIAL:
        case IG_GFX_STATE_LIGHT_SPOT_SPECULARMATERIAL: case IG_GFX_STATE_LIGHTMODEL_SCENEAMBIENT:
        case IG_GFX_STATE_LIGHTMODEL_SCENEAMBIENTMATERIAL: case IG_GFX_STATE_LIGHTMODEL_LIGHTINGAMBIENT:
        case IG_GFX_STATE_LIGHTMODEL_LIGHTINGAMBIENT_NONSPOT: case IG_GFX_STATE_FOG_COLOR: case IG_GFX_STATE_FOG_PARAMETERS:
        case IG_GFX_STATE_POINT_SIZE: case IG_GFX_STATE_POINT_ATTENUATION:
            return igVec4fMetaField::getClassMeta();
        case IG_GFX_STATE_MATRIX_MODEL: case IG_GFX_STATE_MATRIX_VIEW: case IG_GFX_STATE_MATRIX_MODELVIEW:
        case IG_GFX_STATE_MATRIX_PROJECTION: case IG_GFX_STATE_MATRIX_MVP: case IG_GFX_STATE_MATRIX_TEXTURE:
        case IG_GFX_STATE_MATRIX_BLENDING:
            return igMatrix44fMetaField::getClassMeta();
        default:
            return 0;
        }
    }
    igCustomStateFieldList *list = _customFields;
    if ((int)constant < list->getCount() + IG_GFX_STATE_COUNT) {
        int index = constant - IG_GFX_STATE_COUNT;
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
int igVisualContext::createCustomStateCollection(igObject **states, unsigned int count, const char *name)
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
        collection->append((igCustomState *)states[i]);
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
    { "constant.zero", IG_GFX_STATE_CONSTANT_ZERO },
    { "constant.blendhelper", IG_GFX_STATE_CONSTANT_BLENDHELPER },
    { "material.ambient", IG_GFX_STATE_MATERIAL_AMBIENT },
    { "material.diffuse", IG_GFX_STATE_MATERIAL_DIFFUSE },
    { "material.specular", IG_GFX_STATE_MATERIAL_SPECULAR },
    { "material.emission", IG_GFX_STATE_MATERIAL_EMISSION },
    { "material.shininess", IG_GFX_STATE_MATERIAL_SHININESS },
    { "light.point.ambient", IG_GFX_STATE_LIGHT_POINT_AMBIENT },
    { "light.point.diffuse", IG_GFX_STATE_LIGHT_POINT_DIFFUSE },
    { "light.point.specular", IG_GFX_STATE_LIGHT_POINT_SPECULAR },
    { "light.point.ambientmaterial", IG_GFX_STATE_LIGHT_POINT_AMBIENTMATERIAL },
    { "light.point.diffusematerial", IG_GFX_STATE_LIGHT_POINT_DIFFUSEMATERIAL },
    { "light.point.specularmaterial", IG_GFX_STATE_LIGHT_POINT_SPECULARMATERIAL },
    { "light.point.position", IG_GFX_STATE_LIGHT_POINT_POSITION },
    { "light.point.attenuation", IG_GFX_STATE_LIGHT_POINT_ATTENUATION },
    { "light.directional.ambient", IG_GFX_STATE_LIGHT_DIRECTIONAL_AMBIENT },
    { "light.directional.diffuse", IG_GFX_STATE_LIGHT_DIRECTIONAL_DIFFUSE },
    { "light.directional.specular", IG_GFX_STATE_LIGHT_DIRECTIONAL_SPECULAR },
    { "light.directional.direction", IG_GFX_STATE_LIGHT_DIRECTIONAL_DIRECTION },
    { "light.directional.half", IG_GFX_STATE_LIGHT_DIRECTIONAL_HALF },
    { "light.directional.ambientmaterial", IG_GFX_STATE_LIGHT_DIRECTIONAL_AMBIENTMATERIAL },
    { "light.directional.diffusematerial", IG_GFX_STATE_LIGHT_DIRECTIONAL_DIFFUSEMATERIAL },
    { "light.directional.specularmaterial", IG_GFX_STATE_LIGHT_DIRECTIONAL_SPECULARMATERIAL },
    { "light.spot.ambient", IG_GFX_STATE_LIGHT_SPOT_AMBIENT },
    { "light.spot.diffuse", IG_GFX_STATE_LIGHT_SPOT_DIFFUSE },
    { "light.spot.specular", IG_GFX_STATE_LIGHT_SPOT_SPECULAR },
    { "light.spot.position", IG_GFX_STATE_LIGHT_SPOT_POSITION },
    { "light.spot.direction", IG_GFX_STATE_LIGHT_SPOT_DIRECTION },
    { "light.spot.attenuation", IG_GFX_STATE_LIGHT_SPOT_ATTENUATION },
    { "light.spot.ambientmaterial", IG_GFX_STATE_LIGHT_SPOT_AMBIENTMATERIAL },
    { "light.spot.diffusematerial", IG_GFX_STATE_LIGHT_SPOT_DIFFUSEMATERIAL },
    { "light.spot.specularmaterial", IG_GFX_STATE_LIGHT_SPOT_SPECULARMATERIAL },
    { "lightmodel.sceneambient", IG_GFX_STATE_LIGHTMODEL_SCENEAMBIENT },
    { "lightmodel.sceneambientmaterial", IG_GFX_STATE_LIGHTMODEL_SCENEAMBIENTMATERIAL },
    { "lightmodel.lightingambient", IG_GFX_STATE_LIGHTMODEL_LIGHTINGAMBIENT },
    { "lightmodel.lightingambientnonspot", IG_GFX_STATE_LIGHTMODEL_LIGHTINGAMBIENT_NONSPOT },
    { "fog.color", IG_GFX_STATE_FOG_COLOR },
    { "fog.parameters", IG_GFX_STATE_FOG_PARAMETERS },
    { "point.size", IG_GFX_STATE_POINT_SIZE },
    { "point.attenuation", IG_GFX_STATE_POINT_ATTENUATION },
    { "matrix.model", IG_GFX_STATE_MATRIX_MODEL },
    { "matrix.view", IG_GFX_STATE_MATRIX_VIEW },
    { "matrix.modelview", IG_GFX_STATE_MATRIX_MODELVIEW },
    { "matrix.projection", IG_GFX_STATE_MATRIX_PROJECTION },
    { "matrix.mvp", IG_GFX_STATE_MATRIX_MVP },
    { "matrix.texture", IG_GFX_STATE_MATRIX_TEXTURE },
    { "matrix.blending", IG_GFX_STATE_MATRIX_BLENDING },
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
                return i + IG_GFX_STATE_COUNT;
            }
        }
    }
    for (i = 0; i < IG_GFX_STATE_COUNT; i++) {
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
    if (constant >= IG_GFX_STATE_COUNT) {
        return ((igCustomStateField **)_customFields->_data)[constant - IG_GFX_STATE_COUNT]->_stateCollectionHandle;
    }
    return -1;
}
}
}
