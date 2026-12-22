namespace Gap {
namespace Gfx {

void igPsx2VisualContext::setVertexArray(igVertexArray2 *va, unsigned int stream) {
    _vertexArray2[stream] = va;
    if (va != 0) {
        setVertexArray((igVertexArray *)0);
    }
}
}
}

/* Binds the position, normal, colour and texture-coordinate components of `vertexData` for drawing and
 * returns their base addresses through the four out pointers (zero for an absent optional stream).
 * Float streams (igVec3fList / igVec2fList) bind as they are; char/short streams set a fixed-point
 * component layout from the entry's shift, which the return value reports. Without an index
 * array the streams are advanced to `firstVertex`. */

namespace Gap {
namespace Gfx {

bool igPsx2VisualContext::bindVertexData(igVertexDataList *vertexData, int firstVertex, int *positions, int *normals, int *colors, int *texCoords) {
    bool integerFormat = false;
    Gap::Gfx::igVertexData *entry;
    Gap::Core::igObject *source;
    Gap::Core::igObject *list;
    Gap::Core::igObject *floatList;
    Gap::Core::igObject *other;

    entry = igVertexDataList_FindVertexData(vertexData, IG_VERTEX_COMPONENT_POSITION, 0);
    source = (Gap::Core::igObject *)dw4_cast_or_null((char *)componentList(entry), &g_igVec3fList_metaObject);
    if (source != 0) {
        *positions = listData(source);
        p2SetComponentLayout(0, 0, 0, 0);
    } else {
        source = componentList(entry);
        if (isListOf(source, Gap::Core::igCharList::getClassMeta())) {
            p2SetComponentLayout(0, 1, 7 - entry->_componentFraction, entry->_componentFraction);
            integerFormat = true;
            *positions = listData(source);
        } else if (isListOf(source, Gap::Core::igUnsignedCharList::getClassMeta())) {
            p2SetComponentLayout(0, 0, 8 - entry->_componentFraction, entry->_componentFraction);
            integerFormat = true;
            *positions = listData(source);
        } else if (isListOf(source, Gap::Core::igShortList::getClassMeta())) {
            p2SetComponentLayout(0, 1, 15 - entry->_componentFraction, entry->_componentFraction);
            integerFormat = true;
            *positions = listData(source);
        } else if (isListOf(source, Gap::Core::igUnsignedShortList::getClassMeta())) {
            p2SetComponentLayout(0, 0, 16 - entry->_componentFraction, entry->_componentFraction);
            integerFormat = true;
            *positions = listData(source);
        }
    }
    entry = igVertexDataList_FindVertexData(vertexData, IG_VERTEX_COMPONENT_NORMAL, 0);
    if (entry != 0) {
        list = componentList(entry);
        if (list != 0 && list->isOfType(Gap::Math::igVec3fList::getClassMeta()) != 0) {
            floatList = list;
        } else {
            floatList = 0;
        }
        if (floatList != 0) {
            *normals = listData(floatList);
            p2SetComponentLayout(1, 0, 0, 0);
        } else {
            other = componentList(entry);
            if (isListOf(other, Gap::Core::igCharList::getClassMeta())) {
                p2SetComponentLayout(1, 1, 7 - entry->_componentFraction, entry->_componentFraction);
                integerFormat = true;
                *normals = listData(other);
            } else if (isListOf(other, Gap::Core::igUnsignedCharList::getClassMeta())) {
                p2SetComponentLayout(1, 0, 8 - entry->_componentFraction, entry->_componentFraction);
                integerFormat = true;
                *normals = listData(other);
            } else if (isListOf(other, Gap::Core::igShortList::getClassMeta())) {
                p2SetComponentLayout(1, 1, 15 - entry->_componentFraction, entry->_componentFraction);
                integerFormat = true;
                *normals = listData(other);
            } else if (isListOf(other, Gap::Core::igUnsignedShortList::getClassMeta())) {
                p2SetComponentLayout(1, 0, 16 - entry->_componentFraction, entry->_componentFraction);
                integerFormat = true;
                *normals = listData(other);
            }
        }
    } else {
        *normals = 0;
    }
    entry = igVertexDataList_FindVertexData(vertexData, IG_VERTEX_COMPONENT_COLOR, 0);
    if (entry != 0) {
        if (isListOf(componentList(entry), Gap::Core::igUnsignedIntList::getClassMeta())) {
            *colors = listData(componentList(entry));
        } else if (isListOf(componentList(entry), Gap::Math::igVec4ucList::getClassMeta())) {
            *colors = listData(componentList(entry));
        }
    } else {
        *colors = 0;
    }
    entry = igVertexDataList_FindVertexData(vertexData, IG_VERTEX_COMPONENT_TEXCOORD, _texCoordIndex[0]);
    if (entry != 0) {
        list = componentList(entry);
        if (list != 0 && list->isOfType(Gap::Math::igVec2fList::getClassMeta()) != 0) {
            floatList = list;
        } else {
            floatList = 0;
        }
        if (floatList != 0) {
            *texCoords = listData(floatList);
            p2SetComponentLayout(2, 0, 0, 0);
        } else {
            source = componentList(entry);
            if (isListOf(source, Gap::Core::igCharList::getClassMeta())) {
                p2SetComponentLayout(2, 1, 7 - entry->_componentFraction, entry->_componentFraction);
                integerFormat = true;
                *texCoords = listData(source);
            } else if (isListOf(source, Gap::Core::igUnsignedCharList::getClassMeta())) {
                p2SetComponentLayout(2, 0, 8 - entry->_componentFraction, entry->_componentFraction);
                integerFormat = true;
                *texCoords = listData(source);
            } else if (isListOf(source, Gap::Core::igShortList::getClassMeta())) {
                p2SetComponentLayout(2, 1, 15 - entry->_componentFraction, entry->_componentFraction);
                integerFormat = true;
                *texCoords = listData(source);
            } else if (isListOf(source, Gap::Core::igUnsignedShortList::getClassMeta())) {
                p2SetComponentLayout(2, 0, 16 - entry->_componentFraction, entry->_componentFraction);
                integerFormat = true;
                *texCoords = listData(source);
            }
        }
    } else {
        *texCoords = 0;
    }
    if (_pIndexArray == 0) {
        *positions = *positions + firstVertex * 12;
        if (*normals != 0) *normals = *normals + firstVertex * 12;
        if (*colors != 0) *colors = *colors + firstVertex * 4;
        if (*texCoords != 0) *texCoords = *texCoords + firstVertex * 8;
    }
    return integerFormat;
}

/* The same for sprites: the sizes, and the second texture-coordinate set. */
bool igPsx2VisualContext::bindSpriteData(igVertexDataList *vertexData, int firstVertex, int *spriteSizes, int *texCoords) {
    igVertexData *coords;
    Gap::Core::igObject *list;
    Gap::Core::igObject *floatList;
    Gap::Core::igObject *other;
    bool integerFormat = false;
    igVertexData *sizes = igVertexDataList_FindVertexData(vertexData, IG_VERTEX_COMPONENT_SIZE, 0);
    if (sizes != 0) {
        if ((int)Gap::Core::igFloatList::getClassMeta() == (int)componentList(sizes)->getMeta()) {
            *spriteSizes = listData(componentList(sizes));
            p2SetComponentLayout(4, 0, 0, 0);
        } else if ((int)Gap::Math::igVec2fList::getClassMeta() == (int)componentList(sizes)->getMeta()) {
            *spriteSizes = listData(componentList(sizes));
            p2SetComponentLayout(4, 0, 0, 0);
        } else {
            Gap::Core::igObject *source = componentList(sizes);
            if (Gap::Core::igCharList::getClassMeta() == source->getMeta()) {
                int fraction = sizes->_componentFraction;
                p2SetComponentLayout(4, 1, 7 - fraction, fraction);
                integerFormat = true;
                *spriteSizes = listData(source);
            } else if (Gap::Core::igUnsignedCharList::getClassMeta() == source->getMeta()) {
                int fraction = sizes->_componentFraction;
                p2SetComponentLayout(4, 0, 8 - fraction, fraction);
                *spriteSizes = listData(source);
            } else if (Gap::Core::igShortList::getClassMeta() == source->getMeta()) {
                int fraction = sizes->_componentFraction;
                p2SetComponentLayout(4, 1, 15 - fraction, fraction);
                *spriteSizes = listData(source);
            } else if (Gap::Core::igUnsignedShortList::getClassMeta() == source->getMeta()) {
                int fraction = sizes->_componentFraction;
                p2SetComponentLayout(4, 0, 16 - fraction, fraction);
                *spriteSizes = listData(source);
            }
        }
    } else {
        *spriteSizes = 0;
    }
    coords = igVertexDataList_FindVertexData(vertexData, IG_VERTEX_COMPONENT_TEXCOORD, 1);
    if (coords != 0) {
        list = componentList(coords);
        if (list != 0 && list->isOfType(Gap::Math::igVec2fList::getClassMeta()) != 0) {
            floatList = list;
        } else {
            floatList = 0;
        }
        if (floatList != 0) {
            *texCoords = listData(floatList);
        } else {
            other = componentList(coords);
            if (Gap::Core::igCharList::getClassMeta() == other->getMeta()) {
                int fraction = coords->_componentFraction;
                p2SetComponentLayout(2, 1, 7 - fraction, fraction);
                *texCoords = listData(other);
            } else if (Gap::Core::igUnsignedCharList::getClassMeta() == other->getMeta()) {
                int fraction = coords->_componentFraction;
                p2SetComponentLayout(2, 0, 8 - fraction, fraction);
                *texCoords = listData(other);
            } else if (Gap::Core::igShortList::getClassMeta() == other->getMeta()) {
                int fraction = coords->_componentFraction;
                p2SetComponentLayout(2, 1, 15 - fraction, fraction);
                *texCoords = listData(other);
            } else if (Gap::Core::igUnsignedShortList::getClassMeta() == other->getMeta()) {
                int fraction = coords->_componentFraction;
                p2SetComponentLayout(2, 0, 16 - fraction, fraction);
                *texCoords = listData(other);
            }
        }
    } else {
        *texCoords = 0;
    }
    if (_pIndexArray == 0) {
        if (*spriteSizes != 0) *spriteSizes = *spriteSizes + firstVertex * 4;
        if (*texCoords != 0) *texCoords = *texCoords + firstVertex * 8;
    }
    return integerFormat;
}

/* The same for the texture coordinates of each further pass, handed to its p2 texture unit. */
void igPsx2VisualContext::bindMultiPassTexCoords(igVertexDataList *vertexData, int firstVertex) {
    int pass;
    igVertexData *component;
    int texCoords;
    Gap::Core::igObject *list;
    Gap::Core::igObject *floatList;

    if (_bMultiPassNum > 1 && _pixelPipelineMode == IG_GFX_PIXEL_PIPELINE_MODE_PSX2_MULTISTAGE) {
        for (pass = 1; pass < _bMultiPassNum; pass++) {
            component = igVertexDataList_FindVertexData(vertexData, IG_VERTEX_COMPONENT_TEXCOORD, _texCoordIndex[pass]);
            texCoords = 0;
            if (component != 0) {
                list = componentList(component);
                if (list != 0 && list->isOfType(Gap::Math::igVec2fList::getClassMeta()) != 0) {
                    floatList = list;
                } else {
                    floatList = 0;
                }
                if (floatList != 0) {
                    texCoords = listData(floatList);
                } else {
                    list = componentList(component);
                    if (g_igCharList_metaObject == list->getMeta()) {
                        p2SetComponentLayout(2, 1, 7 - component->_componentFraction, component->_componentFraction);
                        texCoords = listData(list);
                    } else if (g_igUnsignedCharList_metaObject == list->getMeta()) {
                        p2SetComponentLayout(2, 0, 8 - component->_componentFraction, component->_componentFraction);
                        texCoords = listData(list);
                    } else if (g_igShortList_metaObject == list->getMeta()) {
                        p2SetComponentLayout(2, 1, 15 - component->_componentFraction, component->_componentFraction);
                        texCoords = listData(list);
                    } else if (g_igUnsignedShortList_metaObject == list->getMeta()) {
                        p2SetComponentLayout(2, 0, 16 - component->_componentFraction, component->_componentFraction);
                        texCoords = listData(list);
                    }
                }
                if (_pIndexArray == 0) {
                    texCoords += firstVertex * 8;
                }
            }
            p2SetTexCoordArray(pass, (float *)texCoords);
        }
    }
}

/* Draws `count` primitives (or, for the DRAWMULTIPLE kinds, `count` strips) of the vertex data list straight
 * from its components, advancing to each strip's first vertex in turn; the sprite kind draws with the
 * size stream as normals and the second texture-coordinate stream. */
void igPsx2VisualContext::drawVertexData(igVertexDataList *vertexData, int primitive, int count, int firstVertex, int stripOffset, bool fixedPointWeights) {
    int positions;
    int normals;
    int texCoords;
    int spriteTexCoords;
    int colors;
    int spriteSizes;
    int *stripLengths;
    int strip;
    int strip2;
    int indices;
    int integerFormat;
    igIndexArray *indexArray;

    indexArray = _pIndexArray;
    if (indexArray != 0) {
        indices = (int)indexArray->_indexData;
    } else {
        indices = 0;
    }
    integerFormat = bindVertexData(vertexData, firstVertex, &positions, &normals, &colors, &texCoords) & 0xFF;
    bindMultiPassTexCoords(vertexData, firstVertex);
    if ((integerFormat != 0) || fixedPointWeights) {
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
            p2DrawIndexedTriangles(count, (unsigned short *)(indices + (firstVertex * 2)));
        }
        break;
    case IG_GFX_DRAW_TRIANGLE_STRIP:
        p2SetVertexArrays((float *)positions, (float *)normals, (unsigned int *)colors, (float *)texCoords);
        if (indices == 0) {
            p2DrawTriangleStrip(count);
        } else {
            p2DrawIndexedTriangleStrip(count, (unsigned short *)(indices + (firstVertex * 2)));
        }
        break;
    case IG_GFX_DRAW_TRIANGLE_FAN:
        p2SetVertexArrays((float *)positions, (float *)normals, (unsigned int *)colors, (float *)texCoords);
        if (indices == 0) {
            p2DrawTriangleFan(count);
        } else {
            p2DrawIndexedTriangleFan(count, (unsigned short *)(indices + (firstVertex * 2)));
        }
        break;
    case DRAW_SPRITES:
        if (bindSpriteData(vertexData, firstVertex, &spriteSizes, &spriteTexCoords) && (integerFormat == 0)) {
            p2EnableCapability(P2_CAP_FIXED_POINT);
        }
        p2SetTexCoordArray(1, (float *)spriteTexCoords);
        p2SetVertexArrays((float *)positions, (float *)spriteSizes, (unsigned int *)colors, (float *)texCoords);
        if (indices == 0) {
            p2DrawSprites(count);
        } else {
            p2DrawIndexedSprites(count, (unsigned short *)(indices + (firstVertex * 2)));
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
                p2DrawIndexedTriangleFan(*stripLengths, (unsigned short *)(indices + (firstVertex * 2)));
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
                p2DrawIndexedTriangleStrip(*stripLengths, (unsigned short *)(indices + (firstVertex * 2)));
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

/* The vertices a draw of `count` primitives reads. */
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
    igPsx2VertexStream *stream;
    bool useRenderList;
    bool fixedPointWeights;
    int blendState;
    bool sync;

    if (array->_vertexStream == 0 || !array->_vertexStream->isConfigured()) {
        array->configure((IG_GFX_DRAW)primitive, _pIndexArray, _pStripLengthArray, this);
    }
    stream = (igPsx2VertexStream *)array->_vertexStream.p;
    useRenderList = stream->_renderListHandle != 0;
    fixedPointWeights = false;
    blendState = prepareVertexStream(stream, &fixedPointWeights);
    count = PrimitiveVertexCount(primitive, count);
    sync = stream->getAccessMode() == igVertexStream::IG_VERTEX_ACCESS_READ_WRITE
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
        p2CallDisplayList((p2DisplayList *)stream->_renderListHandle);
    } else {
        drawVertexData((igVertexDataList *)stream->_vertexDataList.p, primitive, count, vertexOffset, primitiveOffset, fixedPointWeights);
    }
    if (sync) {
        stream->_syncSequence = p2GetVif1WaitSequence();
    }
}
}
}

