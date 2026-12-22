namespace Gap {
namespace Gfx {

/* Sets the colour of what is drawn without vertex colours. Alpha is halved for the GS, for which 0x80 is opaque. */
void igPsx2VisualContext::setColor(const igVec4f &rgba) {
    unsigned int value = rgba.packColor();
    unsigned int alphaBits = ((value >> 1) & 0x7F000000) + (value & 0x01000000);
    unsigned int colorBits = value & 0xFFFFFF;
    /* A bug of the original: this counts nearly every colour as redundant; `_currentColor == (colorBits | alphaBits)` was meant. */
    int sameColor = _currentColor == colorBits;
    if ((sameColor | alphaBits) != 0) {
        g_redundantColorCount += 1;
    }
    _currentColor = colorBits | alphaBits;
    p2SetColour(_currentColor);
}

/* The same for a packed colour, with the same bug in the count. */
void igPsx2VisualContext::setColor(unsigned int abgr) {
    unsigned int alphaBits = ((abgr >> 1) & 0x7F000000) + (abgr & 0x01000000);
    unsigned int colorBits = abgr & 0xFFFFFF;
    int sameColor = _currentColor == colorBits;
    if ((sameColor | alphaBits) != 0) {
        g_redundantColorCount += 1;
    }
    _currentColor = colorBits | alphaBits;
    p2SetColour(_currentColor);
}

/* A bug of the original: the components come out in the wrong order, alpha first and red last. */
void igPsx2VisualContext::getColor(igVec4f &rgba) const {
    unsigned int component = (_currentColor >> 24) & 0xFF;
    float value = (float)component;

    rgba[0] = (1.0f / 128.0f) * value;
    component = (_currentColor >> 16) & 0xFF;
    value = (float)component;

    rgba[1] = (1.0f / 255.0f) * value;
    component = (_currentColor >> 8) & 0xFF;
    value = (float)component;

    rgba[2] = (1.0f / 255.0f) * value;
    component = _currentColor & 0xFF;
    value = (float)component;

    rgba[3] = (1.0f / 255.0f) * value;
}

unsigned int igPsx2VisualContext::getColor() const {
    return doubleColorAlpha(_currentColor);
}

void igPsx2VisualContext::setVertexMask(igVertexComponentFilter attr) {
    _vMask = attr;
}

igVertexComponentFilter igPsx2VisualContext::getVertexMask() const {
    return igVertexComponentFilter(_vMask);
}

void igPsx2VisualContext::setVertexArray(igVertexArray *vertexArray) {
    if (_pVertexArray == vertexArray) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_VERTEX_ARRAY) += 1;
    }
    _pVertexArray = (igPsx2VertexArray1_1 *)vertexArray;
    if (vertexArray != 0) {
        setVertexArray((igVertexArray2 *)0, 0);
    }
}

igVertexArray *igPsx2VisualContext::getVertexArray() const {
    return _pVertexArray;
}

void igPsx2VisualContext::setPrimLengthArray(igPrimLengthArray *lengthArray) {
    if (_pStripLengthArray == lengthArray) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_STRIP_LENGTH) += 1;
    }
    _pStripLengthArray = lengthArray;
}

igPrimLengthArray *igPsx2VisualContext::getPrimLengthArray() const {
    return _pStripLengthArray;
}

void igPsx2VisualContext::setIndexArray(igIndexArray *indexArray) {
    if (_pIndexArray == indexArray) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_INDEX_ARRAY) += 1;
    }
    _pIndexArray = indexArray;
}

igIndexArray *igPsx2VisualContext::getIndexArray() const {
    return _pIndexArray;
}
}
}

/* The second texture-coordinate stream, which sprites read; an indexed draw addresses it from the start. */
static inline const float *SpriteTexCoordArray(igPsx2VisualContext *vc, void **streams, int first) {
    int start = vc->_pIndexArray != 0 ? 0 : first;
    return streams[VERTEX_STREAM_TEXTURE_COORD + 1] != 0 ? (float *)streams[VERTEX_STREAM_TEXTURE_COORD + 1] + start * 2 : 0;
}

