/* A character is a rectangle of two triangles. */
enum { CHARACTER_TRIANGLES = 2, CHARACTER_VERTICES = 3 * CHARACTER_TRIANGLES };

/* The order igCharMetricsList is kept in. */
static int compareCharNumbers(const void *metrics1, const void *metrics2)
{
    return ((const igCharMetrics *)metrics1)->charNumber - ((const igCharMetrics *)metrics2)->charNumber;
}

namespace Gap {
namespace Gui {

int igBitmapFont::getCharTriangleCount(unsigned short c)
{
    if (getCharMetricsIndex(c) < 0)
        return 0;
    return CHARACTER_TRIANGLES;
}

float igBitmapFont::getCharWidth(unsigned short c)
{
    int index = getCharMetricsIndex(c);
    if (index < 0)
        return 0.0f;
    return _charMetricsList->get(index).step;
}

/* Writes the characters' rectangles into the vertex array, one behind the other on the base line, as far as there is room.
 * Characters the font does not have are left out. */
void igBitmapFont::rasterize(igVertexArray *va, const char *string)
{
    int vertexCount;
    int offset = 0;
    igVec2f position;
    position[1] = _baseLine;
    position[0] = 0.0f;
    vertexCount = va->_numVerts;
    const char *character = string;
    for (; *character != 0; character++) {
        int index = getCharMetricsIndex(*character);
        if (index >= 0) {
            if (offset + CHARACTER_VERTICES > vertexCount)
                break;
            const igCharMetrics &metrics = _charMetricsList->get(index);
            rasterizeChar(va, offset, position, metrics);
            offset += CHARACTER_VERTICES;
            position[0] += metrics.step;
        }
    }
}

/* The same for 16-bit characters. */
void igBitmapFont::rasterize(igVertexArray *va, const unsigned short *string)
{
    int vertexCount;
    int offset = 0;
    igVec2f position;
    position[1] = _baseLine;
    position[0] = 0.0f;
    vertexCount = va->_numVerts;
    const unsigned short *character = string;
    unsigned short code;
    for (; (code = *character) != 0; character++) {
        int index = getCharMetricsIndex(code);
        if (index >= 0) {
            /* A bug of the original: `>` as above is right. A string that fills the array loses its last character; beFont
             * makes its arrays for such strings one character larger. */
            if (offset + CHARACTER_VERTICES >= vertexCount)
                break;
            const igCharMetrics &metrics = _charMetricsList->get(index);
            rasterizeChar(va, offset, position, metrics);
            offset += CHARACTER_VERTICES;
            position[0] += metrics.step;
        }
    }
}

void igBitmapFont::rasterizeChar(igVertexArray *va, int offset, const igVec2f &position, const igCharMetrics &metrics)
{
    float minX = position[0];
    float minY = position[1];
    minX += metrics.offset[0];
    minY += metrics.offset[1];
    float maxX = minX + metrics.size[0];
    float maxY = minY + metrics.size[1];
    va->setPosition(offset, igVec3f(minX, minY, 0.0f));
    va->setPosition(offset + 1, igVec3f(maxX, maxY, 0.0f));
    va->setPosition(offset + 2, igVec3f(maxX, minY, 0.0f));
    va->setPosition(offset + 3, igVec3f(minX, minY, 0.0f));
    va->setPosition(offset + 4, igVec3f(minX, maxY, 0.0f));
    va->setPosition(offset + 5, igVec3f(maxX, maxY, 0.0f));
    va->setTextureCoord(0, offset, metrics.texCoordMin);
    va->setTextureCoord(0, offset + 1, metrics.texCoordMax);
    va->setTextureCoord(0, offset + 2, igVec2f(metrics.texCoordMax[0], metrics.texCoordMin[1]));
    va->setTextureCoord(0, offset + 3, metrics.texCoordMin);
    va->setTextureCoord(0, offset + 4, igVec2f(metrics.texCoordMin[0], metrics.texCoordMax[1]));
    va->setTextureCoord(0, offset + 5, metrics.texCoordMax);
}

int igBitmapFont::getCharMetricsIndex(unsigned short c)
{
    igCharMetrics key;
    key.charNumber = c;
    return _charMetricsList->sortedFind(key, compareCharNumbers);
}

void igBitmapFont::userResetFields(bool resetPersistent)
{
    igObject::userResetFields(resetPersistent);
    if (resetPersistent) {
        _attrList->append(_textureBind);
        igSmartPointer<igBlendStateAttr> blend = igBlendStateAttr::_instantiateRefFromPool(getMemoryPool());
        blend->setState(true);
        _attrList->append(blend);
        igSmartPointer<igTextureStateAttr> texture = igTextureStateAttr::_instantiateRefFromPool(getMemoryPool());
        texture->setState(true);
        _attrList->append(texture);
        _vertexFlags = 0x10001; /* an igVertexFormat with positions and one set of texture coordinates */
    }
}
}
}
