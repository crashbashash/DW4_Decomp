/* igGenericCapabilityManager vtable slot 23: always answers 1. The
 * igVisualContextCapabilityManager override forwards the same slot to its igVisualContext, so this
 * is a yes/no capability query where the generic manager says "yes". The receiver is not read. */
int Gap__Gfx__igGenericCapabilityManager__vfunc_23(void) {
    return 1;
}

namespace Gap {
namespace Gfx {

igMetaObject *igVisualContext::getShaderConstantMeta(unsigned int constant)
{
    FieldTypeList *list;

    if (constant < 47) {
        switch (constant) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
        case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19:
        case 20: case 21: case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29:
        case 30: case 31: case 32: case 33: case 34: case 35: case 36: case 37: case 38: case 39:
            return Gap::Math::igVec4fMetaField::getClassMeta();
        case 40: case 41: case 42: case 43: case 44: case 45: case 46:
            return Gap::Math::igMatrix44fMetaField::getClassMeta();
        default:
            return 0;
        }
    }
    list = (FieldTypeList *)_customFields.p;
    if ((int)constant < list->_count + 47) {
        int index = constant - 47;
        igSmartPointer<FieldTypeEntry> entry(list->_data[index], kRetainReference);
        if (entry == 0) {
            return 0;
        }
        return (igMetaObject *)entry->source->getMetaObject();
    }
    return 0;
}
}
}

int FUN_00155490(void) {
    return (int)Gap::Core::igMetaField::getClassMeta();
}

/* The characters of `string`, never null. */
static inline const char *textOf(const igStringObj *string) {
    const char *text = (const char *)string->_buffer;
    if (text == 0) {
        text = g_stringObjEmptyText;
    }
    return text;
}

static inline char &charAt(igStringObj *string, int index) {
    return ((char *)string->_buffer)[index];
}

igStringRef FUN_001554a0(const char *name) {
    igSmartPointer<igStringObj> text((igStringObj *)igStringObj_Create((int)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleString)));
    igStringObj_Set(text, (char *)name);
    igStringObj_ToLower(text);
    for (int i = text->_length - 1; i >= 0; i--) {
        if (charAt(text, i) == '_') {
            igStringObj_Erase(text, i, 1);
        }
    }
    return igStringRef(textOf(text));
}

namespace Gap {
namespace Gfx {

static inline void appendText(igStringObj *string, const char *text)
{
    unsigned int at = string->_length;
    igStringObj_Insert(string, (char *)text, at, strlen(text));
}

typedef Gap::Core::igTObjectList<igCustomStateCollectionView> CollectionList;
typedef Gap::Core::igTObjectList<igCustomStateFieldView> FieldList;

static inline igSmartPointer<CollectionList> &customStates(igVisualContext *context)
{
    return (igSmartPointer<CollectionList> &)context->_customStates;
}

static inline igSmartPointer<FieldList> &customFields(igVisualContext *context)
{
    return (igSmartPointer<FieldList> &)context->_customFields;
}

/* Registers a custom state collection named `name` holding `count` state objects, then one custom
 * state field per vector or matrix field of the first object's class, named "<state>.<field>".
 * Both records go into the first free slot of their list, or are appended. Returns the
 * collection's handle. */
int igVisualContext::createCustomStateCollection(igCustomState **states, unsigned int count, const char *name)
{
    igStringRef stateName = FUN_001554a0(name);
    igSmartPointer<igCustomStateCollectionView> collection(igCustomStateCollection_Create((int)getMemoryPool()));
    unsigned int i;
    int handle;
    collection->setName(stateName);
    const char *text = stateName;
    /* the light constants' collections carry flag 1 */
    if (strstr(text, "light.") == text) {
        collection->_flags = 1;
    }
    for (i = 0; i < count; i++) {
        collection->append((Gap::Core::igObject *)states[i]);
    }
    handle = customStates(this)->find(0, 0);
    if (handle < 0) {
        handle = customStates(this)->getCount();
        customStates(this)->append(collection.p);
    } else {
        customStates(this)->set(handle, collection.p);
    }
    for (i = 0; (int)i < igMetaObject_GetFieldCount(((Gap::Core::igObject *)states[0])->getMeta()); i++) {
        Gap::Core::igMetaField *field = (Gap::Core::igMetaField *)igMetaObject_GetFieldAt(((Gap::Core::igObject *)states[0])->getMeta(), i);
        if (Gap::Math::igVec4fMetaField::getClassMeta() == field->getMeta() ||
            Gap::Math::igMatrix44fMetaField::getClassMeta() == field->getMeta()) {
            igSmartPointer<igCustomStateFieldView> stateField(igCustomStateField_Create((int)getMemoryPool()));
            stateField->_stateCollectionHandle = handle;
            stateField->_stateField = field;
            igSmartPointer<igStringObj> fullName((igStringObj *)igStringObj_Create((int)getMemoryPool()));
            igStringObj_Set(fullName, stateName.p);
            char dot = '.';
            igStringObj_Insert(fullName, &dot, fullName->_length, 1);
            {
                igStringRef fieldName = FUN_001554a0(field->_fieldName.p);
                appendText(fullName, fieldName);
            }
            stateField->setName(textOf(fullName));
            int slot = customFields(this)->find(0, 0);
            if (slot < 0) {
                customFields(this)->append(stateField.p);
            } else {
                customFields(this)->set(slot, stateField.p);
            }
        }
    }
    return handle;
}
}
}

void *igObject_GetMetaObject_Virtual(void){return Gap::Core::igObject::getClassMeta();}

namespace Gap {
namespace Gfx {

/* The collection list and each collection are object lists (in the kit, igTObjectList instances of
 * igCustomStateCollection and igCustomState); their flat structs are read through igObjectList. */
igCustomState *igVisualContext::getCustomState(int collection, unsigned int index)
{
    if (collection >= ((Gap::Core::igObjectList *)_customStates.p)->getCount()
        || ((Gap::Core::igObjectList *)_customStates.p)->get(collection) == 0) {
        return 0;
    }
    if (index >= (unsigned int)((Gap::Core::igObjectList *)((Gap::Core::igObjectList *)_customStates.p)->get(collection))->getCount()
        || ((Gap::Core::igObjectList *)((Gap::Core::igObjectList *)_customStates.p)->get(collection))->get(index) == 0) {
        return 0;
    }
    return (igCustomState *)((Gap::Core::igObjectList *)((Gap::Core::igObjectList *)_customStates.p)->get(collection))->get(index);
}

igResult igVisualContext::deleteCustomStateCollection(int collection)
{
    int i;
    List *states = (List *)_customStates.p;
    if (collection >= states->count || states->data[collection] == 0) {
        return g_resultFailure;
    }
    for (i = 0; i < ((List *)_customFields.p)->count; i++) {
        List *fields = (List *)_customFields.p;
        Obj_155c00 *field = fields->data[i];
        if (field && collection == field->id) {
            REL(field);
            if (fields->count && i >= 0 && i < fields->count) fields->data[i] = 0;
        }
    }
    {
        List *list = (List *)_customStates.p;
        Obj_155c00 *state = list->data[collection];
        REL(state);
        if (list->count && collection >= 0 && collection < list->count) list->data[collection] = 0;
    }
    return g_resultSuccess;
}

void igVisualContext::clearCustomStates()
{
    Ls *list;
    int count;
    int i;
    int zeroCount;
    int j;
    Rc *o;

    list = (Ls *)_customFields.p;
    count = list->cnt;
    for (i = 0; i < count; i++) {
        o = list->data[i];
        if (o != 0) {
            o->refs = o->refs - 1;
            if (((unsigned long long)(long long)o->refs & 0x7fffffULL) == 0) {
                igObject_Destroy((::igObject *)o);
            }
        }
    }
    zeroCount = list->cnt;
    for (j = 0; j < zeroCount; j++) {
        list->data[j] = 0;
    }
    list->cnt = 0;
    list = (Ls *)_customStates.p;
    count = list->cnt;
    for (i = 0; i < count; i++) {
        o = list->data[i];
        if (o != 0) {
            o->refs = o->refs - 1;
            if (((unsigned long long)(long long)o->refs & 0x7fffffULL) == 0) {
                igObject_Destroy((::igObject *)o);
            }
        }
    }
    zeroCount = list->cnt;
    for (j = 0; j < zeroCount; j++) {
        list->data[j] = 0;
    }
    list->cnt = 0;
}

int igVisualContext::findCustomStateCollection(const char *name)
{
    igStringRef interned = FUN_001554a0(name);
    int i = 0;
    if (((EntryList *)_customStates.p)->count > 0) {
        for (; i < ((EntryList *)_customStates.p)->count; i++) {
            igSmartPointer<Entry> entry(((EntryList *)_customStates.p)->data[i], kRetainReference);
            if (entry.p == 0) {
                continue;
            }
            if (entry.p->name == interned.p) {
                return i;
            }
        }
    }
    return -1;
}
}
}

static inline const char *nameOf(const KeyedEntry *entry) {
    return entry->name ? entry->name : emptyString;
}

static NamedValue g_gfxShaderConstantNames[47] = {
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
    igStringRef interned = FUN_001554a0(name);
    int i = 0;
    if (((KeyedEntryList *)_customFields.p)->count > 0) {
        for (i = 0; i < ((KeyedEntryList *)_customFields.p)->count; i++) {
            igSmartPointer<KeyedEntry> entry(((KeyedEntryList *)_customFields.p)->data[i], kRetainReference);
            if (entry.p && nameOf(entry.p) == interned.p) {
                return i + 47;
            }
        }
    }
    for (i = 0; i < 47; i++) {
        if (strcmp(g_gfxShaderConstantNames[i].name, interned.p) == 0) {
            return g_gfxShaderConstantNames[i].value;
        }
    }
    return -1;
}

int igVisualContext::vfunc_262()
{
    return -1;
}

int igVisualContext::vfunc_263()
{
    return -1;
}

int igVisualContext::getShaderConstantCollection(int constant)
{
    if (constant >= 47) {
        return ((igCustomStateField **)_customFields->_data)[constant - 47]->_stateCollectionHandle;
    }
    return -1;
}

