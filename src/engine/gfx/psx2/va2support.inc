/* Binds a component held as fixed-point numbers: one of the four lists of bytes and shorts. p2SetComponentLayout takes
 * whether they have a sign, the bits before the point and those behind it, together the 8 or 16 of a number. */
static inline void bindFixedPointList(int p2Component, igVertexData *component, igObject *list, void **data, bool &fixedPoint) {
    if (isListOf(list, igCharList::getClassMeta())) {
        p2SetComponentLayout(p2Component, 1, 7 - component->_componentFraction, component->_componentFraction);
        fixedPoint = true;
        *data = listData(list);
    } else if (isListOf(list, igUnsignedCharList::getClassMeta())) {
        p2SetComponentLayout(p2Component, 0, 8 - component->_componentFraction, component->_componentFraction);
        fixedPoint = true;
        *data = listData(list);
    } else if (isListOf(list, igShortList::getClassMeta())) {
        p2SetComponentLayout(p2Component, 1, 15 - component->_componentFraction, component->_componentFraction);
        fixedPoint = true;
        *data = listData(list);
    } else if (isListOf(list, igUnsignedShortList::getClassMeta())) {
        p2SetComponentLayout(p2Component, 0, 16 - component->_componentFraction, component->_componentFraction);
        fixedPoint = true;
        *data = listData(list);
    }
}

/* The same where nobody asks whether the component is fixed-point. */
static inline void bindFixedPointList(int p2Component, igVertexData *component, igObject *list, void **data) {
    if (isListOf(list, igCharList::getClassMeta())) {
        int fraction = component->_componentFraction;
        p2SetComponentLayout(p2Component, 1, 7 - fraction, fraction);
        *data = listData(list);
    } else if (isListOf(list, igUnsignedCharList::getClassMeta())) {
        int fraction = component->_componentFraction;
        p2SetComponentLayout(p2Component, 0, 8 - fraction, fraction);
        *data = listData(list);
    } else if (isListOf(list, igShortList::getClassMeta())) {
        int fraction = component->_componentFraction;
        p2SetComponentLayout(p2Component, 1, 15 - fraction, fraction);
        *data = listData(list);
    } else if (isListOf(list, igUnsignedShortList::getClassMeta())) {
        int fraction = component->_componentFraction;
        p2SetComponentLayout(p2Component, 0, 16 - fraction, fraction);
        *data = listData(list);
    }
}

