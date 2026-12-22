#include "dw4/support/reflected.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/gfx/igComponentEditInfo.h"
#include "dw4/scenegraph/igFrustCullTraversal.h"
#include <math.h>

namespace Gap {
namespace Bec {

/* an igVec3fMetaField member read through the vector's const accessors */
static inline const igVec3f &vec3f(const igVec3f &field) { return field; }

bool beWaterPlain::isBoxVisible(const igVec3f &boxMin, const igVec3f &boxMax) {
    bool visible = false;
    igViewerParameters *parameters = ((igViewerSceneInfoManager *)_insight->getManagerByType(igViewerSceneInfoManager::getClassMeta()))->_parameters;
    igMatrix44f viewProjection;
    float *m = (float *)&viewProjection;
    const float *projection = parameters->_projectionMatrix.mat[0];
    m[0] = projection[0];
    m[1] = projection[1];
    m[2] = projection[2];
    m[3] = projection[3];
    m[4] = projection[4];
    m[5] = projection[5];
    m[6] = projection[6];
    m[7] = projection[7];
    m[8] = projection[8];
    m[9] = projection[9];
    m[10] = projection[10];
    m[11] = projection[11];
    m[12] = projection[12];
    m[13] = projection[13];
    m[14] = projection[14];
    m[15] = projection[15];
    viewProjection.multiply(parameters->_viewMatrix);
    switch (igFrustCullTraversal::testBox(boxMin, boxMax, viewProjection)) {
    case 1: case 3: case 4: case 5: visible = true; break;
    case 2: break;
    }
    return visible;
}

/* One step of the wave equation: writes the next heights over `previousHeights`, and into the vertex array
 * with the normals they make. */
/* The value at one place of the list, read by value. */
static inline float listFloat(igFloatList *list, int i) { return list->get(i); }

void beWaterPlain::stepWaves(beWaterPlainInfoRam *ram, igFloatList *heights, igFloatList *previousHeights) {
    igComponentEditInfo positions;
    igComponentEditInfo normals;
    {
        igVertexArray *vertices = ram->_vertexArray;
        positions._componentType.setType(IG_GFX_POSITION);
        positions._startIndex = 0;
        positions._numComponents = vertices->_numVerts;
        normals._componentType.setType(IG_GFX_NORMAL);
        normals._startIndex = 0;
        normals._numComponents = vertices->_numVerts;
        vertices->getEditableComponent(&positions, 0);
        vertices->getEditableComponent(&normals, 0);
    }
    int width = ram->_mapWidth;
    int height = ram->_mapHeight;
    int lastRow = height - 1;
    int lastColumn = width - 1;
    for (int y = 1; y < lastRow; y++) {
        for (int x = 1; x < lastColumn; x++) {
            int index = y * width + x;
            float damping = listFloat(ram->_dampeningGrid.p, index);
            if (damping == 0.0f) continue;
            float left, right, below, above;
            int i = index - 1;
            if (i >= 0) {
                if (listFloat(ram->_dampeningGrid.p, i) == 0.0f) left = ram->_defaultY;
                else left = listFloat(heights, ram->_dplist2VertexNO.p->get(i));
            } else left = ram->_defaultY;
            i = index + 1;
            if (i < ram->_dplist2VertexNO.p->_count) {
                if (listFloat(ram->_dampeningGrid.p, i) == 0.0f) right = ram->_defaultY;
                else right = listFloat(heights, ram->_dplist2VertexNO.p->get(i));
            } else right = ram->_defaultY;
            i = index + width;
            if (i < ram->_dplist2VertexNO.p->_count) {
                if (listFloat(ram->_dampeningGrid.p, i) == 0.0f) below = ram->_defaultY;
                else below = listFloat(heights, ram->_dplist2VertexNO.p->get(i));
            } else below = ram->_defaultY;
            i = index - width;
            if (i >= 0) {
                if (listFloat(ram->_dampeningGrid.p, i) == 0.0f) above = ram->_defaultY;
                else above = listFloat(heights, ram->_dplist2VertexNO.p->get(i));
            } else above = ram->_defaultY;
            int vertex = ram->_dplist2VertexNO.p->get(index);
            const float coefA = ram->_A;
            float next = coefA * (left + right + below + above) + ram->_B * listFloat(heights, vertex)
                          - listFloat(previousHeights, vertex);
            next = damping * next;
            float maxY = ram->_maxY;
            if (next > maxY) next = maxY;
            if (next < ram->_minY) next = ram->_minY;
            previousHeights->set(vertex, next);
            *(float *)((char *)positions._componentData + vertex * positions._stride + 4) = next;
            unsigned int normalStride = normals._stride;
            float cell = ram->_cellSize;
            float tangent[3];
            float bitangent[3];
            float px = (float)x * cell;
            float pz = (float)y * cell;
            tangent[0] = (float)(x + 1) * cell - (float)(x - 1) * cell;
            tangent[1] = right - left;
            tangent[2] = pz - pz;
            bitangent[0] = px - px;
            bitangent[1] = above - below;
            bitangent[2] = (float)(y - 1) * cell - (float)(y + 1) * cell;
            ((igVec3f *)tangent)->cross(*(igVec3f *)bitangent);
            float inverseLength = 1.0f / sqrtf(tangent[0] * tangent[0] + tangent[1] * tangent[1] + tangent[2] * tangent[2]);
            tangent[0] *= inverseLength;
            tangent[1] *= inverseLength;
            tangent[2] *= inverseLength;
            float *normal = (float *)((char *)normals._componentData + vertex * normalStride);
            normal[0] = tangent[0];
            normal[1] = tangent[1];
            normal[2] = tangent[2];
        }
    }
    igVertexArray *vertices = ram->_vertexArray;
    vertices->commitComponentEdits(positions, 0);
    vertices->commitComponentEdits(normals, 0);
}

void beWaterPlain::setHeightAtCell(beWaterPlainInfoRam *ram, igFloatList *heights, int width, int index, float height) {
    int vertex = ram->_dplist2VertexNO->get(index);
    if (vertex != -1) {
        heights->set(vertex, height);
    }
}

void beWaterPlain::splash(beWaterPlainInfoRam *ram, igFloatList *heights, const float *point, float amount) {
    int row = (int)((point[2] - vec3f(ram->_areaMin)[2] - ram->_pos.vec[2]) / ram->_cellSize);
    int column = (int)((point[0] - vec3f(ram->_areaMin)[0] - ram->_pos.vec[0]) / ram->_cellSize);
    int width = ram->_mapWidth;
    int index = column + row * width;
    igIntList *vertexNo = ram->_dplist2VertexNO;
    if (index < vertexNo->_count && vertexNo->get(index) != -1) {
        float factor = -2.0f;
        float y = point[1];
        if (!(ram->_pos.vec[1] + ram->_shallmin < y) && (ram->_pos.vec[1] + ram->_shallmax < y)) factor = ram->_shalldamp;
        else if (!(ram->_pos.vec[1] + ram->_deepmin < y) && (ram->_pos.vec[1] + ram->_deepmax < y)) factor = ram->_deepdamp;
        factor *= amount;
        setHeightAtCell(ram, heights, width, index, factor);
    }
}

bool beWaterPlain::isPointInWater(beWaterPlainInfoRam *ram, float *point) {
    bool inside = false;
    float margin = ram->_cellSize;
    float y = point[1];
    float originX = ram->_pos.vec[0];
    float minX = originX + (ram->_areaMin.vec[0] + margin);
    float maxX = originX + (vec3f(ram->_areaMax)[0] - margin);
    float minZ = ram->_pos.vec[2] + (ram->_areaMin.vec[2] + margin);
    float maxZ = ram->_pos.vec[2] + (vec3f(ram->_areaMax)[2] - margin);
    if ((!(ram->_pos.vec[1] + ram->_shallmin < y) && (ram->_pos.vec[1] + ram->_shallmax < y)) || (!(ram->_pos.vec[1] + ram->_deepmin < y) && (ram->_pos.vec[1] + ram->_deepmax < y))) {
        if (minX <= point[0] && !(maxX < point[0])) {
            if (minZ <= point[2] && !(maxZ < point[2])) inside = true;
        }
    }
    return inside;
}

static inline beWaterMoveData *nextSplash(beWaterMove *move, long long now) {
    beWaterMoveData *splash = 0;
    move->_elapseTime = now - move->_baseTime;
    if (!(move->_elapseTime < move->_maxTime)) {
        move->_baseTime = now;
        move->_elapseTime = move->_elapseTime - move->_maxTime;
        move->_targetData = 0;
    }
    beWaterMoveDataList *splashes = move->_dataList;
    int next = move->_targetData;
    if (next < splashes->getCount()) {
        beWaterMoveData *candidate = splashes->get(next);
        if (candidate->_time <= move->_elapseTime) {
            splash = candidate;
            move->_targetData = next + 1;
        }
    }
    return splash;
}

void beWaterPlain::simulate(beWaterPlainInfoRam *ram) {
    igSmartPointer<igFloatList> heights(ram->_gridLists->get(0), kRetainReference);
    igSmartPointer<igFloatList> previousHeights(ram->_gridLists->get(1), kRetainReference);
    for (int pass = 0; pass < 2; pass++) {
        int count;
        switch (pass) {
        case 0:
            _messenger->sendGroup("PLAYER", "GETMATRIX");
            count = _messenger->getMatrixCount();
            break;
        case 1:
            _messenger->sendGroup("ENEMY", "GETMATRIX");
            count = _messenger->getMatrixCount();
            break;
        default:
            count = 0;
        }
        for (int i = 0; i < count; i++) {
            float point[3];
            igMatrix44f matrix = _messenger->getMatrix(i);
            matrix.getTranslation(*(igVec3f *)point);
            if (isPointInWater(ram, point)) splash(ram, heights, point, 1.0f);
        }
    }
    if (ram->_waterMove != 0) {
        int i;
        long long now = _insight->_worldTime;
        beWaterMoveData *data = nextSplash(ram->_waterMove, now);
        if (data != 0) {
            for (i = 0; i < data->_posList->getCount(); i++) {
                float point[3];
                float x = data->_posList->get(i)[0];
                point[0] = x + ram->_pos.vec[0];
                float y = data->_posList->get(i)[1];
                point[1] = y + ram->_pos.vec[1];
                float z = data->_posList->get(i)[2];
                point[2] = z + ram->_pos.vec[2];
                if (isPointInWater(ram, point)) splash(ram, heights, point, data->_power);
            }
        }
    }
    stepWaves(ram, heights, previousHeights);
    ram->_gridLists->set(0, previousHeights);
    ram->_gridLists->set(1, heights);
}

static inline void fill(igFloatList *list, float value) { list->setAll(value); }

/* Puts the water back to rest. */
void beWaterPlain::flatten(beWaterPlainInfoRam *ram) {
    fill(ram->_gridLists->get(0), ram->_defaultY);
    fill(ram->_gridLists->get(1), ram->_defaultY);
    igVertexArray *vertices = ram->_vertexArray;
    igComponentEditInfo positions;
    positions._componentType.setType(IG_GFX_POSITION);
    positions._startIndex = 0;
    positions._numComponents = vertices->_numVerts;
    vertices->getEditableComponent(&positions, 0);
    unsigned int stride = positions._stride;
    for (int i = 0; i < (int)vertices->_numVerts; i++) *(float *)((char *)positions._componentData + i * stride + 4) = 0.0f;
    vertices->commitComponentEdits(positions, 0);
}

void beWaterPlain::prepare() {
}

static inline void restartMove(beWaterPlain *self, beWaterPlainInfoRam *ram) {
    beWaterMove *move = ram->_waterMove;
    if (move != 0) {
        move->_baseTime = self->_insight->_worldTime;
        move->_elapseTime = 0;
        move->_targetData = 0;
    }
}

static inline void setState(beBaseInfoRam *ram, int state) {
    ram->_st0 = state;
    ram->_st3 = 0;
    ram->_st2 = 0;
    ram->_st1 = 0;
}

void beWaterPlain::updateRam(beBaseInfoRam *baseRam) {
    beWaterPlainInfoRam *ram = (beWaterPlainInfoRam *)baseRam;
    igVec3f boxMin;
    igVec3f boxMax;
    long long now = _insight->_worldTime;
    boxMin[0] = ram->_pos[0] + vec3f(ram->_areaMin)[0];
    boxMin[1] = ram->_pos[1] - 1.0f;
    boxMin[2] = ram->_pos[2] + vec3f(ram->_areaMin)[2];
    boxMax[0] = ram->_pos[0] + vec3f(ram->_areaMax)[0];
    boxMax[1] = 1.0f + ram->_pos[1];
    boxMax[2] = ram->_pos[2] + vec3f(ram->_areaMax)[2];
    switch (ram->_st0) {
    case 0:
        flatten(ram);
        ram->_updateTime = now;
        if (isBoxVisible(boxMin, boxMax)) {
            restartMove(this, ram);
            setState(ram, 1);
        } else {
            setState(ram, 2);
        }
        break;
    case 1:
        if (!(now - ram->_updateTime < 16666665)) {
            ram->_updateTime = now;
            if (isBoxVisible(boxMin, boxMax)) {
                simulate(ram);
            } else {
                flatten(ram);
                setState(ram, 2);
            }
        }
        break;
    case 2:
        if (isBoxVisible(boxMin, boxMax)) {
            restartMove(this, ram);
            setState(ram, 1);
        }
        break;
    }
}

igMetaObject *beWaterPlain::getInfoMeta() {
    return beWaterPlainInfo::getClassMeta();
}

void beWaterPlain::onAddRam(beBaseInfoRam *ram) {
    _messenger->registerReceiver(ram, "WATERPLAIN", 0, -1);
}

bool beWaterPlain::onMessage(beBaseInfoRam *ram, beMessengerWork *work) {
    switch (_messenger->resolveEnumValue(getMessageMetaEnum(), work->_message)) {
    case MAKEWAVE:
        if (_messenger->getVec3Count() > 0 && ram->_st0 == 1) {
            igVec3f pos = _messenger->getVec3(0);
            if (isPointInWater((beWaterPlainInfoRam *)ram, pos.vec)) splash((beWaterPlainInfoRam *)ram, ((beWaterPlainInfoRam *)ram)->_gridLists->get(0), pos.vec, 1.0f);
        }
        break;
    default:
        return 0;
    }
    return 1;
}
}
}