void igImage::userRegister()
{
    g_globalContext->addAlignmentPair("ImageData", 0x10);
    ((igMemoryRefMetaField *)k_pImage)->setAlignmentType("ImageData");
}

void igImage::setName(igStringRef name)
{
    _pNameString = name;
}

void igImage::copy(const igImage *src, bool copyImage)
{
    if (src == this) {
        if (!_localImage && copyImage && _pImage != 0) {
            void *pixels = poolOf(this, kIGMemoryPoolHandleImage)->AllocateAligned(_imageSize, 0x80);
            memcpy(pixels, _pImage, _imageSize);
            _localImage = true;
            _pImage = (unsigned char *)pixels;
        }
        return;
    }
    _px = src->_px;
    _py = src->_py;
    _pz = src->_pz;
    _ps = src->_ps;
    _order = src->_order;
    _pfmt = src->_pfmt;
    _compressed = src->_compressed;
    setName(src->getName());
    _imageSize = src->_imageSize;
    _bytesPerRow = src->_bytesPerRow;
    _bitsInt = src->_bitsInt;
    _bitsRed = src->_bitsRed;
    _bitsGrn = src->_bitsGrn;
    _bitsBlu = src->_bitsBlu;
    _bitsAlpha = src->_bitsAlpha;
    _bitsIdx = src->_bitsIdx;
    _bitsDepth = src->_bitsDepth;
    if (_pImage != 0 && _localImage) {
        Memory_FreeBuffer(_pImage);
    }
    _pImage = 0;
    if (_pClut != 0) {
        igObject::release(_pClut.p);
        _pClut.p = 0;
    }
    if (copyImage) {
        if (src->_pImage != 0) {
            _pImage = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->AllocateAligned(_imageSize, 0x80);
            _localImage = true;
            memcpy(_pImage, src->_pImage, _imageSize);
        }
        if (src->_pClut != 0) {
            igMemoryPoolView *pool = getMemoryPool();
            igObject::release(_pClut.p);
            _pClut.p = igClut::_instantiateFromPool(pool);
            _pClut->copy(src->_pClut, true);
        }
    }
}

void igImage::copySubImage(const igImage *src, int offX, int offY, int width, int height)
{
    igSmartPointer<igImage> converted(0);
    igSmartPointer<igImageConvert> spare(igImageConvert::_instantiateFromPool(getMemoryPool()));
    int imageSize;
    int bytesPerRow;
    unsigned int components;
    const igImage *source;
    char *dstRow;
    const char *srcRow;
    int row;

    if (src->getTotalBitsPerPixel() & 7) {
        igMemoryPoolView *pool = getMemoryPool();
        igObject::release(converted.p);
        converted.p = igImage::_instantiateFromPool(pool);
        igImage *created = converted.p;
        if (created->convert(estimateUnpackedFmt2((IG_GFX_TEXTURE_FORMAT)src->_pfmt), src) == false) {
            return;
        }
        copy(converted.p, false);
    } else {
        copy(src, false);
    }
    source = src;
    if (converted.p != 0) {
        source = converted.p;
    }
    _px = width;
    _py = height;
    estimateImageSize((IG_GFX_TEXTURE_FORMAT)_pfmt, _px, _py, imageSize, components, bytesPerRow);
    _imageSize = imageSize;
    _pz = components;
    _bytesPerRow = bytesPerRow;
    _pImage = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->AllocateAligned(_imageSize, 0x80);
    _localImage = true;
    row = 0;
    dstRow = (char *)_pImage;
    srcRow = (const char *)source->_pImage + offY * source->_bytesPerRow + offX * (source->getTotalBitsPerPixel() >> 3);
    while (row < height) {
        memcpy(dstRow, srcRow, _bytesPerRow);
        row++;
        srcRow += source->_bytesPerRow;
        dstRow += _bytesPerRow;
    }
    if (src->_pClut != 0) {
        igMemoryPoolView *pool = getMemoryPool();
        igObject::release(_pClut.p);
        _pClut.p = igClut::_instantiateFromPool(pool);
        _pClut->copy(src->_pClut, true);
    }
    if (src->getTotalBitsPerPixel() & 7) {
        convert((IG_GFX_TEXTURE_FORMAT)src->_pfmt, this);
    }
}
}
}

int FUN_00156ae0(int arg0, int arg1, float fparg0) {
    int var_v0;

    var_v0 = (int)((int) (0.5f + ((float) arg0 * fparg0)));
    if (var_v0 >= arg1) {
        var_v0 = arg1 - 1;
    }
    return var_v0;
}