namespace Gap {
namespace Gfx {

void igPsx2VisualContext::setVertexArray(igVertexArray2 *va, unsigned int stream) {
    _vertexArray2[stream] = va;
    if (va != 0) {
        setVertexArray((igVertexArray *)0);
    }
}

/* Binds the position, normal, colour and texture-coordinate components of `vertexData` for drawing and
 * returns their base addresses through the four out pointers (zero for an absent optional stream).
 * Float streams (igVec3fList / igVec2fList) bind as they are; char/short streams set a fixed-point
 * component layout from the entry's shift, which the return value reports. Without an index
 * array the streams are advanced to `firstVertex`. */
bool igPsx2VisualContext::bindVertexData(igVertexDataList *vertexData, int firstVertex, void **positions, void **normals, void **colors, void **texCoords) {
    bool integerFormat = false;

    igVertexData *entry = vertexData->findVertexData(igVertexData::IG_VERTEX_COMPONENT_POSITION);
    igObject *source = igVec3fList::dynamicCast(componentList(entry));
    if (source != 0) {
        *positions = listData(source);
        p2SetComponentLayout(P2_COMPONENT_POSITION, 0, 0, 0);
    } else {
        source = componentList(entry);
        bindFixedPointList(P2_COMPONENT_POSITION, entry, source, positions, integerFormat);
    }
    entry = vertexData->findVertexData(igVertexData::IG_VERTEX_COMPONENT_NORMAL);
    if (entry != 0) {
        igObject *floatList = igVec3fList::dynamicCast(componentList(entry));
        if (floatList != 0) {
            *normals = listData(floatList);
            p2SetComponentLayout(P2_COMPONENT_NORMAL, 0, 0, 0);
        } else {
            igObject *other = componentList(entry);
            bindFixedPointList(P2_COMPONENT_NORMAL, entry, other, normals, integerFormat);
        }
    } else {
        *normals = 0;
    }
    entry = vertexData->findVertexData(igVertexData::IG_VERTEX_COMPONENT_COLOR);
    if (entry != 0) {
        if (isListOf(componentList(entry), igUnsignedIntList::getClassMeta())) {
            *colors = listData(componentList(entry));
        } else if (isListOf(componentList(entry), igVec4ucList::getClassMeta())) {
            *colors = listData(componentList(entry));
        }
    } else {
        *colors = 0;
    }
    entry = vertexData->findVertexData(igVertexData::IG_VERTEX_COMPONENT_TEXCOORD, _texCoordIndex[0]);
    if (entry != 0) {
        igObject *floatList = igVec2fList::dynamicCast(componentList(entry));
        if (floatList != 0) {
            *texCoords = listData(floatList);
            p2SetComponentLayout(P2_COMPONENT_TEXCOORD, 0, 0, 0);
        } else {
            source = componentList(entry);
            bindFixedPointList(P2_COMPONENT_TEXCOORD, entry, source, texCoords, integerFormat);
        }
    } else {
        *texCoords = 0;
    }
    if (_pIndexArray == 0) {
        *positions = (char *)*positions + firstVertex * sizeof(igVec3f);
        if (*normals != 0) *normals = (char *)*normals + firstVertex * sizeof(igVec3f);
        if (*colors != 0) *colors = (char *)*colors + firstVertex * sizeof(unsigned int);
        if (*texCoords != 0) *texCoords = (char *)*texCoords + firstVertex * sizeof(igVec2f);
    }
    return integerFormat;
}

/* The same for sprites: the sizes, and the second texture-coordinate set.
 * A bug of the original: of the fixed-point sizes only the signed bytes are reported as such, and like bindVertexData it advances
 * every stream by the size of floats. */
bool igPsx2VisualContext::bindSpriteData(igVertexDataList *vertexData, int firstVertex, void **spriteSizes, void **texCoords) {
    bool integerFormat = false;
    igVertexData *sizes = vertexData->findVertexData(igVertexData::IG_VERTEX_COMPONENT_SIZE);
    if (sizes != 0) {
        if (igFloatList::getClassMeta() == componentList(sizes)->getMeta()) {
            *spriteSizes = listData(componentList(sizes));
            p2SetComponentLayout(P2_COMPONENT_SPRITE_SIZE, 0, 0, 0);
        } else if (igVec2fList::getClassMeta() == componentList(sizes)->getMeta()) {
            *spriteSizes = listData(componentList(sizes));
            p2SetComponentLayout(P2_COMPONENT_SPRITE_SIZE, 0, 0, 0);
        } else {
            igObject *source = componentList(sizes);
            if (igCharList::getClassMeta() == source->getMeta()) {
                int fraction = sizes->_componentFraction;
                p2SetComponentLayout(P2_COMPONENT_SPRITE_SIZE, 1, 7 - fraction, fraction);
                integerFormat = true;
                *spriteSizes = listData(source);
            } else if (igUnsignedCharList::getClassMeta() == source->getMeta()) {
                int fraction = sizes->_componentFraction;
                p2SetComponentLayout(P2_COMPONENT_SPRITE_SIZE, 0, 8 - fraction, fraction);
                *spriteSizes = listData(source);
            } else if (igShortList::getClassMeta() == source->getMeta()) {
                int fraction = sizes->_componentFraction;
                p2SetComponentLayout(P2_COMPONENT_SPRITE_SIZE, 1, 15 - fraction, fraction);
                *spriteSizes = listData(source);
            } else if (igUnsignedShortList::getClassMeta() == source->getMeta()) {
                int fraction = sizes->_componentFraction;
                p2SetComponentLayout(P2_COMPONENT_SPRITE_SIZE, 0, 16 - fraction, fraction);
                *spriteSizes = listData(source);
            }
        }
    } else {
        *spriteSizes = 0;
    }
    igVertexData *coords = vertexData->findVertexData(igVertexData::IG_VERTEX_COMPONENT_TEXCOORD, 1);
    if (coords != 0) {
        igObject *floatList = igVec2fList::dynamicCast(componentList(coords));
        if (floatList != 0) {
            *texCoords = listData(floatList);
        } else {
            igObject *other = componentList(coords);
            bindFixedPointList(P2_COMPONENT_TEXCOORD, coords, other, texCoords);
        }
    } else {
        *texCoords = 0;
    }
    if (_pIndexArray == 0) {
        if (*spriteSizes != 0) *spriteSizes = (char *)*spriteSizes + firstVertex * sizeof(float);
        if (*texCoords != 0) *texCoords = (char *)*texCoords + firstVertex * sizeof(igVec2f);
    }
    return integerFormat;
}

/* The same for the texture coordinates of each further pass, handed to its p2 texture unit. */
void igPsx2VisualContext::bindMultiPassTexCoords(igVertexDataList *vertexData, int firstVertex) {
    if (_bMultiPassNum > 1 && _pixelPipelineMode == IG_GFX_PIXEL_PIPELINE_MODE_PSX2_MULTISTAGE) {
        for (int pass = 1; pass < _bMultiPassNum; pass++) {
            igVertexData *component = vertexData->findVertexData(igVertexData::IG_VERTEX_COMPONENT_TEXCOORD, _texCoordIndex[pass]);
            void *texCoords = 0;
            if (component != 0) {
                igObject *floatList = igVec2fList::dynamicCast(componentList(component));
                if (floatList != 0) {
                    texCoords = listData(floatList);
                } else {
                    igObject *list = componentList(component);
                    bindFixedPointList(P2_COMPONENT_TEXCOORD, component, list, &texCoords);
                }
                if (_pIndexArray == 0) {
                    texCoords = (char *)texCoords + firstVertex * sizeof(igVec2f);
                }
            }
            p2SetTexCoordArray(pass, (float *)texCoords);
        }
    }
}

/* Draws `count` vertices (or, for the DRAWMULTIPLE kinds, `count` strips) of the vertex data list straight
 * from its components, advancing to each strip's first vertex in turn; the sprite kind draws with the
 * size stream as normals and the second texture-coordinate stream. */
void igPsx2VisualContext::drawVertexData(igVertexDataList *vertexData, int primitive, int count, int firstVertex, int stripOffset, bool fixedPointWeights) {
    void *positions;
    void *normals;
    void *texCoords;
    void *spriteTexCoords;
    void *colors;
    int *stripLengths;
    int strip;
    int strip2;
    unsigned short *indices;

    igIndexArray *indexArray = _pIndexArray;
    if (indexArray != 0) {
        indices = (unsigned short *)indexArray->_indexData;
    } else {
        indices = 0;
    }
    int integerFormat = bindVertexData(vertexData, firstVertex, &positions, &normals, &colors, &texCoords) & 0xFF;
    bindMultiPassTexCoords(vertexData, firstVertex);
    if (integerFormat != 0 || fixedPointWeights) {
        p2EnableCapability(P2_CAP_FIXED_POINT);
    } else if (p2IsCapabilityEnabled(P2_CAP_FIXED_POINT) != 0) {
        p2DisableCapability(P2_CAP_FIXED_POINT);
    }
    switch (primitive) {
    case IG_GFX_DRAW_POINTS:
        p2SetVertexArrays((float *)positions, (float *)normals, (unsigned int *)colors, (float *)texCoords);
        p2DrawPoints(count);
        break;
    case IG_GFX_DRAW_LINES:
        p2SetVertexArrays((float *)positions, (float *)normals, (unsigned int *)colors, (float *)texCoords);
        p2DrawLines(count);
        break;
    case IG_GFX_DRAW_LINE_STRIP:
        p2SetVertexArrays((float *)positions, (float *)normals, (unsigned int *)colors, (float *)texCoords);
        p2DrawLineStrip(count);
        break;
    case IG_GFX_DRAW_TRIANGLES:
        p2SetVertexArrays((float *)positions, (float *)normals, (unsigned int *)colors, (float *)texCoords);
        if (indices == 0) {
            p2DrawTriangles(count);
        } else {
            p2DrawIndexedTriangles(count, indices + firstVertex);
        }
        break;
    case IG_GFX_DRAW_TRIANGLE_STRIP:
        p2SetVertexArrays((float *)positions, (float *)normals, (unsigned int *)colors, (float *)texCoords);
        if (indices == 0) {
            p2DrawTriangleStrip(count);
        } else {
            p2DrawIndexedTriangleStrip(count, indices + firstVertex);
        }
        break;
    case IG_GFX_DRAW_TRIANGLE_FAN:
        p2SetVertexArrays((float *)positions, (float *)normals, (unsigned int *)colors, (float *)texCoords);
        if (indices == 0) {
            p2DrawTriangleFan(count);
        } else {
            p2DrawIndexedTriangleFan(count, indices + firstVertex);
        }
        break;
    case DRAW_SPRITES:
        void *spriteSizes;
        if (bindSpriteData(vertexData, firstVertex, &spriteSizes, &spriteTexCoords) && integerFormat == 0) {
            p2EnableCapability(P2_CAP_FIXED_POINT);
        }
        p2SetTexCoordArray(1, (float *)spriteTexCoords);
        p2SetVertexArrays((float *)positions, (float *)spriteSizes, (unsigned int *)colors, (float *)texCoords);
        if (indices == 0) {
            p2DrawSprites(count);
        } else {
            p2DrawIndexedSprites(count, indices + firstVertex);
        }
        break;
    case IG_GFX_DRAW_DRAWMULTIPLE | IG_GFX_DRAW_MULTIPLE_LINE_STRIPS:
        stripLengths = (int *)_pStripLengthArray->_lengthData + stripOffset;
        for (strip = 0; strip < count; strip++) {
            p2SetVertexArrays((float *)positions, (float *)normals, (unsigned int *)colors, (float *)texCoords);
            p2DrawLineStrip(*stripLengths);
            firstVertex += *stripLengths;
            stripLengths += 1;
            bindVertexData(vertexData, firstVertex, &positions, &normals, &colors, &texCoords);
            bindMultiPassTexCoords(vertexData, firstVertex);
        }
        break;
    case IG_GFX_DRAW_DRAWMULTIPLE | IG_GFX_DRAW_MULTIPLE_TRIANGLE_FANS:
        stripLengths = (int *)_pStripLengthArray->_lengthData + stripOffset;
        for (strip2 = 0; strip2 < count; strip2++) {
            p2SetVertexArrays((float *)positions, (float *)normals, (unsigned int *)colors, (float *)texCoords);
            if (indices == 0) {
                p2DrawTriangleFan(*stripLengths);
            } else {
                p2DrawIndexedTriangleFan(*stripLengths, indices + firstVertex);
            }
            firstVertex += *stripLengths;
            stripLengths += 1;
            bindVertexData(vertexData, firstVertex, &positions, &normals, &colors, &texCoords);
            bindMultiPassTexCoords(vertexData, firstVertex);
        }
        break;
    case IG_GFX_DRAW_DRAWMULTIPLE | IG_GFX_DRAW_MULTIPLE_TRIANGLE_STRIPS:
        stripLengths = (int *)_pStripLengthArray->_lengthData + stripOffset;
        if (indices == 0) {
            p2SetVertexArrays((float *)positions, (float *)normals, (unsigned int *)colors, (float *)texCoords);
            p2DrawTriangleStrips(count, stripLengths);
        } else {
            for (strip2 = 0; strip2 < count; strip2++) {
                p2SetVertexArrays((float *)positions, (float *)normals, (unsigned int *)colors, (float *)texCoords);
                p2DrawIndexedTriangleStrip(*stripLengths, indices + firstVertex);
                firstVertex += *stripLengths;
                stripLengths += 1;
                bindVertexData(vertexData, firstVertex, &positions, &normals, &colors, &texCoords);
                bindMultiPassTexCoords(vertexData, firstVertex);
            }
        }
        break;
    }
}
}
}

