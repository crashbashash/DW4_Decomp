igMetaObject *ParticleInfo_GetMeta(void)
{
    return g_ParticleInfo_metaObject;
}

/* Runs the igObject base step, then (when `clearControls` is set) zeroes the particle control
 * data: `_points` (192 words) and `_numControls` (32 words). */
void ParticleInfo_resetFields(ParticleInfo *self, int clearControls) {
    Gap__Core__igObject__resetFields((igObject *)self, clearControls);
    if (clearControls != 0) {
        memset(self->_points, 0, sizeof(self->_points));
        memset(self->_numControls, 0, sizeof(self->_numControls));
    }
}

igMetaObject *beBaseInfoRamTimer_GetMeta(void)
{
    return g_beBaseInfoRamTimer_metaObject;
}

namespace Gap {
namespace Bec {

void beBinDataObject::userDestruct() {
    if (_dataBuffer != 0) {
        Memory_FreeBuffer((void *)_dataBuffer);
        _dataBuffer = 0;
    }
    Gap__Core__igObject__userDestruct((::beBinDataObject *)this);
}
}
}

igMetaObject *beCriAudio_GetMeta(void)
{
    return g_beCriAudio_metaObject;
}

igMetaObject *beFontImageList_GetMeta(void)
{
    return g_beFontImageList_metaObject;
}

igMetaObject *beHitLandModelTraversal_GetMeta(void)
{
    return g_beHitLandModelTraversal_metaObject;
}

namespace Gap {
namespace Bec {

void beLuaDataObject::userDestruct() {
    int buffer;

    buffer = _data;
    if (buffer != 0) {
        Memory_FreeBuffer((void *)buffer);
    }
    _data = 0;
    Gap__Core__igObject__userDestruct((::beLuaDataObject *)this);
}
}
}

igMetaObject *beModelCtrlInfoRideOn_GetMeta(void)
{
    return g_beModelCtrlInfoRideOn_metaObject;
}

void beModelCtrlInfoRideOn_Move(void)
{
}

igMetaObject *beModelCtrlInfoWork_GetMeta(void)
{
    return g_beModelCtrlInfoWork_metaObject;
}

int beModelCtrlSubComBase_Update(void)
{
    return 1;
}

void beModelCtrlSCHitBox_Stop(void)
{
}

igMetaObject *beLoadingNode_GetMeta(void)
{
    return g_beLoadingNode_metaObject;
}

igMetaObject *beNodeAnim_GetMeta(void)
{
    return g_beNodeAnim_metaObject;
}

namespace Gap {
namespace Bec {

void beNumVerData::userConstruct(int flag) {
    int i;
    void *allocator;
    Gap__Core__igObject__userConstruct((::igObject *)this);
    igMetaObject_CountInstances(((igObjectDispatchView *)this)->GetMeta(), 1);
    if (!(flag & 0xFF)) {
        i = 0;
        do {
            allocator = ((Gap::Core::igObject *)this)->getMemoryPool();
            allocator = (g_useOwnerAllocator != 0) ? allocator : ((void *)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1));
            {
                igSmartPointer< ::beNumVerInsideData> item((::beNumVerInsideData *)Gap::Bec::beNumVerInsideData::_instantiateFromPool((igMemoryPoolView *)allocator));
                ((Gap::Core::igObjectList *)_verDataList)->append((Gap::Core::igObject *)item.p);
            }
            i += 1;
        } while (i < 6);
    }
}
}
}

namespace Gap {
namespace Bec {

void beNumVerData::userDestruct() {
    igObjectList *list = (igObjectList *)(beNumVerInsideDataList *)_verDataList;

    if (list->getCount() > 0) {
        list->removeAll();
    }
    igMetaObject_CountInstances(((igObjectDispatchView *)this)->GetMeta(), 1);
    Gap__Core__igObject__userDestruct((::beNumVerData *)this);
}
}
}