namespace Gap {
namespace Gfx {

void igImage::setClut(igClut *clut)
{
    _pClut = clut;
}
void igImage::scale(int width, int height, igImage *source)
{
    igSmartPointer<igImageConvert> convert(igImageConvert::_instantiateFromPool(getMemoryPool()));
    if (source == 0) {
        source = this;
    } else {
        copy(source, false);
    }
    int format;
    unsigned char *sourceRow;
    int sourceBytesPerRow;
    int sourceWidth;
    int sourceHeight;
    int pixelSize;
    int order;
    unsigned char *sourcePixels;
    igImageConvert::conversionFn *toPlain;
    igImageConvert::conversionFn *fromPlain;
    int plainSize;
    unsigned int plainComponents;
    int plainRow;
    int scaledRow;
    int scaledSize;
    int newSize;
    int newRow;
    unsigned int newComponents;
    unsigned char *destRow;
    float xScale;
    float yScale;
    unsigned char *pixels;
    int y;
    unsigned char *row;
    int x;
    format = source->_pfmt;
    sourceRow = 0;
    toPlain = 0;
    sourceBytesPerRow = source->_bytesPerRow;
    fromPlain = 0;
    sourceWidth = source->_px;
    sourceHeight = source->_py;
    pixelSize = source->_pz;
    order = source->_order;
    sourcePixels = source->_pImage;
    plainSize = source->_imageSize;
    plainComponents = pixelSize;
    plainRow = sourceBytesPerRow;
    destRow = 0;
    if (isPacked((IG_GFX_TEXTURE_FORMAT)source->_pfmt)) {
        IG_GFX_TEXTURE_FORMAT plainFormat = estimateUnpackedFmt2((IG_GFX_TEXTURE_FORMAT)format);
        estimateImageSize(plainFormat, sourceWidth, sourceHeight, plainSize, plainComponents, plainRow);
        sourceRow = (unsigned char *)poolOf(this, kIGMemoryPoolHandleTemporary)->AllocateAligned(plainRow, 0x80);
        toPlain = convert->getPackConversionFn((IG_GFX_IMAGE_ORDER)order, (IG_GFX_TEXTURE_FORMAT)format, true);
        fromPlain = convert->getPackConversionFn((IG_GFX_IMAGE_ORDER)order, (IG_GFX_TEXTURE_FORMAT)format, false);
        estimateImageSize(plainFormat, width, height, scaledSize, plainComponents, scaledRow);
        destRow = (unsigned char *)poolOf(this, kIGMemoryPoolHandleTemporary)->AllocateAligned(scaledRow, 0x80);
    }
    xScale = (float)(unsigned int)sourceWidth / (float)width;
    yScale = (float)(unsigned int)sourceHeight / (float)height;
    _px = width;
    _py = height;
    estimateImageSize((IG_GFX_TEXTURE_FORMAT)format, _px, _py, newSize, newComponents, newRow);
    _imageSize = newSize;
    _pz = newComponents;
    _bytesPerRow = newRow;
    pixels = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->AllocateAligned(_imageSize, 0x80);
    row = pixels;
    for (y = 0; y < height; y++) {
        int sourceY = FUN_00156ae0(y, sourceHeight, yScale);
        /* Without a conversion the rows are read and written in place, through the same two pointers. */
        if (toPlain != 0) {
            toPlain(sourceRow, sourcePixels + sourceY * sourceBytesPerRow, sourceWidth, 0);
        } else {
            destRow = row;
            sourceRow = sourcePixels + sourceY * sourceBytesPerRow;
        }
        for (x = 0; x < width; x++) {
            int sourceX = FUN_00156ae0(x, sourceWidth, xScale);
            memcpy(destRow + x * pixelSize, sourceRow + sourceX * pixelSize, pixelSize);
        }
        if (fromPlain != 0) {
            fromPlain(row, destRow, width, 0);
        }
        row += _bytesPerRow;
    }
    if (isPacked((IG_GFX_TEXTURE_FORMAT)source->_pfmt)) {
        poolOf(this, kIGMemoryPoolHandleTemporary)->Free(destRow);
        poolOf(this, kIGMemoryPoolHandleTemporary)->Free(sourceRow);
    }
    if (_pImage != 0 && _localImage) {
        Memory_FreeBuffer(_pImage);
    }
    _pImage = pixels;
    _localImage = true;
    if (isIndexed((IG_GFX_TEXTURE_FORMAT)source->_pfmt) && source != this && source->_pClut != 0) {
        igSmartPointer<igClut> clut(igClut::_instantiateFromPool(getMemoryPool()));
        clut->copy(source->_pClut, true);
        setClut(clut.p);
    }
}

bool igImage::canConvert(IG_GFX_TEXTURE_FORMAT tfmt, igSmartPointer<igImageConvert> convert) const
{
    bool r = false;
    if (tfmt == _pfmt) {
        return true;
    }
    if (convert->getConversionFn((IG_GFX_IMAGE_ORDER)_order, (IG_GFX_TEXTURE_FORMAT)_pfmt, tfmt, _px, _py) != 0) {
        r = true;
        if (_pfmt == IG_GFX_TEXTURE_FORMAT_X_8 && tfmt == IG_GFX_TEXTURE_FORMAT_X_4) {
            if (_pClut == 0) {
                r = false;
            } else if (16 < _pClut->getNumEntries()) {
                r = false;
            }
        }
    }
    return r;
}

bool igImage::convert(IG_GFX_TEXTURE_FORMAT format, const igImage *source)
{
    igSmartPointer<igImageConvert> convert(igImageConvert::_instantiateFromPool(getMemoryPool()));
    int sourceFormat;
    igImageConvert::conversionFn *rowConvert;
    int sourceBytesPerRow;
    unsigned char *pixels;
    igClut *clut;
    void *sourceClut;
    if (source == 0) {
        source = this;
    }
    sourceFormat = source->_pfmt;
    if (sourceFormat == format) {
        copy(source, true);
        return true;
    }
    ::igMetaEnum *formatEnum = IG_GFX_TEXTURE_FORMAT_GetMetaEnum();
    igStringRef fromName = ((Gap::Core::igMetaEnum *)formatEnum)->getEnumName(source->_pfmt);
    igStringRef toName = ((Gap::Core::igMetaEnum *)formatEnum)->getEnumName(format);
    if (!source->canConvert(format, convert)) {
        return false;
    }
    bool done = platformConvert(format, source);
    if (done) {
        return done;
    }
    rowConvert = convert->getConversionFn((IG_GFX_IMAGE_ORDER)source->_order, (IG_GFX_TEXTURE_FORMAT)source->_pfmt, format, _px, _py);
    if (source != this) {
        if (_pImage != 0 && _localImage) {
            Memory_FreeBuffer(_pImage);
        }
        _pImage = 0;
        clut = _pClut.p;
        if (clut != 0) {
            igObject::release(clut);
            _pClut.p = 0;
        }
    }
    sourceBytesPerRow = source->_bytesPerRow;
    _px = source->_px;
    _py = source->_py;
    _order = source->_order;
    _pfmt = format;
    int size;
    int bytesPerRow;
    unsigned int components;
    estimateImageSize(format, _px, _py, size, components, bytesPerRow);
    _imageSize = size;
    _pz = components;
    _bytesPerRow = bytesPerRow;
    unsigned int bitsInt;
    unsigned int bitsIdx;
    unsigned int bitsRed;
    unsigned int bitsGrn;
    unsigned int bitsBlu;
    unsigned int bitsAlpha;
    unsigned int bitsDepth;
    estimateBitDepths(format, bitsInt, bitsIdx, bitsRed, bitsGrn, bitsBlu, bitsAlpha, bitsDepth);
    clut = 0;
    _bitsInt = bitsInt;
    _bitsIdx = bitsIdx;
    _bitsRed = bitsRed;
    _bitsGrn = bitsGrn;
    _bitsBlu = bitsBlu;
    _bitsAlpha = bitsAlpha;
    _bitsDepth = bitsDepth;
    pixels = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->AllocateAligned(_imageSize, 0x80);
    if (source == this) {
        if (isIndexed((IG_GFX_TEXTURE_FORMAT)source->_pfmt) && isIndexed(format)) {
            clut = _pClut.p;
        }
    } else if (isIndexed((IG_GFX_TEXTURE_FORMAT)source->_pfmt) && isIndexed(format) && source->_pClut != 0) {
        clut = igClut::_instantiateFromPool(poolOf(this, kIGMemoryPoolHandleClut));
        clut->copy(source->_pClut, true);
    }
    sourceClut = source->_pClut.p;
    if ((unsigned int)(format - IG_GFX_TEXTURE_FORMAT_RGB_DXT1) <= 3 || format == IG_GFX_TEXTURE_FORMAT_TILED_DXT1_GAMECUBE ||
        sourceFormat == IG_GFX_TEXTURE_FORMAT_TILED_DXT1_GAMECUBE ||
        (unsigned int)(sourceFormat - IG_GFX_TEXTURE_FORMAT_RGB_DXT1) <= 2 || sourceFormat == IG_GFX_TEXTURE_FORMAT_RGBA_DXT5) {
        rowConvert(pixels, source->_pImage, (unsigned short)_px | ((unsigned short)_py << 16), sourceClut);
        _compressed = true;
    } else {
        unsigned int y;
        unsigned char *to = pixels;
        const unsigned char *from = source->_pImage;
        for (y = 0; y < _py; y++) {
            rowConvert(to, from, _px, sourceClut);
            to += _bytesPerRow;
            from += sourceBytesPerRow;
        }
    }
    if (_pImage != 0 && _localImage) {
        Memory_FreeBuffer(_pImage);
    }
    _pImage = pixels;
    _localImage = true;
    if (format == IG_GFX_TEXTURE_FORMAT_TILED_DXT1_GAMECUBE ||
        (unsigned int)(format - IG_GFX_TEXTURE_FORMAT_TILED_RGBA_5553_16_GAMECUBE) <= 4 ||
        format == IG_GFX_TEXTURE_FORMAT_TILED_RGBA_8888_32_GAMECUBE) {
        int postSize;
        int postBytesPerRow;
        unsigned int postComponents;
        unsigned char *post;
        estimateImageSize(format, _px, _py, postSize, postComponents, postBytesPerRow);
        post = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->AllocateAligned(postSize, 0x80);
        makeTiledFormat(this, post);
        Memory_FreeBuffer(_pImage);
        _pImage = post;
    }
    if (_pClut.p != clut) {
        igObject::ref(clut);
        igObject::release(_pClut.p);
        _pClut.p = clut;
        igObject::release(_pClut.p);
    }
    autoSetUnfilledParameters();
    return true;
}

/* Slot 42: one of igImage's four constant-false platform hooks (slots 39-42), which igFileImagePng inherits. */
bool igImage::platformConvert(IG_GFX_TEXTURE_FORMAT format, const igImage *img)
{
    return false;
}

void igImage::setPixelFormat(IG_GFX_TEXTURE_FORMAT pixelFormat)
{
    int imageSize;
    int bytesPerRow;
    unsigned int bitsInt;
    unsigned int bitsIdx;
    unsigned int bitsRed;
    unsigned int bitsGrn;
    unsigned int bitsBlu;
    unsigned int bitsAlpha;
    unsigned int bitsDepth;
    unsigned int components;

    _pfmt = pixelFormat;
    if (!isUninterpreted((IG_GFX_TEXTURE_FORMAT)_pfmt)) {
        estimateBitDepths((IG_GFX_TEXTURE_FORMAT)_pfmt, bitsInt, bitsIdx, bitsRed, bitsGrn, bitsBlu, bitsAlpha, bitsDepth);
        _bitsInt = bitsInt;
        _bitsIdx = bitsIdx;
        _bitsRed = bitsRed;
        _bitsGrn = bitsGrn;
        _bitsBlu = bitsBlu;
        _bitsAlpha = bitsAlpha;
        _bitsDepth = bitsDepth;
        estimateImageSize((IG_GFX_TEXTURE_FORMAT)_pfmt, _px, _py, imageSize, components, bytesPerRow);
        _pz = components;
    }
}

void igImage::reduce(igImage *img)
{
    if (img == 0) {
        img = this;
    }
    if (isIndexed((IG_GFX_TEXTURE_FORMAT)img->_pfmt)) {
        reduceAux(img, 1);
        return;
    }
    reduceAux(img, 0);
}

/* Halves `img`, or this image, into this image: the next mip level. Two texels, or a square of four, are averaged; with
 * reduceType 1, for the indexed formats, the first of them is taken. Packed formats go through their plain form a row
 * at a time. */
void igImage::reduceAux(igImage *img, int reduceType)
{
    igSmartPointer<igImageConvert> convert(igImageConvert::_instantiateFromPool(getMemoryPool()));
    unsigned int y;
    unsigned char *sourceRow;
    unsigned char *nextRow;
    unsigned char *out;
    igImageConvert::conversionFn *toPlain;
    igImageConvert::conversionFn *fromPlain;
    unsigned char *destRow;
    unsigned char *pixels;
    unsigned int x;
    unsigned int i;
    unsigned int offset;
    unsigned char *to;
    unsigned char *first;
    unsigned char *second;

    toPlain = 0;
    fromPlain = 0;
    sourceRow = 0;
    nextRow = 0;
    destRow = 0;
    if (img == 0) {
        img = this;
    }
    if (img != this) {
        copy(img, false);
        pixels = 0;
    } else {
        pixels = _pImage;
    }
    unsigned char *sourcePixels = img->_pImage;
    unsigned int width = img->_px;
    unsigned int height = img->_py;
    unsigned int pixelSize = img->_pz;
    int order = img->_order;
    int sourceBytesPerRow = img->_bytesPerRow;
    int format = img->_pfmt;
    int plainSize = img->_imageSize;
    unsigned int plainComponents = pixelSize;
    int plainRow = sourceBytesPerRow;
    int reducedRow;
    int reducedSize;
    if (isPacked((IG_GFX_TEXTURE_FORMAT)img->_pfmt)) {
        IG_GFX_TEXTURE_FORMAT plainFormat = estimateUnpackedFmt2((IG_GFX_TEXTURE_FORMAT)format);
        estimateImageSize(plainFormat, width, height, plainSize, plainComponents, plainRow);
        sourceRow = (unsigned char *)poolOf(this, kIGMemoryPoolHandleTemporary)->AllocateAligned(plainRow, 0x80);
        nextRow = (unsigned char *)poolOf(this, kIGMemoryPoolHandleTemporary)->AllocateAligned(plainRow, 0x80);
        toPlain = convert->getPackConversionFn((IG_GFX_IMAGE_ORDER)order, (IG_GFX_TEXTURE_FORMAT)format, true);
        fromPlain = convert->getPackConversionFn((IG_GFX_IMAGE_ORDER)order, (IG_GFX_TEXTURE_FORMAT)format, false);
        estimateImageSize(plainFormat, width, height >> 1, reducedSize, plainComponents, reducedRow);
        destRow = (unsigned char *)poolOf(this, kIGMemoryPoolHandleTemporary)->AllocateAligned(reducedRow, 0x80);
    }
    if (width == 1 && height == 1) {
        if (img != this) {
            pixels = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->AllocateAligned(sourceBytesPerRow, 0x80);
            _localImage = true;
            memcpy(pixels, img->_pImage, sourceBytesPerRow);
        }
    } else if (width == 1 && height > 1) {
        int newSize;
        int newRow;
        unsigned int newComponents;
        _px = 1;
        _py = height >> 1;
        estimateImageSize((IG_GFX_TEXTURE_FORMAT)format, _px, _py, newSize, newComponents, newRow);
        _imageSize = newSize;
        _pz = newComponents;
        _bytesPerRow = newRow;
        if (img != this) {
            pixels = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->AllocateAligned(_imageSize, 0x80);
            _localImage = true;
        }
        out = pixels;
        for (y = 0; y < height - 1; y += 2, sourcePixels += sourceBytesPerRow * 2, out += _bytesPerRow) {
            if (toPlain != 0) {
                toPlain(sourceRow, sourcePixels, width, 0);
                toPlain(nextRow, sourcePixels + sourceBytesPerRow, width, 0);
            } else {
                sourceRow = sourcePixels;
                destRow = out;
                nextRow = sourcePixels + sourceBytesPerRow;
            }
            to = destRow;
            first = sourceRow;
            second = nextRow;
            for (i = 0; i < pixelSize; i++) {
                if (reduceType == 0) {
                    to[i] = (unsigned int)(first[i] + second[i]) >> 1;
                } else {
                    to[i] = first[i];
                }
            }
            if (fromPlain != 0) {
                fromPlain(out, destRow, width, 0);
            }
        }
    } else if (width > 1 && height == 1) {
        int newSize;
        int newRow;
        unsigned int newComponents;
        _px = width >> 1;
        _py = height;
        estimateImageSize((IG_GFX_TEXTURE_FORMAT)format, _px, _py, newSize, newComponents, newRow);
        _imageSize = newSize;
        _pz = newComponents;
        _bytesPerRow = newRow;
        if (img != this) {
            pixels = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->AllocateAligned(_imageSize, 0x80);
            _localImage = true;
        }
        if (toPlain != 0) {
            toPlain(sourceRow, sourcePixels, width, 0);
        } else {
            sourceRow = sourcePixels;
            destRow = pixels;
        }
        offset = 0;
        for (x = 0; x < width - 1; x += 2) {
            first = sourceRow + x * pixelSize;
            second = sourceRow + (x + 1) * pixelSize;
            /* matching construct: statement-order grid — the output texel is addressed after the index is set, here
             * and in the square loop below */
            for (i = 0, to = destRow + offset; i < pixelSize; i++) {
                if (reduceType == 0) {
                    to[i] = (unsigned int)(first[i] + second[i]) >> 1;
                } else {
                    to[i] = first[i];
                }
            }
            offset += pixelSize;
        }
        if (fromPlain != 0) {
            fromPlain(pixels, destRow, width >> 1, 0);
        }
    } else {
        int newSize;
        int newRow;
        unsigned int newComponents;
        _px = width >> 1;
        _py = height >> 1;
        estimateImageSize((IG_GFX_TEXTURE_FORMAT)format, _px, _py, newSize, newComponents, newRow);
        _imageSize = newSize;
        _pz = newComponents;
        _bytesPerRow = newRow;
        if (img != this) {
            pixels = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->AllocateAligned(_imageSize, 0x80);
            _localImage = true;
        }
        out = pixels;
        for (y = 0; y < height - 1; y += 2, sourcePixels += sourceBytesPerRow * 2, out += _bytesPerRow) {
            if (toPlain != 0) {
                toPlain(sourceRow, sourcePixels, width, 0);
                toPlain(nextRow, sourcePixels + sourceBytesPerRow, width, 0);
            } else {
                sourceRow = sourcePixels;
                destRow = out;
                nextRow = sourcePixels + sourceBytesPerRow;
            }
            offset = 0;
            for (x = 0; x < width - 1; x += 2) {
                first = sourceRow + x * pixelSize;
                second = sourceRow + (x + 1) * pixelSize;
                unsigned char *belowSecond = nextRow + (x + 1) * pixelSize;
                unsigned char *belowFirst = nextRow + x * pixelSize;
                for (i = 0, to = destRow + offset; i < pixelSize; i++) {
                    if (reduceType == 0) {
                        to[i] = (unsigned int)(first[i] + second[i] + belowSecond[i] + belowFirst[i]) >> 2;
                    } else {
                        to[i] = first[i];
                    }
                }
                offset += pixelSize;
            }
            if (fromPlain != 0) {
                fromPlain(out, destRow, width >> 1, 0);
            }
        }
    }
    _pImage = pixels;
    if (isPacked((IG_GFX_TEXTURE_FORMAT)img->_pfmt)) {
        poolOf(this, kIGMemoryPoolHandleTemporary)->Free(sourceRow);
        poolOf(this, kIGMemoryPoolHandleTemporary)->Free(destRow);
        poolOf(this, kIGMemoryPoolHandleTemporary)->Free(nextRow);
    }
}

void igImage::setData(void *data, int size)
{
    if (_pImage != 0 && _localImage) {
        Memory_FreeBuffer(_pImage);
    }
    _pImage = (unsigned char *)data;
    _localImage = false;
    autoSetUnfilledParameters();
    _imageSize = size;
}

void igImage::setPlatformSpecificOrder()
{
    _order = IG_GFX_IMAGE_ORDER_PSX2;
}

void igImage::autoSetUnfilledParameters()
{
    unsigned int components;
    int imageSize;
    int bytesPerRow;
    unsigned int bitsInt;
    unsigned int bitsIdx;
    unsigned int bitsRed;
    unsigned int bitsGrn;
    unsigned int bitsBlu;
    unsigned int bitsAlpha;
    unsigned int bitsDepth;
    IG_GFX_TEXTURE_FORMAT format;
    unsigned int numComponents;

    if (!isUninterpreted((IG_GFX_TEXTURE_FORMAT)_pfmt)) {
        if (_pfmt < 0) {
            numComponents = _pz;
            if ((numComponents != 0) && (numComponents < 5U)) {
                _pfmt = guessPixelFormatFromNumComponents(numComponents);
            }
        }
        switch (_pfmt) {
        case IG_GFX_TEXTURE_FORMAT_TILED_DXT1_GAMECUBE:
        case IG_GFX_TEXTURE_FORMAT_RGB_DXT1:
        case IG_GFX_TEXTURE_FORMAT_RGBA_DXT1:
        case IG_GFX_TEXTURE_FORMAT_RGBA_DXT3:
        case IG_GFX_TEXTURE_FORMAT_RGBA_DXT5:
            _compressed = true;
            break;
        }
        format = (IG_GFX_TEXTURE_FORMAT)_pfmt;
        estimateImageSize(format, _px, _py, imageSize, components, bytesPerRow);
        _imageSize = imageSize;
        _bytesPerRow = bytesPerRow;
        estimateBitDepths(format, bitsInt, bitsIdx, bitsRed, bitsGrn, bitsBlu, bitsAlpha, bitsDepth);
        _bitsInt = bitsInt;
        _bitsIdx = bitsIdx;
        _bitsRed = bitsRed;
        _bitsGrn = bitsGrn;
        _bitsBlu = bitsBlu;
        _bitsAlpha = bitsAlpha;
        _bitsDepth = bitsDepth;
        _pz = components;
    }
}

void igImage::allocateImageMemory()
{
    if (_pImage != 0 && _localImage) {
        Memory_FreeBuffer(_pImage);
        _pImage = 0;
    }
    autoSetUnfilledParameters();
    _pImage = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->AllocateAligned(_imageSize, 0x80);
    _localImage = true;
}

void igImage::setPixel(int x, int y, const void *src)
{
    int bpp = getTotalBitsPerPixel() >> 3;
    memcpy(_pImage + (y * _bytesPerRow + bpp * x), src, bpp);
}

bool igImage::swapComponentOrder()
{
    bool result = true;
    igSmartPointer<igImageConvert> convert(igImageConvert::_instantiateFromPool(getMemoryPool()));
    switch (_pfmt) {
    case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32:
        convert->swapRGBA8888(_pImage, _px * _py, &_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_RGB_888_24: {
        unsigned char *row = _pImage;
        int rows = _py;
        while (rows != 0) {
            convert->swapRGB888(row, _px, &_order);
            rows--;
            row += _bytesPerRow;
        }
        break;
    }
    case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16:
        convert->swapRGBA5551(_pImage, (_bytesPerRow >> 1) * _py, &_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_4444_16:
        convert->swapRGBA4444(_pImage, (_bytesPerRow >> 1) * _py, &_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_RGB_332_8:
        convert->swapRGB332(_pImage, _imageSize, &_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_3328_16:
        convert->swapRGBA3328(_pImage, (_bytesPerRow >> 1) * _py, &_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_RGB_565_16:
        convert->swapRGB565(_pImage, (_bytesPerRow >> 1) * _py, &_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_LA_88_16:
        convert->swapLA88(_pImage, (_bytesPerRow >> 1) * _py, &_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_2222_8:
        convert->swapRGBA2222(_pImage, _imageSize, &_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_LA_44_8:
        convert->swapLA44(_pImage, _imageSize, &_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_L_8:
    case IG_GFX_TEXTURE_FORMAT_A_8:
    case IG_GFX_TEXTURE_FORMAT_X_8:
    case IG_GFX_TEXTURE_FORMAT_X_4:
    case IG_GFX_TEXTURE_FORMAT_DDS:
    case IG_GFX_TEXTURE_FORMAT_RGB_DXT1:
    case IG_GFX_TEXTURE_FORMAT_RGBA_DXT1:
    case IG_GFX_TEXTURE_FORMAT_RGBA_DXT3:
    case IG_GFX_TEXTURE_FORMAT_RGBA_DXT5:
        break;
    case IG_GFX_TEXTURE_FORMAT_TILED_RGB_565_16_GAMECUBE:
    case IG_GFX_TEXTURE_FORMAT_TILED_RGBA_5553_16_GAMECUBE:
    case IG_GFX_TEXTURE_FORMAT_TILED_DXT1_GAMECUBE:
    case IG_GFX_TEXTURE_FORMAT_RGBA_5553_16:
    case IG_GFX_TEXTURE_FORMAT_TILED_L_8_GAMECUBE:
    case IG_GFX_TEXTURE_FORMAT_TILED_LA_88_16_GAMECUBE:
    case IG_GFX_TEXTURE_FORMAT_TILED_LA_44_8_GAMECUBE:
    case IG_GFX_TEXTURE_FORMAT_TILED_RGBA_8888_32_GAMECUBE:
        setPlatformSpecificOrder();
        return true;
    default:
        result = false;
        break;
    }
    if (result) {
        result = toggleComponentOrder();
    }
    return result;
}

bool igImage::oldLoad(igFile *file)
{
    int imageSize;
    unsigned int components;
    int bytesPerRow;
    unsigned int bitsInt;
    unsigned int bitsIdx;
    unsigned int bitsRed;
    unsigned int bitsGrn;
    unsigned int bitsBlu;
    unsigned int bitsAlpha;
    unsigned int bitsDepth;
    IG_GFX_TEXTURE_FORMAT format;

    file->fread(&_imageSize, 4, 1);
    file->fread(&_pz, 4, 1);
    file->fread(&_px, 4, 1);
    file->fread(&_py, 4, 1);
    _ps = 1;
    _pImage = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->AllocateAligned(_imageSize, 0x80);
    _localImage = true;
    file->fread(_pImage, 1, _imageSize);
    file->fclose();
    switch (_pz) {
    case 1:
        _pfmt = IG_GFX_TEXTURE_FORMAT_L_8;
        break;
    case 2:
        _pfmt = IG_GFX_TEXTURE_FORMAT_LA_88_16;
        break;
    case 3:
        _pfmt = IG_GFX_TEXTURE_FORMAT_RGB_888_24;
        break;
    case 4:
        _pfmt = IG_GFX_TEXTURE_FORMAT_RGBA_8888_32;
        break;
    default:
        _pfmt = IG_GFX_TEXTURE_FORMAT_RGB_888_24;
        _pz = 3;
        break;
    }
    format = (IG_GFX_TEXTURE_FORMAT)_pfmt;
    estimateImageSize(format, _px, _py, imageSize, components, bytesPerRow);
    _bytesPerRow = bytesPerRow;
    estimateBitDepths(format, bitsInt, bitsIdx, bitsRed, bitsGrn, bitsBlu, bitsAlpha, bitsDepth);
    _bitsInt = bitsInt;
    _bitsIdx = bitsIdx;
    _bitsRed = bitsRed;
    _bitsGrn = bitsGrn;
    _bitsBlu = bitsBlu;
    _bitsAlpha = bitsAlpha;
    _bitsDepth = bitsDepth;
    _order = IG_GFX_IMAGE_ORDER_DEFAULT;
    return true;
}

bool igImage::newLoad(igFile *file)
{
    unsigned int skippedWord;
    unsigned int maskWord;
    int imageSize;
    unsigned int components;
    int bytesPerRow;
    unsigned int bitsInt;
    unsigned int bitsIdx;
    unsigned int bitsRed;
    unsigned int bitsGrn;
    unsigned int bitsBlu;
    unsigned int bitsAlpha;
    unsigned int bitsDepth;
    IG_GFX_TEXTURE_FORMAT format;

    if (platformLoad(file) == false) {
        file->fread(&_imageSize, 4, 1);
        file->fread(&_px, 4, 1);
        file->fread(&_py, 4, 1);
        file->fread(&_pz, 4, 1);
        file->fread(&_ps, 4, 1);
        file->fread(&maskWord, 4, 1);
        _bitsRed = (maskWord >> 24) & 0xFF;
        _bitsGrn = (maskWord >> 16) & 0xFF;
        _bitsBlu = (maskWord >> 8) & 0xFF;
        _bitsAlpha = (unsigned char)maskWord;
        _bitsDepth = 0;
        _bitsIdx = 0;
        _bitsInt = 0;
        file->fread(&skippedWord, 4, 1);
        file->fread(&skippedWord, 4, 1);
        _pImage = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->AllocateAligned(_imageSize, 0x80);
        _localImage = true;
        file->fread(_pImage, 1, _imageSize);
        file->fclose();
        _pfmt = guessPixelFormatFromNumComponents(_pz);
    }
    format = (IG_GFX_TEXTURE_FORMAT)_pfmt;
    estimateImageSize(format, _px, _py, imageSize, components, bytesPerRow);
    _bytesPerRow = bytesPerRow;
    estimateBitDepths(format, bitsInt, bitsIdx, bitsRed, bitsGrn, bitsBlu, bitsAlpha, bitsDepth);
    _bitsInt = bitsInt;
    _bitsIdx = bitsIdx;
    _bitsRed = bitsRed;
    _bitsGrn = bitsGrn;
    _bitsBlu = bitsBlu;
    _bitsAlpha = bitsAlpha;
    _bitsDepth = bitsDepth;
    _order = IG_GFX_IMAGE_ORDER_DEFAULT;
    return true;
}

/* Slot 40, a constant-false platform hook (see platformConvert). */
bool igImage::platformLoad(igFile *file)
{
    return false;
}

bool igImage::load(const char *fileName)
{
    unsigned int bitsInt;
    unsigned int bitsIdx;
    unsigned int bitsRed;
    unsigned int bitsGrn;
    unsigned int bitsBlu;
    unsigned int bitsAlpha;
    unsigned int bitsDepth;

    if (_pImage != 0 && _localImage) {
        Memory_FreeBuffer(_pImage);
    }
    _pImage = 0;
    _bitsInt = 0;
    _bitsIdx = 0;
    _bitsRed = 0;
    _bitsGrn = 0;
    _bitsBlu = 0;
    _bitsAlpha = 0;
    _bitsDepth = 0;
    setName(fileName);
    if (platformLoad(fileName) == true) {
        if (_pfmt < 0) {
            _pfmt = guessPixelFormatFromNumComponents(_pz);
            estimateBitDepths((IG_GFX_TEXTURE_FORMAT)_pfmt, bitsInt, bitsIdx, bitsRed, bitsGrn, bitsBlu, bitsAlpha, bitsDepth);
            _bitsInt = bitsInt;
            _bitsIdx = bitsIdx;
            _bitsRed = bitsRed;
            _bitsGrn = bitsGrn;
            _bitsBlu = bitsBlu;
            _bitsAlpha = bitsAlpha;
            _bitsDepth = bitsDepth;
        }
        return true;
    }
    igSmartPointer<igFile> file(igFile::_instantiateFromPool(getMemoryPool()));
    int signature;
    if (file->fopen(fileName, "rb") == 0) {
        return false;
    }
    file->fread(&signature, 4, 1);
    switch (signature) {
    case 0x1F295FF4:
    case 0xF45F291F:
        return oldLoad(file);
    case 0x312A57F2:
    case 0xF2572A31:
        return newLoad(file);
    default:
        file->fclose();
        return false;
    }
}

/* Slot 39, a constant-false platform hook (see platformConvert). */
bool igImage::platformLoad(const char *fileName)
{
    return false;
}

/* Slot 41, a constant-false platform hook (see platformConvert). */
bool igImage::platformSave(igFile *file)
{
    return false;
}

void igImage::releaseDefaults()
{
    if (_pName != 0) {
        free(_pName);
    }
    if (_pImage != 0 && _localImage) {
        Memory_FreeBuffer(_pImage);
        _pImage = 0;
    }
}

int igImage::estimateImageSize(IG_GFX_TEXTURE_FORMAT pfmt, unsigned int w, unsigned int h, int &imageSize, unsigned int &stride, int &pitch)
{
    if (pfmt == IG_GFX_TEXTURE_FORMAT_UNINTERPRETED) {
        return -1;
    }
    switch (pfmt) {
    case IG_GFX_TEXTURE_FORMAT_L_8:
        stride = 1;
        pitch = w;
        break;
    case IG_GFX_TEXTURE_FORMAT_A_8:
        stride = 1;
        pitch = w;
        break;
    case IG_GFX_TEXTURE_FORMAT_LA_44_8:
        stride = 2;
        pitch = w;
        break;
    case IG_GFX_TEXTURE_FORMAT_LA_88_16:
        stride = 2;
        pitch = w * 2;
        break;
    case IG_GFX_TEXTURE_FORMAT_RGB_332_8:
        stride = 3;
        pitch = w;
        break;
    case IG_GFX_TEXTURE_FORMAT_RGB_888_24:
        stride = 3;
        pitch = w * 3;
        break;
    case IG_GFX_TEXTURE_FORMAT_Z_8:
        stride = 1;
        pitch = w;
        break;
    case IG_GFX_TEXTURE_FORMAT_Z_16:
        stride = 2;
        pitch = w * 2;
        break;
    case IG_GFX_TEXTURE_FORMAT_Z_24:
        stride = 3;
        pitch = w * 3;
        break;
    case IG_GFX_TEXTURE_FORMAT_Z_32:
        stride = 4;
        pitch = w * 4;
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_2222_8:
        stride = 4;
        pitch = w;
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32:
    case IG_GFX_TEXTURE_FORMAT_TILED_RGBA_8888_32_GAMECUBE:
        stride = 4;
        pitch = w * 4;
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16:
        stride = 4;
        pitch = w * 2;
        break;
    case IG_GFX_TEXTURE_FORMAT_RGB_565_16:
        stride = 3;
        pitch = w * 2;
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_4444_16:
        stride = 4;
        pitch = w * 2;
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_3328_16:
        stride = 4;
        pitch = w * 2;
        break;
    case IG_GFX_TEXTURE_FORMAT_X_8:
        stride = 1;
        pitch = w;
        break;
    case IG_GFX_TEXTURE_FORMAT_X_4:
        stride = 1;
        pitch = (w + 1) >> 1;
        break;
    case IG_GFX_TEXTURE_FORMAT_XA_88_16:
        stride = 2;
        pitch = w * 2;
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_5553_16:
    case IG_GFX_TEXTURE_FORMAT_TILED_RGBA_5553_16_GAMECUBE:
    {
        int blocksWide = w >> 2;
        int blocksHigh = h >> 2;
        stride = 4;
        blocksWide = blocksWide > 1 ? blocksWide : 1;
        blocksHigh = blocksHigh > 1 ? blocksHigh : 1;
        imageSize = (blocksWide * blocksHigh) << 5;
        pitch = blocksWide * 8;
        return imageSize;
    }
    case IG_GFX_TEXTURE_FORMAT_TILED_LA_88_16_GAMECUBE:
    {
        int blocksWide = w >> 2;
        int blocksHigh = h >> 2;
        stride = 2;
        blocksWide = blocksWide > 1 ? blocksWide : 1;
        blocksHigh = blocksHigh > 1 ? blocksHigh : 1;
        imageSize = (blocksWide * blocksHigh) << 5;
        pitch = blocksWide * 8;
        return imageSize;
    }
    case IG_GFX_TEXTURE_FORMAT_TILED_L_8_GAMECUBE:
    {
        int blocksWide = w >> 2;
        int blocksHigh = h >> 3;
        stride = 1;
        blocksWide = blocksWide > 1 ? blocksWide : 1;
        blocksHigh = blocksHigh > 1 ? blocksHigh : 1;
        imageSize = (blocksWide * blocksHigh) << 5;
        pitch = blocksWide * 4;
        return imageSize;
    }
    case IG_GFX_TEXTURE_FORMAT_TILED_LA_44_8_GAMECUBE:
    {
        int blocksWide = w >> 2;
        int blocksHigh = h >> 3;
        stride = 2;
        blocksWide = blocksWide > 1 ? blocksWide : 1;
        blocksHigh = blocksHigh > 1 ? blocksHigh : 1;
        imageSize = (blocksWide * blocksHigh) << 5;
        pitch = blocksWide * 4;
        return imageSize;
    }
    case IG_GFX_TEXTURE_FORMAT_TILED_RGB_565_16_GAMECUBE:
    {
        int blocksWide = w >> 2;
        int blocksHigh = h >> 2;
        stride = 3;
        blocksWide = blocksWide > 1 ? blocksWide : 1;
        blocksHigh = blocksHigh > 1 ? blocksHigh : 1;
        imageSize = (blocksWide * blocksHigh) << 5;
        pitch = blocksWide * 8;
        return imageSize;
    }
    case IG_GFX_TEXTURE_FORMAT_TILED_Z_8_GAMECUBE:
    {
        int blocksWide = w >> 2;
        int blocksHigh = h >> 3;
        stride = 1;
        blocksWide = blocksWide > 1 ? blocksWide : 1;
        blocksHigh = blocksHigh > 1 ? blocksHigh : 1;
        imageSize = (blocksWide * blocksHigh) << 6;
        pitch = blocksWide * 4;
        return imageSize;
    }
    case IG_GFX_TEXTURE_FORMAT_TILED_Z_16_GAMECUBE:
    {
        int blocksWide = w >> 2;
        int blocksHigh = h >> 2;
        stride = 1;
        blocksWide = blocksWide > 1 ? blocksWide : 1;
        blocksHigh = blocksHigh > 1 ? blocksHigh : 1;
        imageSize = (blocksWide * blocksHigh) << 5;
        pitch = blocksWide * 8;
        return imageSize;
    }
    case IG_GFX_TEXTURE_FORMAT_TILED_Z_32_GAMECUBE:
    {
        int blocksWide = w >> 2;
        int blocksHigh = h >> 2;
        stride = 1;
        blocksWide = blocksWide > 1 ? blocksWide : 1;
        blocksHigh = blocksHigh > 1 ? blocksHigh : 1;
        imageSize = (blocksWide * blocksHigh) << 6;
        pitch = blocksWide * 16;
        return imageSize;
    }
    case IG_GFX_TEXTURE_FORMAT_TILED_DXT1_GAMECUBE:
    case IG_GFX_TEXTURE_FORMAT_RGB_DXT1:
    case IG_GFX_TEXTURE_FORMAT_RGBA_DXT1:
    {
        int blocksWide = w >> 2;
        int blocksHigh;
        stride = 4;
        blocksWide = blocksWide > 1 ? blocksWide : 1;
        blocksHigh = h >> 2;
        blocksHigh = blocksHigh > 1 ? blocksHigh : 1;
        imageSize = blocksWide * blocksHigh * 8;
        pitch = blocksWide * 8;
        return imageSize;
    }
    case IG_GFX_TEXTURE_FORMAT_RGBA_DXT3:
    case IG_GFX_TEXTURE_FORMAT_RGBA_DXT5:
    {
        int blocksWide = w >> 2;
        int blocksHigh;
        stride = 4;
        blocksWide = blocksWide > 1 ? blocksWide : 1;
        blocksHigh = h >> 2;
        blocksHigh = blocksHigh > 1 ? blocksHigh : 1;
        imageSize = blocksWide * blocksHigh * 16;
        pitch = blocksWide * 16;
        return imageSize;
    }
    case IG_GFX_TEXTURE_FORMAT_V8U8_DX:
        stride = 2;
        pitch = w * 2;
        break;
    case IG_GFX_TEXTURE_FORMAT_V16U16_DX:
        stride = 2;
        pitch = w * 4;
        break;
    case IG_GFX_TEXTURE_FORMAT_L6V5U5_DX:
        stride = 3;
        pitch = w * 2;
        break;
    case IG_GFX_TEXTURE_FORMAT_Q8W8V8U8_DX:
        stride = 4;
        pitch = w * 4;
        break;
    case IG_GFX_TEXTURE_FORMAT_X8L8V8U8_DX:
        stride = 4;
        pitch = w * 4;
        break;
    default:
        return imageSize;
    }
    correctBytesPerRow(pitch);
    imageSize = h * pitch;
    return imageSize;
}

void igImage::estimateBitDepths(IG_GFX_TEXTURE_FORMAT pfmt, unsigned int &bI, unsigned int &bIdx, unsigned int &bR, unsigned int &bG, unsigned int &bB, unsigned int &bA, unsigned int &bD)
{
    if (!isUninterpreted(pfmt)) {
        bI = 0;
        bIdx = 0;
        bR = 0;
        bG = 0;
        bB = 0;
        bA = 0;
        bD = 0;
        switch (pfmt) {
        case IG_GFX_TEXTURE_FORMAT_L_8:
        case IG_GFX_TEXTURE_FORMAT_TILED_L_8_GAMECUBE:
            bI = 8;
            break;
        case IG_GFX_TEXTURE_FORMAT_A_8:
            bA = 8;
            break;
        case IG_GFX_TEXTURE_FORMAT_LA_44_8:
        case IG_GFX_TEXTURE_FORMAT_TILED_LA_44_8_GAMECUBE:
            bI = 4;
            bA = 4;
            break;
        case IG_GFX_TEXTURE_FORMAT_LA_88_16:
        case IG_GFX_TEXTURE_FORMAT_TILED_LA_88_16_GAMECUBE:
            bI = 8;
            bA = 8;
            break;
        case IG_GFX_TEXTURE_FORMAT_RGB_332_8:
            bR = 3;
            bG = 3;
            bB = 2;
            bA = 0;
            break;
        case IG_GFX_TEXTURE_FORMAT_TILED_Z_8_GAMECUBE:
        case IG_GFX_TEXTURE_FORMAT_Z_8:
            bD = 8;
            break;
        case IG_GFX_TEXTURE_FORMAT_TILED_Z_16_GAMECUBE:
        case IG_GFX_TEXTURE_FORMAT_Z_16:
            bD = 16;
            break;
        case IG_GFX_TEXTURE_FORMAT_Z_24:
            bD = 24;
            break;
        case IG_GFX_TEXTURE_FORMAT_TILED_Z_32_GAMECUBE:
        case IG_GFX_TEXTURE_FORMAT_Z_32:
            bD = 32;
            break;
        case IG_GFX_TEXTURE_FORMAT_RGB_888_24:
            bR = 8;
            bG = 8;
            bB = 8;
            bA = 0;
            break;
        case IG_GFX_TEXTURE_FORMAT_RGBA_2222_8:
            bR = 2;
            bG = 2;
            bB = 2;
            bA = 2;
            break;
        case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32:
        case IG_GFX_TEXTURE_FORMAT_TILED_RGBA_8888_32_GAMECUBE:
            bR = 8;
            bG = 8;
            bB = 8;
            bA = 8;
            break;
        case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16:
            bR = 5;
            bG = 5;
            bB = 5;
            bA = 1;
            break;
        case IG_GFX_TEXTURE_FORMAT_TILED_RGB_565_16_GAMECUBE:
        case IG_GFX_TEXTURE_FORMAT_RGB_565_16:
            bR = 5;
            bG = 6;
            bB = 5;
            break;
        case IG_GFX_TEXTURE_FORMAT_RGBA_4444_16:
            bR = 4;
            bG = 4;
            bB = 4;
            bA = 4;
            break;
        case IG_GFX_TEXTURE_FORMAT_RGBA_3328_16:
            bR = 3;
            bG = 3;
            bB = 2;
            bA = 8;
            break;
        case IG_GFX_TEXTURE_FORMAT_X_8:
            bIdx = 8;
            break;
        case IG_GFX_TEXTURE_FORMAT_X_4:
            bIdx = 4;
            break;
        case IG_GFX_TEXTURE_FORMAT_XA_88_16:
            bIdx = 8;
            bA = 8;
            break;
        case IG_GFX_TEXTURE_FORMAT_RGBA_5553_16:
        case IG_GFX_TEXTURE_FORMAT_TILED_RGBA_5553_16_GAMECUBE:
            bR = 4;
            bG = 4;
            bB = 4;
            bA = 4;
            break;
        case IG_GFX_TEXTURE_FORMAT_TILED_DXT1_GAMECUBE:
        case IG_GFX_TEXTURE_FORMAT_RGB_DXT1:
        case IG_GFX_TEXTURE_FORMAT_RGBA_DXT1:
            bR = 1;
            bG = 1;
            bB = 1;
            bA = 1;
            break;
        case IG_GFX_TEXTURE_FORMAT_RGBA_DXT3:
        case IG_GFX_TEXTURE_FORMAT_RGBA_DXT5:
            bR = 2;
            bG = 2;
            bB = 2;
            bA = 2;
            break;
        case IG_GFX_TEXTURE_FORMAT_V8U8_DX:
            bR = 8;
            bG = 8;
            break;
        case IG_GFX_TEXTURE_FORMAT_V16U16_DX:
            bR = 16;
            bG = 16;
            break;
        case IG_GFX_TEXTURE_FORMAT_L6V5U5_DX:
            bR = 5;
            bG = 5;
            bA = 6;
            break;
        case IG_GFX_TEXTURE_FORMAT_Q8W8V8U8_DX:
            bR = 8;
            bG = 8;
            bB = 8;
            bA = 8;
            break;
        case IG_GFX_TEXTURE_FORMAT_X8L8V8U8_DX:
            bR = 8;
            bG = 8;
            bB = 8;
            bA = 8;
            /* matching construct: variant search — the closing case and default end in `return;`; the deleted
             * jumps stop fall-through slot filling, so the case blocks keep retail's copied first instructions */
            return;
        default:
            return;
        }
    }
}

IG_GFX_TEXTURE_FORMAT igImage::guessPixelFormatFromNumComponents(unsigned int numComponents)
{
    IG_GFX_TEXTURE_FORMAT r;
    switch (numComponents) {
    case 1: r = IG_GFX_TEXTURE_FORMAT_L_8; break;
    case 2: r = IG_GFX_TEXTURE_FORMAT_LA_88_16; break;
    case 3: r = IG_GFX_TEXTURE_FORMAT_RGB_888_24; break;
    case 4: r = IG_GFX_TEXTURE_FORMAT_RGBA_8888_32; break;
    default: r = IG_GFX_TEXTURE_FORMAT_INVALID; break;
    }
    return r;
}

bool igImage::isIndexed(IG_GFX_TEXTURE_FORMAT fmt)
{
    return (unsigned int)((fmt - 0x8000) - 0x8000) < 3U;
}

bool igImage::isPacked(IG_GFX_TEXTURE_FORMAT fmt)
{
    bool r = true;
    if (!isPackedSubByte(fmt)) {
        bool b = true;
        bool a = false;
        unsigned int t = fmt - 2;
        if (t < 0x18U && ((1 << t) & 0x987FD5)) {
            a = true;
        }
        if (!a && 1U < (unsigned int)(fmt - 0x22)) {
            b = false;
        }
        if (!b) {
            r = false;
        }
    }
    return r;
}

bool igImage::isPackedSubByte(IG_GFX_TEXTURE_FORMAT fmt)
{
    return fmt == IG_GFX_TEXTURE_FORMAT_X_4;
}

void igImage::userPostLoad()
{
    igObject::userPostLoad();
    if (_pName != 0) {
        _pNameString = _pName;
        free(_pName);
        _pName = 0;
    }
    fixBytesPerRowAndReallocate();
}

void igImage::userPostRead()
{
    igObject::userPostRead();
}

void igImage::fixBytesPerRowAndReallocate()
{
    int n;
    int j;
    unsigned i;
    unsigned char *src;
    unsigned char *dst;
    unsigned char *buf;
    int v = _bytesPerRow;
    if (v > 0) {
        n = v;
    } else {
        n = (unsigned)_imageSize / _py;
    }
    autoSetUnfilledParameters();
    if (_pImage != 0 && n != _bytesPerRow) {
        buf = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->AllocateAligned(_imageSize, 0x80);
        src = _pImage;
        dst = buf;
        for (i = 0; i < _py; i++) {
            for (j = 0; j < n; j++) {
                *dst = *src;
                src++;
                dst++;
            }
            dst += _bytesPerRow - n;
        }
        Memory_FreeBuffer(_pImage);
        _pImage = buf;
    }
}

bool igImage::hasAlpha(IG_GFX_TEXTURE_FORMAT fmt)
{
    bool result = false;
    /* One bit per format, from A_8 to TILED_RGBA_8888_32_GAMECUBE. */
    unsigned int bit = fmt - IG_GFX_TEXTURE_FORMAT_A_8;
    if (bit < 35 && ((1LL << bit) & 0x401900DE7LL)) {
        result = true;
    }
    return result;
}

bool igImage::isUninterpreted(IG_GFX_TEXTURE_FORMAT fmt)
{
    return fmt == IG_GFX_TEXTURE_FORMAT_UNINTERPRETED;
}

void igImage::scaleAlpha(unsigned char *dp, int nSample, IG_GFX_TEXTURE_FORMAT fmt)
{
    int i;
    switch (fmt) {
    case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32:
        for (i = 0; i < nSample; i++) {
            unsigned char t = dp[3];
            dp[3] = (t >> 1) + (t & 1);
            dp += 4;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_A_8:
    case IG_GFX_TEXTURE_FORMAT_LA_88_16:
    case IG_GFX_TEXTURE_FORMAT_LA_44_8:
    case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16:
    case IG_GFX_TEXTURE_FORMAT_RGBA_4444_16:
        break;
    }
}

void igImage::unScaleAlpha(unsigned char *dp, int nSample, IG_GFX_TEXTURE_FORMAT fmt)
{
    int i;
    int v;
    int c;
    switch (fmt) {
    case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32:
        for (i = 0; i < nSample; i++) {
            c = dp[3];
            if (c & 0x80) {
                v = ~(c & 0xff) << 1;
            } else {
                v = c << 1;
            }
            dp[3] = v;
            dp += 4;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_A_8:
    case IG_GFX_TEXTURE_FORMAT_LA_88_16:
    case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16:
    case IG_GFX_TEXTURE_FORMAT_RGBA_4444_16:
    default:
        break;
    }
}

int igImage::unScaleAlpha()
{
    if (!hasAlpha((IG_GFX_TEXTURE_FORMAT)_pfmt) && !isIndexed((IG_GFX_TEXTURE_FORMAT)_pfmt)) {
        return 1;
    }
    if (_pImage != 0) {
        unScaleAlpha(_pImage, _px * _py, (IG_GFX_TEXTURE_FORMAT)_pfmt);
    }
    if (isIndexed((IG_GFX_TEXTURE_FORMAT)_pfmt) && _pClut != 0) {
        return _pClut->unScaleAlpha();
    }
    return 1;
}

void igImage::load(void *data, IG_GFX_TEXTURE_FORMAT pixelFormat, IG_GFX_IMAGE_ORDER order, int width, int height)
{
    setPixelFormat(pixelFormat);
    setWidth(width);
    setHeight(height);
    setComponentOrder(order);
    if (data != _pImage) {
        allocateImageMemory();
        memcpy(_pImage, data, _imageSize);
    } else {
        _localImage = true;
        autoSetUnfilledParameters();
    }
}

void igImage::load(void *data, IG_GFX_TEXTURE_FORMAT pixelFormat, int width, int height)
{
    setWidth(width);
    setHeight(height);
    setPlatformSpecificOrder();
    setPixelFormat(pixelFormat);
    if (data != _pImage) {
        allocateImageMemory();
        memcpy(_pImage, data, (unsigned int)_imageSize);
    } else {
        _localImage = true;
        autoSetUnfilledParameters();
    }
}

int igImage::scaleAlpha()
{
    int t;
    if (!hasAlpha((IG_GFX_TEXTURE_FORMAT)_pfmt) && !isIndexed((IG_GFX_TEXTURE_FORMAT)_pfmt)) {
        return 1;
    }
    if (_pImage != 0) {
        scaleAlpha(_pImage, _px * _py, (IG_GFX_TEXTURE_FORMAT)_pfmt);
    }
    if (isIndexed((IG_GFX_TEXTURE_FORMAT)_pfmt)) {
        if (_pClut != 0) {
            return _pClut->scaleAlpha();
        }
    }
    return 1;
}
}
}

void igImage_MakeTiledCompressedFormat(const Gap::Gfx::igImage *self, ImageBlock16 *out) {
    int w;
    int h;
    ImageBlock16 *r0;
    ImageBlock16 *r1;
    int x;
    int y;
    long long t;
    long long u;
    w = self->getWidth() >> 2;
    h = self->getHeight() >> 2;
    r0 = (ImageBlock16 *)self->getData();
    r1 = r0 + w;
    for (y = 0; y < h; y += 2) {
        for (x = 0; x < w; x += 2) {
            /* matching construct: spelling grid — field-wise copies through two shared temporaries keep the ld/ld/sd/sd pairs */
            t = r0[0].a; u = r0[0].b; out[0].a = t; out[0].b = u;
            t = r0[1].a; u = r0[1].b; out[1].a = t; out[1].b = u;
            t = r1[0].b; u = r1[0].a; out[2].a = u; out[2].b = t;
            t = r1[1].b; u = r1[1].a; out[3].a = u; out[3].b = t;
            r0 += 2;
            r1 += 2;
            out += 4;
        }
        r0 += w;
        r1 += w;
    }
}

namespace Gap {
namespace Gfx {

/* Copies the image's pixels into GameCube tiles: blocks of 8 x 8, 8 x 4 or 4 x 4 pixels by depth, each block's
 * pixels stored together. A 32-bit pixel's high half goes to its block, the low half to the 32 bytes after it. A
 * compressed image has a routine of its own. */
void igImage::makeTiledFormat(const igImage *image, void *newdata)
{
    int bitsPerPixel;
    unsigned int blockWidth;
    unsigned int blockHeight;
    unsigned int nibblesPerPixel;
    unsigned char *pixels;
    unsigned int blockY;
    unsigned int blockX;
    if (image->_compressed) {
        igImage_MakeTiledCompressedFormat(image, (ImageBlock16 *)newdata);
        return;
    }
    bitsPerPixel = image->getTotalBitsPerPixel();
    switch (bitsPerPixel) {
    case 4:
        blockHeight = 8;
        blockWidth = 8;
        nibblesPerPixel = 1;
        break;
    case 8:
        blockHeight = 4;
        blockWidth = 8;
        nibblesPerPixel = 2;
        break;
    case 16:
        blockHeight = 4;
        blockWidth = 4;
        nibblesPerPixel = 4;
        break;
    case 32:
        blockHeight = 4;
        blockWidth = 4;
        nibblesPerPixel = 8;
        break;
    default:
        return;
    }
    unsigned int rowPixels = image->_px;
    unsigned int columnPixels = image->_py;
    rowPixels = (rowPixels + blockWidth - 1) & ~(blockWidth - 1);
    columnPixels = (columnPixels + blockHeight - 1) & ~(blockHeight - 1);
    unsigned int blocksAcross = rowPixels / blockWidth;
    unsigned int blocksDown = columnPixels / blockHeight;
    pixels = (unsigned char *)image->_pImage;
    for (blockY = 0; blockY < blocksDown; blockY++) {
        for (blockX = 0; blockX < blocksAcross; blockX++) {
            unsigned char *block = (unsigned char *)newdata + (((blockX + blockY * blocksAcross) * blockWidth * blockHeight * nibblesPerPixel) >> 1);
            unsigned int x0 = blockX * blockWidth;
            unsigned int y0 = blockY * blockHeight;
            unsigned int y;
            unsigned int x;
            switch (bitsPerPixel) {
            case 4:
                for (y = 0; y < blockHeight; y++) {
                    for (x = 0; x < blockWidth; x += 2) {
                        block[(x + y * blockWidth) >> 1] = pixels[(x0 + x + rowPixels * (y0 + y)) >> 1];
                    }
                }
                break;
            case 8:
                for (y = 0; y < blockHeight; y++) {
                    for (x = 0; x < blockWidth; x++) {
                        block[y * blockWidth + x] = pixels[x0 + rowPixels * (y0 + y) + x];
                    }
                }
                break;
            case 16:
                for (y = 0; y < blockHeight; y++) {
                    for (x = 0; x < blockWidth; x++) {
                        *((unsigned short *)block + y * blockWidth + x) = ((unsigned short *)pixels)[x0 + x + rowPixels * (y0 + y)];
                    }
                }
                break;
            case 32:
                for (y = 0; y < blockHeight; y++) {
                    for (x = 0; x < blockWidth; x++) {
                        unsigned int pixel = ((unsigned int *)pixels)[x0 + x + rowPixels * (y0 + y)];
                        *((unsigned short *)block + y * blockWidth + x) = pixel >> 16;
                        /* matching construct: address variants — the low half is addressed through an integer */
                        *((unsigned short *)((unsigned int)block + 32) + y * blockWidth + x) = pixel;
                    }
                }
                break;
            }
        }
    }
}
}
}

namespace Gap {
namespace Gfx {

void igImageConvert::pal_8_To_pal_4(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    int i;
    unsigned int packed;

    for (i = 0; i < nSample - 1; i += 2) {
        packed = source[0] & 0xF;
        packed |= source[1] << 4;
        *dest++ = packed;
        source += 2;
    }
    if (i < nSample)
        *dest = (*source & 0xF) << 4;
}

void igImageConvert::alpha_8_To_luminance_8(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    if (dest != source) {
        memmove(dest, source, nSample);
    }
}

void igImageConvert::luminance_8_To_alpha_8(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    if (dest != source) {
        memmove(dest, source, nSample);
    }
}

/* matching construct: 24-variant sweep — statement and declaration order */
void igImageConvert::pal_4_To_pal_8(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    int i;
    unsigned int packed;

    dest = dest + nSample - 1;
    source = source + ((nSample + 1) >> 1) - 1;
    i = 0;
    if (nSample & 1) {
        *dest = ((unsigned int)*source >> 4) & 0xF;
        i++;
        source--;
        dest--;
    }
    for (; i < nSample; i += 2) {
        packed = *source;
        dest[0] = (packed >> 4) & 0xF;
        dest[-1] = packed & 0xF;
        source--;
        dest -= 2;
    }
}

IG_GFX_TEXTURE_FORMAT igImage::estimateUnpackedFmt2(IG_GFX_TEXTURE_FORMAT packed)
{
    int x = packed;
    switch (x) {
    default:
        switch (x) {
        case IG_GFX_TEXTURE_FORMAT_LA_44_8: return IG_GFX_TEXTURE_FORMAT_LA_88_16;
        case IG_GFX_TEXTURE_FORMAT_RGB_332_8: return IG_GFX_TEXTURE_FORMAT_RGB_888_24;
        case IG_GFX_TEXTURE_FORMAT_RGBA_2222_8: return IG_GFX_TEXTURE_FORMAT_RGBA_8888_32;
        case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16:
        case IG_GFX_TEXTURE_FORMAT_RGBA_5553_16: return IG_GFX_TEXTURE_FORMAT_RGBA_8888_32;
        case IG_GFX_TEXTURE_FORMAT_X_4: return IG_GFX_TEXTURE_FORMAT_X_8;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_RGB_565_16: return IG_GFX_TEXTURE_FORMAT_RGB_888_24;
    case IG_GFX_TEXTURE_FORMAT_RGBA_4444_16: return IG_GFX_TEXTURE_FORMAT_RGBA_8888_32;
    case IG_GFX_TEXTURE_FORMAT_RGBA_3328_16: return IG_GFX_TEXTURE_FORMAT_RGBA_8888_32;
    }
    if (isPacked((IG_GFX_TEXTURE_FORMAT)x)) {
        x = -1;
    }
    return (IG_GFX_TEXTURE_FORMAT)x;
}

void igImageLoader::setImageData(igImage *image, void *data)
{
    image->_pImage = (unsigned char *)data;
}

void igImageLoader::estimateImageSize(igImage *image, IG_GFX_TEXTURE_FORMAT format, unsigned int width, unsigned int height, int &imageSize, unsigned int &components, int &bytesPerRow)
{
    image->estimateImageSize(format, width, height, imageSize, components, bytesPerRow);
}

const char *igImageUtils::getExt(const char *path) {
    int n = strlen(path);

    while (n > 0) {
        n--;
        if (path[n] == 0x2E) {
            return path + n;
        }
    }
    return 0;
}

unsigned int igIndexArray::configure(unsigned int num, unsigned int usageFlags, IG_GFX_INDEX_DATA_SIZE dataSize, igVisualContext *context)
{
    unsigned int size;

    if (_indexData != 0) {
        return 0;
    }
    _numIndices = num;
    _dataSize = dataSize;
    _usageFlags = usageFlags;
    if (dataSize == IG_GFX_INDEX_SIZE_16_BIT) {
        size = _numIndices * 2;
    } else {
        size = _numIndices * 4;
    }
    if (_memPool == 0) {
        _memPool = (igMemoryPool *)getMemoryPool();
    }
    _indexData = (unsigned char *)((igMemoryPoolView *)_memPool.p)->Allocate(size);
    return size;
}

unsigned int igIndexArray::reconfigure(unsigned int num, unsigned int usageFlags, IG_GFX_INDEX_DATA_SIZE dataSize, igVisualContext *context)
{
    unsigned int count;
    unsigned int *oldIndices32;
    unsigned short *oldIndices16;
    unsigned int result;
    unsigned int i;
    unsigned int *indices32;
    unsigned short *indices16;

    count = _numIndices;
    count = (count < num) ? count : num;
    oldIndices32 = 0;
    oldIndices16 = 0;
    reset();
    if (dataSize == IG_GFX_INDEX_SIZE_16_BIT) {
        oldIndices16 = (unsigned short *)_indexData;
    } else {
        oldIndices32 = (unsigned int *)_indexData;
    }
    _indexData = 0;
    _numIndices = 0;
    result = configure(num, usageFlags, dataSize, context);
    if (oldIndices16 != 0) {
        if (dataSize == IG_GFX_INDEX_SIZE_16_BIT) {
            memcpy(_indexData, oldIndices16, count * 2);
        } else {
            indices32 = (unsigned int *)_indexData;
            for (i = 0; i < count; i++) {
                indices32[i] = oldIndices16[i];
            }
        }
        Memory_FreeBuffer(oldIndices16);
    } else {
        if (dataSize == IG_GFX_INDEX_SIZE_32_BIT) {
            memcpy(_indexData, oldIndices32, count * 4);
        } else {
            indices16 = (unsigned short *)_indexData;
            for (i = 0; i < count; i++) {
                indices16[i] = oldIndices32[i];
            }
        }
        Memory_FreeBuffer(oldIndices32);
    }
    cache();
    return result;
}

void igIndexArray::setIndex16(unsigned int indexNumber, unsigned short value)
{
    ((unsigned short *)_indexData)[indexNumber] = value;
}

void igIndexArray::setIndex32(unsigned int indexNumber, unsigned int value)
{
    ((unsigned int *)_indexData)[indexNumber] = value;
}

void igIndexArray::setIndex(unsigned int indexNumber, unsigned int value)
{
    switch (_dataSize) {
    case IG_GFX_INDEX_SIZE_32_BIT:
        setIndex32(indexNumber, value);
        break;
    case IG_GFX_INDEX_SIZE_16_BIT:
        setIndex16((unsigned short)indexNumber, value);
        break;
    }
}

unsigned short igIndexArray::getIndex16(unsigned int indexNumber)
{
    return ((unsigned short *)_indexData)[indexNumber];
}

unsigned int igIndexArray::getIndex32(unsigned int indexNumber)
{
    return ((unsigned int *)_indexData)[indexNumber];
}

unsigned int igIndexArray::getIndex(unsigned int indexNumber)
{
    switch (_dataSize) {
    case IG_GFX_INDEX_SIZE_32_BIT:
        return getIndex32(indexNumber);
    case IG_GFX_INDEX_SIZE_16_BIT:
        return getIndex16((unsigned short)indexNumber);
    default:
        return 0;
    }
}

/* arg1 is unused but must stay: the value arrives in the third parameter (a2), and a two-parameter
 * spelling would put it in a1. */
unsigned short *igIndexArray::getEditableIndices16(unsigned int editFlags, unsigned int startIndex, unsigned int num)
{
    return (unsigned short *)_indexData + startIndex;
}

unsigned int *igIndexArray::getEditableIndices32(unsigned int editFlags, unsigned int startIndex, unsigned int num)
{
    return (unsigned int *)_indexData + startIndex;
}

void igIndexArray::commitIndexEdits(unsigned short *indices, unsigned int commitFlags, unsigned int startIndex, unsigned int num) {

}

void igIndexArray::commitIndexEdits(unsigned int *indices, unsigned int commitFlags, unsigned int startIndex, unsigned int num) {

}
}
}

/* Clears `record`; the second corner's texture coordinates become (1, 1). */
void igParticleRecord_Reset(igParticleRecord *record) {
    record->position.set(0.0f, 0.0f, 0.0f);
    record->velocity.set(0.0f, 0.0f, 0.0f);
    record->acceleration.set(0.0f, 0.0f, 0.0f);
    record->color.set(0.0f, 0.0f, 0.0f, 0.0f);
    record->colorVelocity.set(0.0f, 0.0f, 0.0f, 0.0f);
    record->colorAcceleration.set(0.0f, 0.0f, 0.0f, 0.0f);
    record->size.set(0.0f, 0.0f);
    record->sizeVelocity.set(0.0f, 0.0f);
    record->sizeAcceleration.set(0.0f, 0.0f);
    record->textureCoord0.set(0.0f, 0.0f);
    record->textureCoord1.set(1.0f, 1.0f);
    record->rotation.set(0.0f, 0.0f, 0.0f);
    record->lifetime.set(0.0f, 0.0f);
}