namespace Gap {
namespace Gfx {

void igPsx2VisualContext::draw(IG_GFX_DRAW primType, int numPrimitives, int offset) {
    if (_pVertexArray != 0) {
        void *positions = 0;
        void *normals = 0;
        int blendState = prepareVertexArray(&positions, &normals, -1, -1);
        beginDisplayList();
        switch (primType) {
        case IG_GFX_DRAW_POINTS:
            drawVertices(numPrimitives, offset, (float *)positions, (float *)normals, (DrawFunction)p2DrawPoints, 0);
            break;
        case IG_GFX_DRAW_LINES:
            drawVertices(numPrimitives * 2, offset, (float *)positions, (float *)normals, (DrawFunction)p2DrawLines, 0);
            break;
        case IG_GFX_DRAW_LINE_STRIP:
            drawVertices(numPrimitives + 1, offset, (float *)positions, (float *)normals, (DrawFunction)p2DrawLineStrip, 0);
            break;
        case IG_GFX_DRAW_TRIANGLES:
            drawVertices(numPrimitives * 3, offset, (float *)positions, (float *)normals, (DrawFunction)p2DrawTriangles, (DrawFunction)p2DrawIndexedTriangles);
            break;
        case IG_GFX_DRAW_TRIANGLE_STRIP:
            drawVertices(numPrimitives + 2, offset, (float *)positions, (float *)normals, (DrawFunction)p2DrawTriangleStrip, (DrawFunction)p2DrawIndexedTriangleStrip);
            break;
        case IG_GFX_DRAW_TRIANGLE_FAN:
            drawVertices(numPrimitives + 2, offset, (float *)positions, (float *)normals, (DrawFunction)p2DrawTriangleFan, (DrawFunction)p2DrawIndexedTriangleFan);
            break;
        default: {
            void **streams = _pVertexArray->_vdata;
            void *sizes = streams[VERTEX_STREAM_SPRITE_SIZE] != 0 ? streams[VERTEX_STREAM_SPRITE_SIZE] : 0;
            void *radians = streams[VERTEX_STREAM_SPRITE_RADIAN] != 0 ? streams[VERTEX_STREAM_SPRITE_RADIAN] : 0;
            p2SetTexCoordArray(1, SpriteTexCoordArray(this, streams, offset));
            p2SetSpriteRotationArray((const float *)radians);
            drawVertices(numPrimitives, offset, (float *)positions, (float *)sizes, (DrawFunction)p2DrawSprites, (DrawFunction)p2DrawIndexedSprites);
            break;
        }
        }
        if (blendState == BLEND_STATE_SOFTWARE) {
            igPsx2VertexArray1_1 *array = _pVertexArray;
            array->setWaitSequence(p2GetVif1WaitSequence());
        }
        endDisplayList();
        {
            igPsx2VertexArray1_1 *array = _pVertexArray;
            if (array->_usageFlags & IG_GFX_USAGE_UPDATE_AFTER_DRAW) {
                array->_lSequence = p2GetVif1WaitSequence();
            }
        }
    } else {
        drawVertexArray2(primType, numPrimitives, offset, 0);
    }
}

/* Draws `numStrips` strips or fans that stand one behind the other in the vertex array, with the lengths of the
 * length array from `primitiveOffset` on. Triangle strips without an index array go to the renderer in one call. */
void igPsx2VisualContext::drawMultiple(IG_GFX_DRAW_MULTIPLE stripType, int numStrips, int vertexOffset, int primitiveOffset) {
    int *lengths;
    int blendState, i, *texCoords, *colors;
    int *texCoordStream;
    igPsx2VertexArray1_1 *array;
    if (_pVertexArray != 0) {
        void *positions = 0;
        void *normals = 0;
        blendState = prepareVertexArray(&positions, &normals, -1, -1);
        beginDisplayList();
        lengths = (int *)(_pStripLengthArray->_lengthData + primitiveOffset * 4);
        switch (stripType) {
        case IG_GFX_DRAW_MULTIPLE_LINE_STRIPS:
            for (i = 0; i < numStrips; i++) {
                drawVertices(*lengths, vertexOffset, (float *)positions, (float *)normals, (DrawFunction)p2DrawLineStrip, 0);
                vertexOffset += *lengths;
                lengths++;
            }
            break;
        case IG_GFX_DRAW_MULTIPLE_TRIANGLE_FANS:
            for (i = 0; i < numStrips; i++) {
                drawVertices(*lengths, vertexOffset, (float *)positions, (float *)normals, (DrawFunction)p2DrawTriangleFan, (DrawFunction)p2DrawIndexedTriangleFan);
                vertexOffset += *lengths;
                lengths++;
            }
            break;
        case IG_GFX_DRAW_MULTIPLE_TRIANGLE_STRIPS:
            i = 0;
            if (_pIndexArray != 0) {
                for (; i < numStrips; i++) {
                    drawVertices(*lengths, vertexOffset, (float *)positions, (float *)normals, (DrawFunction)p2DrawTriangleStrip, (DrawFunction)p2DrawIndexedTriangleStrip);
                    vertexOffset += *lengths;
                    lengths++;
                }
            } else {
                void **streams = _pVertexArray->_vdata;
                int offset = _texCoordIndex[0] + VERTEX_STREAM_TEXTURE_COORD; texCoordStream = (int *)streams[offset];
                texCoords = 0;
                if (texCoordStream != 0) {
                    texCoords = (int *)((char *)texCoordStream + vertexOffset * sizeof(igVec2f));
                }
                colors = 0;
                if (streams[VERTEX_STREAM_COLOR] != 0) {
                    colors = (int *)streams[VERTEX_STREAM_COLOR] + vertexOffset;
                }
                setMultiPassTexCoordArrays(vertexOffset);
                offset = vertexOffset * sizeof(igVec3f);
                p2SetVertexArrays((float *)((char *)positions + offset), (float *)((char *)normals + offset), (unsigned int *)colors, (float *)texCoords);
                p2DrawTriangleStrips(numStrips, lengths);
            }
            break;
        }
        endDisplayList();
        if (blendState == BLEND_STATE_SOFTWARE) {
            array = _pVertexArray;
            array->setWaitSequence(p2GetVif1WaitSequence());
        }
        array = _pVertexArray;
        if (array->_usageFlags & IG_GFX_USAGE_UPDATE_AFTER_DRAW) {
            array->_lSequence = p2GetVif1WaitSequence();
        }
    } else {
        drawVertexArray2(stripType + IG_GFX_DRAW_DRAWMULTIPLE, numStrips, vertexOffset, primitiveOffset);
    }
}
}
}