/* The vertices a draw of `count` primitives reads; for the DRAWMULTIPLE kinds `count` itself, the number of strips, and
 * 0 for a kind it does not know. */
static inline unsigned int PrimitiveVertexCount(int primitive, unsigned int count) {
    switch (primitive) {
    case DRAW_SPRITES:
    case IG_GFX_DRAW_POINTS:
        return count;
    case IG_GFX_DRAW_LINES:
        return count * 2;
    case IG_GFX_DRAW_LINE_STRIP:
        return count + 1;
    case IG_GFX_DRAW_TRIANGLES:
        return count * 3;
    case IG_GFX_DRAW_TRIANGLE_STRIP:
    case IG_GFX_DRAW_TRIANGLE_FAN:
        return count + 2;
    case IG_GFX_DRAW_DRAWMULTIPLE | IG_GFX_DRAW_MULTIPLE_LINE_STRIPS:
    case IG_GFX_DRAW_DRAWMULTIPLE | IG_GFX_DRAW_MULTIPLE_TRIANGLE_FANS:
    case IG_GFX_DRAW_DRAWMULTIPLE | IG_GFX_DRAW_MULTIPLE_TRIANGLE_STRIPS:
        return count;
    default:
        return 0;
    }
}

namespace Gap {
namespace Gfx {

/* Draws the context's first vertex array through its PS2 vertex stream: configures the stream on first use, calls
 * the stream's compiled render list when it can (no software blending, the whole compiled range), and otherwise
 * draws the vertex data directly. A stream the CPU reads or writes back (read-write or read access) or one just
 * blended in software records the VIF1 wait sequence of the draw. */
void igPsx2VisualContext::drawVertexArray2(int primitive, unsigned int count, int vertexOffset, int primitiveOffset) {
    igPsx2VertexArray2 *array = (igPsx2VertexArray2 *)_vertexArray2[0].p;

    if (array->_vertexStream == 0 || !array->_vertexStream->isConfigured()) {
        array->configure((IG_GFX_DRAW)primitive, _pIndexArray, _pStripLengthArray, this);
    }
    igPsx2VertexStream *stream = (igPsx2VertexStream *)array->_vertexStream.p;
    bool useRenderList = stream->_renderListHandle != 0;
    bool fixedPointWeights = false;
    int blendState = prepareVertexStream(stream, &fixedPointWeights);
    count = PrimitiveVertexCount(primitive, count);
    bool sync = stream->getAccessMode() == igVertexStream::IG_VERTEX_ACCESS_READ_WRITE
        || stream->getAccessMode() == igVertexStream::IG_VERTEX_ACCESS_READ;
    if (blendState == BLEND_STATE_RECOMPILE || blendState == BLEND_STATE_SOFTWARE
        || (useRenderList && (vertexOffset != 0 || primitiveOffset != 0 || count != stream->_vertexCountCompiled))) {
        if (blendState == BLEND_STATE_SOFTWARE) {
            blendVertexStream(stream, count);
            sync = true;
        }
        useRenderList = false;
    }
    if (useRenderList) {
        p2CallDisplayList(stream->_renderListHandle);
    } else {
        drawVertexData(stream->_vertexDataList.p, primitive, count, vertexOffset, primitiveOffset, fixedPointWeights);
    }
    if (sync) {
        stream->_syncSequence = p2GetVif1WaitSequence();
    }
}
}
}
