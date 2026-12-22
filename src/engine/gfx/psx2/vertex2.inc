namespace Gap {
namespace Gfx {

static void scaleAlpha(igSmartPointer<igUnsignedIntList> colors, igSmartPointer<igUnsignedIntList> converted, int alphaRange);

bool igPsx2VertexArray2::configure(IG_GFX_DRAW primitive, igIndexArray *indexArray, igPrimLengthArray *primLengthArray, igVisualContext *vc)
{
    if (_vertexStream == 0) {
        igSmartPointer<igVertexStream> stream = igVertexStream::_instantiateRefFromPool(getMemoryPool());
        _vertexStream = stream;
    }
    igVertexStream *vs = _vertexStream.p;
    if (vs->isConfigured()) {
        return true;
    }
    igSmartPointer<igVertexDataList> list = igVertexDataList::_instantiateRefFromPool(getMemoryPool());
    buildVertexDataList(list);
    if (primLengthArray != 0 && primLengthArray->_numStrips > 1 && !(primitive & IG_GFX_DRAW_DRAWMULTIPLE)) {
        switch (primitive) {
        case IG_GFX_DRAW_TRIANGLE_STRIP:
            primitive = (IG_GFX_DRAW)(IG_GFX_DRAW_DRAWMULTIPLE | IG_GFX_DRAW_MULTIPLE_TRIANGLE_STRIPS);
            break;
        case IG_GFX_DRAW_LINE_STRIP:
            primitive = (IG_GFX_DRAW)(IG_GFX_DRAW_DRAWMULTIPLE | IG_GFX_DRAW_MULTIPLE_LINE_STRIPS);
            break;
        case IG_GFX_DRAW_TRIANGLE_FAN:
            primitive = (IG_GFX_DRAW)(IG_GFX_DRAW_DRAWMULTIPLE | IG_GFX_DRAW_MULTIPLE_TRIANGLE_FANS);
            break;
        }
    }
    vs->setPrimitive(primitive);
    vc->setVertexArray(this, 0);
    return vs->configure(list, indexArray, primLengthArray, vc);
}

void igPsx2VertexArray2::releaseDefaults()
{
    reset();
}

void igPsx2VertexArray2::reset()
{
    if (_vertexStream != 0) {
        _vertexStream->reset();
    }
}
}
}

static inline igMemoryRefMetaField *castMemoryRefMetaField(igMetaField *field) {
    if (field != 0 && field->isOfType(igMemoryRefMetaField::getClassMeta()) != 0) {
        return (igMemoryRefMetaField *)field;
    }
    return 0;
}