/* The vertex array's colour and texture-coordinate streams for a draw starting at `first`; an indexed
 * draw addresses them from the start. */
static inline unsigned int *ColourArray(igPsx2VisualContext *vc, int first) {
    int start = first;
    if (vc->_pIndexArray != 0) start = 0;
    unsigned int *colours = (unsigned int *)vc->_pVertexArray->_vdata[VERTEX_STREAM_COLOR];
    return colours != 0 ? colours + start : 0;
}

static inline float *TexCoordArray(igPsx2VisualContext *vc, int unit, int first) {
    int start = vc->_pIndexArray != 0 ? 0 : first;
    int component = vc->_texCoordIndex[unit] + VERTEX_STREAM_TEXTURE_COORD;
    float *texCoords = (float *)vc->_pVertexArray->_vdata[component];
    return texCoords != 0 ? texCoords + start * 2 : 0;
}

namespace Gap {
namespace Gfx {

void igPsx2VisualContext::drawVertices(unsigned int count, int first, const float *positions, const float *normals, DrawFunction draw, DrawFunction drawIndexed) {
    unsigned int *colours = ColourArray(this, first);
    float *coords = TexCoordArray(this, 0, first);
    const float *normalArray;

    setMultiPassTexCoordArrays(first);
    if (_pIndexArray != 0) {
        unsigned short *indices = (unsigned short *)_pIndexArray->_indexData;
        p2SetVertexArrays(positions, normals, colours, coords);
        drawIndexed(count, indices + first);
        return;
    }
    if (normals == 0) {
        normalArray = 0;
    } else if (_pVertexArray->getVertexFormat().hasNormals()) {
        normalArray = normals + first * 3;
    } else if (_pVertexArray->getVertexFormat().getPointSpriteCoordCount() == 1) {
        normalArray = normals + first;
    } else if (_pVertexArray->getVertexFormat().getPointSpriteCoordCount() == 2) {
        normalArray = normals + first * 2;
    } else {
        normalArray = 0;
    }
    p2SetVertexArrays(positions + first * 3, normalArray, colours, coords);
    draw(count);
}
}
}

