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
    return 2;
}

float igBitmapFont::getCharWidth(unsigned short c)
{
    int index = getCharMetricsIndex(c);
    if (index < 0)
        return 0.0f;
    return _charMetricsList->get(index).step;
}

void igBitmapFont::rasterize(igVertexArray *va, const char *string)
{
    igVec2f position;
    int vertexCount;
    int offset;
    const char *character;
    offset = 0;
    position[1] = _baseLine;
    position[0] = 0.0f;
    vertexCount = va->_numVerts;
    character = string;
    for (; *character != 0; character++) {
        int index = getCharMetricsIndex(*character);
        if (index >= 0) {
            if (offset + 6 > vertexCount)
                break;
            const igCharMetrics &c = _charMetricsList->get(index);
            rasterizeChar(va, offset, position, c);
            offset += 6;
            position[0] += c.step;
        }
    }
}

void igBitmapFont::rasterize(igVertexArray *va, const unsigned short *string)
{
    igVec2f position;
    int vertexCount;
    int offset;
    unsigned short code;
    const unsigned short *character;
    offset = 0;
    position[1] = _baseLine;
    position[0] = 0.0f;
    vertexCount = va->_numVerts;
    character = string;
    for (; (code = *character) != 0; character++) {
        int index = getCharMetricsIndex(code);
        if (index >= 0) {
            if (offset + 6 >= vertexCount)
                break;
            const igCharMetrics &c = _charMetricsList->get(index);
            rasterizeChar(va, offset, position, c);
            offset += 6;
            position[0] += c.step;
        }
    }
}

void igBitmapFont::rasterizeChar(igVertexArray *va, int offset, const igVec2f &position, const igCharMetrics &c)
{
    float x0 = position[0];
    float y0 = position[1];
    x0 += c.offset[0];
    y0 += c.offset[1];
    float x1 = x0 + c.size[0];
    float y1 = y0 + c.size[1];
    va->setPosition(offset, igVec3f(x0, y0, 0.0f));
    va->setPosition(offset + 1, igVec3f(x1, y1, 0.0f));
    va->setPosition(offset + 2, igVec3f(x1, y0, 0.0f));
    va->setPosition(offset + 3, igVec3f(x0, y0, 0.0f));
    va->setPosition(offset + 4, igVec3f(x0, y1, 0.0f));
    va->setPosition(offset + 5, igVec3f(x1, y1, 0.0f));
    va->setTextureCoord(0, offset, c.texCoordMin);
    va->setTextureCoord(0, offset + 1, c.texCoordMax);
    va->setTextureCoord(0, offset + 2, igVec2f(c.texCoordMax[0], c.texCoordMin[1]));
    va->setTextureCoord(0, offset + 3, c.texCoordMin);
    va->setTextureCoord(0, offset + 4, igVec2f(c.texCoordMin[0], c.texCoordMax[1]));
    va->setTextureCoord(0, offset + 5, c.texCoordMax);
}

int igBitmapFont::getCharMetricsIndex(unsigned short c)
{
    igCharMetrics key;
    key.charNumber = c;
    return _charMetricsList->sortedFind(key, compareCharNumbers);
}

void igBitmapFont::resetFields(int persistent)
{
    igObject::resetFields(persistent);
    if (persistent != 0) {
        _attrList->append(_textureBind);
        igSmartPointer<Gap::Attrs::igBlendStateAttr> blend(
            Gap::Attrs::igBlendStateAttr::_instantiateFromPool(getMemoryPool()));
        blend->setState(true);
        _attrList->append(blend);
        igSmartPointer<Gap::Attrs::igTextureStateAttr> texture(
            Gap::Attrs::igTextureStateAttr::_instantiateFromPool(getMemoryPool()));
        texture->setState(true);
        _attrList->append(texture);
        _vertexFlags = 0x10001;
    }
}
}
}

namespace Gap {
namespace Gui {

igMetaField *igBoxModel::k_children;

void igBoxModel::appendChild(igGuiComponent *child)
{
    insertChild(_children->getCount(), child);
}

void igBoxModel::insertChild(int i, igGuiComponent *child)
{
    child->setParent(_component);
    _children->insert(i, child);
    notifyAllViews(igNotifyEvent(igNotifyEvent::INSERT, k_children, i));
}

void igBoxComponent::appendChild(igGuiComponent *child)
{
    ((igBoxModel *)_model.p)->appendChild(child);
}
}
}