namespace Gap {
namespace Bec {

void beSaveDataDeliver::userConstruct(int flag) {
    Gap__Core__igObject__userConstruct((::igObject *)this);
    igMetaObject_CountInstances(((igObjectDispatchView *)this)->GetMeta(), 1);
}

void beSaveDataDeliver::userDestruct() {
    int data;

    data = _data;
    if (data != 0) {
        Memory_FreeBuffer((void *)data);
    }
    _data = 0;
    _size = 0;
    igMetaObject_CountInstances(((igObjectDispatchView *)this)->GetMeta(), 1);
    Gap__Core__igObject__userDestruct((::beSaveDataDeliver *)this);
}

void beSvPlatDataGC::userConstruct(int flag) {
    Gap__Core__igObject__userConstruct((::igObject *)this);
    igMetaObject_CountInstances(((igObjectDispatchView *)this)->GetMeta(), 1);
}

void beSvPlatDataGC::userDestruct() {
    if (_banTplData != 0) {
        Memory_FreeBuffer((void *)_banTplData);
    }
    if (_iconTplData != 0) {
        Memory_FreeBuffer((void *)_iconTplData);
    }
    _banTplData = 0;
    _iconTplData = 0;
    igMetaObject_CountInstances(((igObjectDispatchView *)this)->GetMeta(), 1);
    Gap__Core__igObject__userDestruct((::beSvPlatDataGC *)this);
}

void beSvPs2McImage128k::userConstruct(int flag) {
    Gap__Core__igObject__userConstruct((::igObject *)this);
    igMetaObject_CountInstances(((igObjectDispatchView *)this)->GetMeta(), 1);
    if (!(flag & 0xFF)) {
        _data = (int)Memory_AllocateDefaultBuffer(0x20000);
    }
}

void beSvPs2McImage128k::userDestruct() {
    if (_data != 0) {
        Memory_FreeBuffer((void *)_data);
    }
    _data = 0;
    igMetaObject_CountInstances(((igObjectDispatchView *)this)->GetMeta(), 1);
    Gap__Core__igObject__userDestruct((::beSvPs2McImage128k *)this);
}

void beXboxImage24k::userConstruct(int flag) {
    Gap__Core__igObject__userConstruct((::igObject *)this);
    igMetaObject_CountInstances(((igObjectDispatchView *)this)->GetMeta(), 1);
    if (!(flag & 0xFF)) {
        _data = (int)Memory_AllocateDefaultBuffer(0x6000);
        _dataSize = 0x6000;
    }
}

void beXboxImage24k::userDestruct() {
    int data;

    data = _data;
    if (data != 0) {
        Memory_FreeBuffer((void *)data);
    }
    _data = 0;
    igMetaObject_CountInstances(((igObjectDispatchView *)this)->GetMeta(), 1);
    Gap__Core__igObject__userDestruct((::beXboxImage24k *)this);
}
}
}

igMetaObject *beTransformSync_GetMeta(void)
{
    return g_beTransformSync_metaObject;
}

void beTransformSync_SetMatrix(beTransformSync *self, const float *matrix) {
    int count;
    int index;
    int offset;

    igMatrix44f_Copy(self->_m, matrix);
    count = ((igObjectList *)self->_syncTransformList)->_count;
    index = 0;
    if (0 < count) {
        offset = 0;
        do {
            igTransformDispatchView *child = *(igTransformDispatchView **)((char *)((igObjectList *)self->_syncTransformList)->_data + offset);
            child->SetMatrix(matrix);
            index += 1;
            offset += 4;
        } while (index < count);
    }
}

igMetaObject *igModelViewMatrixBoneSelectList_GetMeta(void)
{
    return g_igModelViewMatrixBoneSelectListBec_metaObject;
}

igMetaObject *beWeaponAttachData_GetMeta(void)
{
    return g_beWeaponAttachData_metaObject;
}

igMetaObject *beWeaponAttachDataList_GetMeta(void)
{
    return g_beWeaponAttachDataList_metaObject;
}

igMetaObject *beFontImageList_GetElementMeta(void)
{
    return Gap::Bec::beFontImage::getClassMeta();
}

igMetaObject *beWeaponAttachDataList_GetElementMeta(void)
{
    return g_beWeaponAttachData_metaObject;
}