/* One stream of the context's vertex array. matching construct: the component reaches it by reference from a
 * read-only context, so the texture-coordinate offset is added to the index before the array is read;
 * written in place it is folded into the load (4 bytes less). */
static inline void *vertexStream(const igPsx2VisualContext *vc, const int &component) {
    return ((igVertexArray *)vc->_pVertexArray.p)->getRawVertexData()[component];
}

namespace Gap {
namespace Gfx {

/* Points each further multipass unit at the texture coordinates its pass reads. */
void igPsx2VisualContext::setMultiPassTexCoordArrays(int first) {
    if (_bMultiPassNum > 1 && _pixelPipelineMode == IG_GFX_PIXEL_PIPELINE_MODE_PSX2_MULTISTAGE) {
        for (int pass = 1; pass < _bMultiPassNum; pass++) {
            int start = _pIndexArray != 0 ? 0 : first;
            igVec2f *texCoords = (igVec2f *)vertexStream(this, _texCoordIndex[pass] + VERTEX_STREAM_TEXTURE_COORD);
            p2SetTexCoordArray(pass, texCoords != 0 ? texCoords[start].vec : 0);
        }
    }
}

bool igPsx2VisualContext::beginDraw() {
    if (_showFrameRate) {
        _frameStartTime = __floatdisf(_timer->getTimeAsLong());
    }
    StatisticsCapture *capture = _statisticCaptures;
    if (capture != 0) {
        while (capture != 0) {
            if (capture->active) {
                if (capture->startCapture == 0) {
                    p2GetStatistics(&capture->start);
                    capture->time = _timer->getTimeAsLong();
                }
                capture->startCapture = capture->startCapture - 1;
            }
            capture = capture->next;
        }
    }
    return true;
}

void igPsx2VisualContext::endDraw() {
    float frameTime = 0.0f;
    if (_showFrameRate) {
        frameTime = dptofp(_timer->getTimeAsDouble());
        _timer->reset();
    }
    p2EndFrame();
    p2SwapBuffers();
    if (_showFrameRate) {
        updateFrameRateDisplay(frameTime, frameTime - _frameStartTime);
        updatePrimitiveCountDisplay(frameTime);
        _primitiveCount = 0;
    }
    StatisticsCapture *capture = _statisticCaptures;
    if (capture != 0) {
        while (capture != 0) {
            if (capture->active && capture->startCapture == -capture->frameCount) {
                p2GetStatistics(&capture->end);
                capture->time = _timer->getTimeAsLong();
                printStatisticCapture(capture);
                capture->active = 0;
            }
            capture = capture->next;
        }
    }
}

void igPsx2VisualContext::flushDraw() {
    p2WaitFinishSequence(p2NewFinishSequence(1));
    p2SetSingleFrameLatency();
}

/* Blends the vertex positions on the CPU with VU0 and copies the colours, normals and texture coordinates to a new
 * array without weights. */
igVertexArray *igPsx2VisualContext::softwareBlendVertex(const igVertexArray *vertexArray)
{
    igVertexArray *blendedArray;
    int count;
    int j;
    int i;

    if (vertexArray != 0) {
        blendedArray = igVertexArray::_instantiateFromPool(getMemoryPool());
        igVertexFormat format(vertexArray->getVertexFormat());
        format.setBlendWeightCount(0);
        format.setBlendIndexCount(0);
        count = vertexArray->getCount();
        blendedArray->configure(format, count, vertexArray->getUsageFlags(), this);
        if (format.hasVertexColors()) {
            for (i = 0; i < count; i++) {
                blendedArray->setColor(i, vertexArray->getColor(i));
            }
        }
        if (format.hasNormals()) {
            for (i = 0; i < count; i++) {
                blendedArray->setNormal(i, *vertexArray->getNormal(i));
            }
        }
        for (j = 0; j < format.getTextureCoordCount(); j++) {
            for (i = 0; i < count; i++) {
                blendedArray->setTextureCoord(j, i, *vertexArray->getTextureCoord(j, i));
            }
        }
        int weightCount = vertexArray->getVertexFormat().getBlendWeightCount();
        for (j = 0; j < count; j++) {
            const igVec3f *position = vertexArray->getPosition(j);
            igVec3f blended = *position;
            /* The sum over the weights of weight * (position * matrix), in vf9. vf17 is the position, vf1 to vf4 are the
             * matrix's rows, vf8.x is the weight. */
            asm volatile {
                vmulx.xyzw vf9, vf0, vf0x
                mtsab position, 0
                lq a2, 0(position)
                lq a3, 16(position)
                qfsrv a2, a3, a2
                qmtc2 a2, vf17
            }
            for (i = 0; i < weightCount; i++) {
                int index = vertexArray->getBlendMatrixIndex(i, j);
                float weight = vertexArray->getWeight(i, j);
                const igMatrix44f *matrix = _blendMatrices + index;
                int weightBits;
                asm volatile {
                    mfc1 weightBits, weight
                    lqc2 vf1, 0(matrix)
                    lqc2 vf2, 16(matrix)
                    lqc2 vf3, 32(matrix)
                    lqc2 vf4, 48(matrix)
                    qmtc2 weightBits, vf8
                    vmulax.xyzw ACC, vf1, vf17x
                    vmadday.xyzw ACC, vf2, vf17y
                    vmaddaz.xyzw ACC, vf3, vf17z
                    vmaddw.xyzw vf25, vf4, vf0w
                    vmulx.xyzw vf25, vf25, vf8x
                    vadd.xyzw vf9, vf9, vf25
                }
            }
            /* A bug of the original: the sum is stored at the pointer's own address instead of through it, so
             * `blended` keeps the source position and y and z overwrite the format and the word past the frame. */
            float *result = blended.vec;
            float **target = &result;
            asm volatile {
                qmfc2 a2, vf9
                sw a2, 0(target)
                prot3w a2, a2
                sw a2, 4(target)
                prot3w a2, a2
                sw a2, 8(target)
            }
            blendedArray->setPosition(j, blended);
        }
        return blendedArray;
    }
    return 0;
}

/* Records the VIF1 wait sequence of a draw in the wait-sequence list, for the pair of blended arrays just used. */
void igPsx2VertexArray1_1::setWaitSequence(int sequence) {
    long long wait = sequence;
    int index = _lastArrayUsed;
    igPsx2LongList *list = _pWaitSeqList.p;
    if (list->_count != 0 && index >= 0 && index < list->_count) {
        ((long long *)list->_data)[index] = wait;
    }
}
}
}