namespace Gap {
namespace Gfx {

void igPsx2VertexStream::userRegister()
{
    igIGBResource->addAlignmentPair("DMABuffer_PS2", 0x10);
    castMemoryRefMetaField(_Meta->getMetaField("_dmaBuffer"))->setAlignmentType("DMABuffer_PS2");
}

void igPsx2VertexStream::userWriteFilePreProcess()
{
    if (_isConfigured) {
        if (_renderListHandle != 0 && (_accessMode == IG_VERTEX_ACCESS_WRITE_ONCE || _accessMode == IG_VERTEX_ACCESS_WRITE) && _dmaBuffer == 0) {
            _dmaBuffer = (unsigned char *)mallocAligned(p2GetDisplayListSize(_renderListHandle), 0x10);
            p2CopyDisplayListData(_renderListHandle, (char *)_dmaBuffer);
            _dmaBufferStruct = (unsigned char *)p2CopyDisplayList(_renderListHandle);
        }
    }
}

void igPsx2VertexStream::userPostLoad()
{
    igVertexStream::userPostLoad();
    if (_dmaBuffer != 0 && _dmaBufferStruct != 0) {
        _isConfigured = true;
        _renderListHandle = p2RebaseDisplayList((char *)_dmaBuffer, (p2DisplayList *)_dmaBufferStruct);
        _stream = p2GetDisplayListData(_renderListHandle);
    }
}

/* Takes the vertex data, index array and strip lengths of a vertex array. With the GS alpha scaling asked for, the
 * colour data is replaced by a copy whose alpha the GS reads as is. The stream is then compiled into a display
 * list, unless it is only read, or is indexed in the compile-all mode; when its blending has to be worked out at
 * draw time nothing is compiled and the result is false. */
bool igPsx2VertexStream::configure(igSmartPointer<igVertexDataList> vertexDataList, igIndexArray *indexArray, igPrimLengthArray *primLengthArray, igVisualContext *vc)
{
    _vertexDataList = vertexDataList;
    _isConfigured = true;
    _stream = 0;
    _renderListHandle = 0;
    vc->setIndexArray(indexArray);
    vc->setPrimLengthArray(primLengthArray);
    igVertexData *colorData = vertexDataList->findVertexData(IG_VERTEX_COMPONENT_COLOR);
    if (colorData != 0 && _scaleAlphaState) {
        int index = vertexDataList->find(colorData, 0);
        igUnsignedIntList *colors = 0;
        if (isListOf(componentList(colorData), igUnsignedIntList::getClassMeta())) {
            colors = (igUnsignedIntList *)componentList(colorData);
        } else if (isListOf(componentList(colorData), igVec4ucList::getClassMeta())) {
            colors = (igUnsignedIntList *)componentList(colorData);
        }
        int colorCount = colors->_count;
        igSmartPointer<igUnsignedIntList> scaled = igUnsignedIntList::_instantiateRefFromPool(getMemoryPool());
        scaled->setCount(colorCount);
        scaleAlpha(igSmartPointer<igUnsignedIntList>(colors, kRetainReference), scaled, 128);
        igSmartPointer<igVertexData> replacement = igVertexData::_instantiateRefFromPool(getMemoryPool());
        ::setVertexDataList(replacement, scaled);
        replacement->_componentType = IG_VERTEX_COMPONENT_COLOR;
        vertexDataList->append(replacement);
        ((igObjectList *)vertexDataList.p)->remove(index);
    }
    if (_accessMode == IG_VERTEX_ACCESS_READ || vc == 0 || (indexArray != 0 && _streamMode == IG_VERTEX_STREAM_COMPILE_ALL)) {
        return true;
    }
    bool fixedPointWeights = false;
    int blendState = ((igPsx2VisualContext *)vc)->prepareVertexStream(this, &fixedPointWeights);
    if (blendState == BLEND_STATE_RECOMPILE || blendState == BLEND_STATE_SOFTWARE) {
        return false;
    }
    int mode = _accessMode == IG_VERTEX_ACCESS_READ_WRITE ? 2 : 1;
    igVertexData *positions = vertexDataList->findVertexData(IG_VERTEX_COMPONENT_POSITION);
    unsigned int vertexCount = ((_primitive & IG_GFX_DRAW_DRAWMULTIPLE) && primLengthArray != 0) ? primLengthArray->_numStrips : ((igDataList *)componentList(positions))->_count / positions->_componentSize;
    unsigned int blendIndexSize = 0;
    igVertexData *blendIndices = vertexDataList->findVertexData(IG_VERTEX_COMPONENT_INDEX);
    if (blendIndices != 0) {
        if (isListOf(componentList(blendIndices), igUnsignedCharList::getClassMeta())) {
            blendIndexSize = blendIndices->_componentSize;
        } else if (isListOf(componentList(blendIndices), g_igVec3ucList_metaObject)) {
            blendIndexSize = 3;
        } else if (isListOf(componentList(blendIndices), igVec4ucList::getClassMeta())) {
            blendIndexSize = 4;
        }
        _blendMatrixCount = vc->getBlendingMatricesCount();
        _blendIndexCount = blendIndexSize;
    } else {
        _blendMatrixCount = 0;
        _blendIndexCount = 0;
    }
    _renderListHandle = p2BeginDisplayList(mode);
    ((igPsx2VisualContext *)vc)->drawVertexData(_vertexDataList, _primitive, vertexCount, 0, 0, fixedPointWeights);
    p2EndDisplayList();
    _vertexCountCompiled = vertexCount;
    IG_GFX_TEXTURE_COORD_SOURCE coordSource;
    int coordIndex;
    vc->getTextureStageCoordSource(0, coordSource, coordIndex);
    _textureCoordCompiled[0] = coordIndex;
    if (vc->getPixelPipelineMode() == IG_GFX_PIXEL_PIPELINE_MODE_PSX2_MULTISTAGE) {
        for (int pass = 1; pass < ((igPsx2VisualContext *)vc)->_bMultiPassNum; pass++) {
            vc->getTextureStageCoordSource(pass, coordSource, coordIndex);
            _textureCoordCompiled[pass] = coordIndex;
        }
        _multipassCompiled = ((igPsx2VisualContext *)vc)->_bMultiPassNum;
    } else {
        _multipassCompiled = 0;
    }
    _stream = p2GetDisplayListData(_renderListHandle);
    return true;
}

IG_GFX_PIXEL_PIPELINE_MODE igPsx2VisualContext::getPixelPipelineMode() const {
    return _pixelPipelineMode;
}
}
}

/* A colour with its alpha rescaled between the full 0-255 range and the GS's 0-128 range:
 * alphaRange 0x80 halves it, 0xFF doubles it back, anything else leaves the colour as it is. */
static inline unsigned int rescaleColorAlpha(unsigned int color, int alphaRange) {
    unsigned int carry;
    if (alphaRange == 0x80) {
        return (color & 0xFFFFFF) | (((color >> 1) & 0x7F000000) + (color & 0x01000000));
    }
    if (alphaRange == 0xFF) {
        carry = (color & 0x80000000) >> 7;
        return (color & 0xFFFFFF) | (carry + (((color & 0xFF000000) - carry) * 2));
    }
    return color;
}

namespace Gap {
namespace Gfx {

/* Stores each colour of `colors` into `converted` with its alpha rescaled to `alphaRange`. */
static void scaleAlpha(igSmartPointer<igUnsignedIntList> colors, igSmartPointer<igUnsignedIntList> converted, int alphaRange) {
    for (unsigned int i = 0; i < (unsigned int)colors->_count; i++) {
        converted->set(i, rescaleColorAlpha(colors->get(i), alphaRange));
    }
}

void igPsx2VertexStream::getEditableComponent(igComponentEditInfo2 &componentInfo)
{
    if (_accessMode == IG_VERTEX_ACCESS_READ_WRITE) {
        waitForSync();
    }
    if (!(_accessMode == IG_VERTEX_ACCESS_WRITE_ONCE || _accessMode == IG_VERTEX_ACCESS_WRITE)) {
        igSmartPointer<igVertexData> vertexData(_vertexDataList->findVertexData(componentInfo._componentType, componentInfo._componentIndex), kRetainReference);
        unsigned int componentSize = vertexData->_componentSize;
        unsigned int elementSize = vertexData->_data->getElementSize();
        unsigned int stride = elementSize * componentSize;
        componentInfo._componentData = (char *)vertexData->_data->_data + componentInfo._startIndex * stride;
        componentInfo._stride = stride;
        componentInfo._numComponents = vertexData->_data->_count - componentInfo._startIndex;
    }
    componentInfo._colorFormat = IG_MATH_COLORSPACE_FORMAT_RGBA;
}

void igPsx2VertexStream::reset()
{
    if (_isConfigured && getRawVertexStream() != 0) {
        p2ReleaseDisplayList(_renderListHandle);
        _stream = 0;
    } else {
        if (_syncSequence != 0) {
            waitForSync();
        }
        _stream = 0;
    }
    _renderListHandle = 0;
    if (_dmaBuffer != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_dmaBuffer);
        _dmaBuffer = 0;
    }
    if (_dmaBufferStruct != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_dmaBufferStruct);
        _dmaBufferStruct = 0;
    }
    igVertexStream::reset();
}

void igPsx2VertexStream::waitForSync()
{
    p2WaitDmaSequence(1, _syncSequence);
}
}
}
