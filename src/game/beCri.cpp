/* beCri: the CRI sound controller. It owns the BGM and ambience stream handles and the pool of effect
 * handles (beCriHandle: a beCriAudio voice, a beCriVolume fade and the play id of the cue it plays),
 * plays, stops, fades and pauses them for beSound, transfers the sound banks (beCriSfpData) to the
 * sound IOP module, and installs the ADX file system. The file opens with the traversal callbacks of the
 * copy nodes beCopyModelCtrl2 and beCopyTransform. See docs/engine/sound-format.md. */
#include "dw4/support/reflected.h"
#include "dw4/core/igTDataList.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igTraversalView.h"
#include "dw4/game/beCopyModelCtrl2.h"
#include "dw4/game/beCopyTransform.h"
#include "dw4/game/beCri.h"
#include "dw4/game/beCriSfpData.h"
#include "dw4/game/beCriAcxData.h"
#include "dw4/game/beCriAudio.h"
#include "dw4/game/beCriFxInfo.h"
#include "dw4/game/beCriHandle.h"
#include "dw4/game/beCriVolume.h"
#include "dw4/game/beSystem.h"
#include "dw4/audio/igAdx.h"
#include "dw4/core/igDataLists.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igMemoryRefMetaField.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectSystem.h"
#include "dw4/core/igRegistry.h"
#include "dw4/core/igStringObj.h"
#include "dw4/scenegraph/igTraversal.h"
#include "dw4/scenegraph/igCommonTraversal.h"
#include <string.h>
#include "dw4/core/igFile.h"
#include "dw4/core/igResource.h"

#include "dw4/support/emptyString.h"
#include "dw4/cri/cri_sndf.h"
extern "C" {
int g_savedIgFileAbstractProxy;
SndfTables g_sfpPortSizes;
int g_sfpTransferState[32];
}

extern "C" {
int beCopyModelCtrl2_TraverseCallback(igCommonTraversal *traversal, beCopyModelCtrl2 *node);
int beCopyModelCtrl2_Traverse(beCopyModelCtrl2 *node, igCommonTraversal *traversal);
int beCopyTransform_TraverseCallback(igCommonTraversal *traversal, beCopyTransform *node);
int beCopyTransform_Traverse(beCopyTransform *node, igCommonTraversal *traversal);
int beCri_AdxFileProxy(void);
}

int beCopyModelCtrl2_TraverseCallback(igCommonTraversal *traversal, beCopyModelCtrl2 *node) {
    return beCopyModelCtrl2_Traverse(node, traversal);
}

/* Takes the source node's matrix and clock, pushes the composed model-view matrix and the clock as
 * attributes for the children, and pops both after them. */
int beCopyModelCtrl2_Traverse(beCopyModelCtrl2 *node, igCommonTraversal *traversal)
{
    igAttrStackManager *attrs;
    int timeIndex;
    float modelView[16];
    float identity[16];
    long long time;
    Gap::Sg::igModelViewMatrixAttrPool *matrixPool;
    Gap::Sg::igTimeAttrPool *timePool;
    Gap::Attrs::igModelViewMatrixAttr *matrixAttr;
    Gap::Attrs::igTimeAttr *timeAttr;
    igAttrStack *stack;
    int matrixIndex;
    int result;
    int attrId;
    short *matrixAttrIndex;
    short *matrixUnitID;
    short *timeAttrIndex;
    short *timeUnitID;
    int depth;

    attrs = (igAttrStackManager *)traversal->_attrStack;
    attrId = Gap::Attrs::igModelViewMatrixAttr::getClassMeta()->_id;
    stack = ((igAttrStack **)((igObjectList *)attrs->_attrStacks)->_data)[((int *)attrs->_attrStackIndexTable)[attrId]];
    igMatrix44f_CopyMatrix(node->_m, ((beModelCtrlNode2 *)node->_srcNode)->_m);
    time = ((beModelCtrlNode2 *)node->_srcNode)->_time;
    igMatrix44f_MakeIdentity(modelView);
    if (stack->_count != 0) {
        depth = stack->_count - 1;
        igMatrix44f_Multiply(modelView, node->_m, (const float *)((char *)((void **)stack->_data)[depth] + 12));
    } else {
        igMatrix44f_MakeIdentity(identity);
        igMatrix44f_Multiply(modelView, node->_m, identity);
    }
    matrixPool = (Gap::Sg::igModelViewMatrixAttrPool *)traversal->_matrixPool;
    matrixAttr = matrixPool->allocate();
    matrixAttr->setMatrix((const igMatrix44f &)modelView);
    timePool = (Gap::Sg::igTimeAttrPool *)traversal->_timePool;
    timeAttr = timePool->allocate();
    timeAttr->_time = time;
    ((igCommonTraversalDispatchView *)traversal)->pushTime(time);
    matrixAttrIndex = &matrixAttr->_cachedAttrIndex;
    matrixUnitID = &matrixAttr->_cachedUnitID;
    matrixIndex = *matrixUnitID + ((int *)attrs->_attrStackIndexTable)[*matrixAttrIndex];
    stack = ((igAttrStack **)((igObjectList *)attrs->_attrStacks)->_data)[matrixIndex];
    ((igTDataList<Gap::Attrs::igModelViewMatrixAttr *> *)stack)->append(matrixAttr);
    igAttrStackManager_MarkStackChanged(attrs, stack, matrixIndex);
    timeAttrIndex = &timeAttr->_cachedAttrIndex;
    timeUnitID = &timeAttr->_cachedUnitID;
    timeIndex = *timeUnitID + ((int *)attrs->_attrStackIndexTable)[*timeAttrIndex];
    stack = ((igAttrStack **)((igObjectList *)attrs->_attrStacks)->_data)[timeIndex];
    ((igTDataList<Gap::Attrs::igTimeAttr *> *)stack)->append(timeAttr);
    igAttrStackManager_MarkStackChanged(attrs, stack, timeIndex);
    result = Gap::Sg::igTraverseGroup((Gap::Sg::igTraversal *)traversal, (Gap::Sg::igNode *)node);
    ((Gap::Sg::igAttrStackManager *)attrs)->fastPopAttr(*timeUnitID + ((int *)attrs->_attrStackIndexTable)[*timeAttrIndex]);
    /* matching construct: the second pop stays open-coded; with the kit's fastPopAttr for both pops the
     * second one's instructions are scheduled differently. */
    PopAttr(attrs, *matrixUnitID + ((int *)attrs->_attrStackIndexTable)[*matrixAttrIndex]);
    ((igCommonTraversalDispatchView *)traversal)->popTime();
    if (result == 2) {
        return 2;
    }
    return 0;
}

void beCopyModelCtrl2_RegisterTraversal(void) {
    igMetaObject *meta = (igMetaObject *)Gap::Bec::beCopyModelCtrl2::getClassTypeSafe();
    Gap::Sg::igTraversal::_setFunction(Gap::Sg::igCommonTraversal::_getTraversalFunctions(), meta, (igTraversalFunction *)beCopyModelCtrl2_TraverseCallback);
}

int beCopyTransform_TraverseCallback(igCommonTraversal *traversal, beCopyTransform *node)
{
    return beCopyTransform_Traverse(node, traversal);
}

/* Takes the source transform's matrix and pushes the composed model-view matrix for the children. */
int beCopyTransform_Traverse(beCopyTransform *node, igCommonTraversal *traversal)
{
    igAttrStackManager *attrs;
    float modelView[16];
    float identity[16];
    Gap::Sg::igModelViewMatrixAttrPool *matrixPool;
    Gap::Attrs::igModelViewMatrixAttr *matrixAttr;
    igAttrStack *stack;
    int index;
    int result;
    int attrId;
    short *attrIndex;
    short *unitID;
    igAttrStack *matrices;
    int depth;

    attrs = (igAttrStackManager *)traversal->_attrStack;
    attrId = Gap::Attrs::igModelViewMatrixAttr::getClassMeta()->_id;
    matrices = ((igAttrStack **)((igObjectList *)attrs->_attrStacks)->_data)[((int *)attrs->_attrStackIndexTable)[attrId]];
    igMatrix44f_CopyMatrix(node->_m, ((igTransform *)node->_srcTransform)->_m);
    igMatrix44f_MakeIdentity(modelView);
    if (matrices->_count != 0) {
        depth = matrices->_count - 1;
        igMatrix44f_Multiply(modelView, node->_m, (const float *)((char *)((void **)matrices->_data)[depth] + 12));
    } else {
        igMatrix44f_MakeIdentity(identity);
        igMatrix44f_Multiply(modelView, node->_m, identity);
    }
    matrixPool = (Gap::Sg::igModelViewMatrixAttrPool *)traversal->_matrixPool;
    matrixAttr = matrixPool->allocate();
    matrixAttr->setMatrix((const igMatrix44f &)modelView);
    attrIndex = &matrixAttr->_cachedAttrIndex;
    unitID = &matrixAttr->_cachedUnitID;
    stack = (igAttrStack *)attrs->_attrStacks;
    index = *attrIndex;
    index = *unitID + ((int *)attrs->_attrStackIndexTable)[index];
    stack = ((igAttrStack **)stack->_data)[index];
    ((igTDataList<Gap::Attrs::igModelViewMatrixAttr *> *)stack)->append(matrixAttr);
    igAttrStackManager_MarkStackChanged(attrs, stack, index);
    result = Gap::Sg::igTraverseGroup((Gap::Sg::igTraversal *)traversal, (Gap::Sg::igNode *)node);
    ((Gap::Sg::igAttrStackManager *)attrs)->fastPopAttr(*unitID + ((int *)attrs->_attrStackIndexTable)[*attrIndex]);
    if (result == 2) {
        return 2;
    }
    return 0;
}

void beCopyTransform_RegisterTraversal(void) {
    igMetaObject *meta = (igMetaObject *)Gap::Bec::beCopyTransform::getClassTypeSafe();
    Gap::Sg::igTraversal::_setFunction(Gap::Sg::igCommonTraversal::_getTraversalFunctions(), meta, (igTraversalFunction *)beCopyTransform_TraverseCallback);
}

namespace Gap {
namespace Bec {

/* The memory pool for an object `owner` creates: its own, or the one behind `handle`. */
static inline igMemoryPoolView *poolFor(igObject *owner, const igMemoryPoolHandle &handle) {
    igMemoryPoolView *pool = owner->getMemoryPool();
    return g_useOwnerAllocator ? pool : Memory_GetAllocatorBySelector(handle);
}

/* Attach: registers with the insight, reads the IOP module path from the BECRUNTIME ini section (else
 * the CRI default for the library version), starts the ADX library on DVD media, and routes igFile
 * through igAdxFile. */
void beCri::registerToInsight() {
    int section;
    ::igRegistry *registry;
    _insight->schedule(this);
    registry = g_objectSystem->configRegistry;
    if (registry == 0) return;
    section = ((Gap::Core::igRegistry *)registry)->findSection("BECRUNTIME", 0);
    if (section == -1) return;
    int allocator = (int)((Gap::Core::igObject *)this)->getMemoryPool();
    allocator = g_useOwnerAllocator ? allocator : (int)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
    igSmartPointer<Gap::Core::igStringObj> path((Gap::Core::igStringObj *)Gap::Core::igStringObj::_instantiateFromPool((igMemoryPoolView *)allocator));
    if (!((Gap::Core::igRegistry *)registry)->getValue(section, "AdxModulePath", path, "", 0)) {
        if (strcmp("9.31s281", "9.18") == 0)
            path->set("C:/cri/ps2/iop/modules");
        else
            path->set("C:/usr/local/cri/mwlib/iop/drv");
    }
    Gap::igAdx::setModulePath(path->getBuffer());
    g_adxUseFileInfoCache = 1;
    Gap::igAdx::setHostRootPath(0);
    g_adxMediaMode = 2;
    Gap::igAdx::initialize(1);
    igMetaObject *file = Gap::Core::igFile::getClassMeta();
    g_savedIgFileAbstractProxy = file->_abstractProxy;
    file->_abstractProxy = (int)beCri_AdxFileProxy;
}
}
}

/* igFile's abstract proxy while the controller is attached: files open as igAdxFile. */
int beCri_AdxFileProxy(void) {
    return (int)Gap::igAdxFile::getClassMeta();
}

namespace Gap {
namespace Bec {

/* Detach: restores igFile's proxy and leaves the insight. */
void beCri::unRegisterFromInsight() {
    Gap::Core::igFile::getClassMeta()->_abstractProxy = g_savedIgFileAbstractProxy;
    _insight->unschedule(this);
}

/* Start: finds the beSystem, creates the BGM and ambience stream handles (two-channel ADX) and the
 * effect handles, and clears the sound-bank port tables. */
void beCri::begin() {
    _system = (beSystem *)_insight->getManagerByType(beSystem::getClassMeta());
    _hdBGM = beCriHandle::_instantiateRefFromPool(poolFor(this, kIGMemoryPoolHandleUser0));
    beCriAudio_Setup(_hdBGM->_audio, 2);
    _hdBGM->setName(0);
    _hdENV = beCriHandle::_instantiateRefFromPool(poolFor(this, kIGMemoryPoolHandleUser0));
    beCriAudio_Setup(_hdENV->_audio, 2);
    _hdENV->setName(0);
    createEffectVoices();
    _pauseOnetime = 0;
    for (int i = 0; i < 32; i++) {
        g_sfpPortSizes.tblSize[i] = 0;
        g_sfpPortSizes.pcmSize[i] = 0;
        g_sfpTransferState[i] = 0;
    }
}

/* Stop: stops every handle and releases the voices. */
void beCri::end() {
    stopGroup(5);
    beCriAudio_Release(_hdBGM->_audio);
    beCriAudio_Release(_hdENV->_audio);
    releaseEffectVoices();
}

/* Takes a beCriFxInfo into the effect list. */
bool beCri::appendInfo(igInfo *info) {
    if (beCriFxInfo::getClassMeta() == info->getMeta()) {
        _infoList->append(info);
        return 1;
    }
    return 0;
}

/* Reset: turns the effect off, empties the effect list and frees the sound banks. */
void beCri::removeAllInfos() {
    setFx("NONE");
    _infoList->removeAll();
    _infoList->setCapacity(0);
    freeSfpData(0);
}

/* Update, once a frame: while beSystem reports a disc error every playing handle is suspended, and
 * resumed once it clears; otherwise each playing handle's fade steps, and a handle whose voice has
 * stopped, or whose fade to silence has passed audibility, is stopped. The BGM and ambience handles
 * join the effect list for the walk. */
void beCri::update() {
    int i;
    int j;
    int k;
    int level;
    beCriHandle *handle;
    beCriAudio *audio;
    beCriHandle *t;
    beCriVolume *volume;
    Gap::igAdx::execServer(1);
    if (_execDvdErr > 0) {
        if (_system->_execDvdErr == 0) {
            _hdSEs->append(_hdBGM);
            _hdSEs->append(_hdENV);
            for (i = 0; i < _hdSEs->_count; i++) {
                t = _hdSEs->get(i);
                if (t->_playID != 0) beCriAudio_Resume(t->_audio);
            }
            _hdSEs->removeByValue(_hdBGM, 0);
            _hdSEs->removeByValue(_hdENV, 0);
            _execDvdErr = 0;
        }
    } else {
        if (_system->_execDvdErr > 0) {
            _hdSEs->append(_hdBGM);
            _hdSEs->append(_hdENV);
            for (j = 0; j < _hdSEs->_count; j++) {
                t = _hdSEs->get(j);
                if (t->_playID != 0) beCriAudio_Suspend(t->_audio);
            }
            _hdSEs->removeByValue(_hdBGM, 0);
            _hdSEs->removeByValue(_hdENV, 0);
            _execDvdErr = 1;
            return;
        }
        _hdSEs->append(_hdBGM);
        _hdSEs->append(_hdENV);
        for (k = 0; k < _hdSEs->_count; k++) {
            handle = _hdSEs->get(k);
            if (handle->_playID == 0) continue;
            audio = handle->_audio;
            volume = handle->_volume;
            switch (beCriAudio_GetStatus(audio)) {
            case 1:
                if (beCriAudio_IsPaused(audio) == 0) {
                    switch (volume->_isExec) {
                    case 3: /* a fade runs */
                        if (audio->_audioType == 3) {
                            level = beCriVolume_StepSndfLevel((::beCriVolume *)volume, _baseVolume);
                        } else {
                            level = beCriVolume_StepAdxLevel((::beCriVolume *)volume, _baseVolume);
                        }
                        beCriAudio_SetVolume(audio, level);
                        if (volume->_end == 0.0f) {
                            if (audio->_audioType == 3) {
                                if (level < 13) stopHandle(handle);
                            } else if (level < -209) {
                                stopHandle(handle);
                            }
                        }
                        break;
                    }
                }
                break;
            case -1:
            case 0:
                stopHandle(handle);
                break;
            }
        }
        _hdSEs->removeByValue(_hdBGM, 0);
        _hdSEs->removeByValue(_hdENV, 0);
    }
}

/* The effect handle a play of `kind` (1 an ADX voice, 0 a sound-bank voice) and `priority` takes: the
 * first idle capable handle, else the oldest capable handle whose priority is not above the request's,
 * which is stopped. */
int beCri::acquireVoice(unsigned char kind, short priority) {
    beCriHandle *handle; /* matching construct: declaration-order search — the handle and its audio declared before the lists */
    beCriAudio *audio;
    beCriHandleList *handles;
    beCriHandleList *list;
    beCriHandle *candidate;
    beCriAudio *candidateAudio;
    long long bestID;
    short bestPriority;
    int best;
    int i;
    handles = _hdSEs;
    for (i = 0, list = handles; i < list->_count; i++) {
        handle = list->get(i);
        audio = handle->_audio;
        if (!(kind == 1 && audio->_adxt == 0) && !(kind == 0 && audio->_sndf == 0)) {
            if (handle->_playID == 0) return i;
        }
        /* matching construct: hand search — the list re-read from self each iteration keeps the element address unreduced */
        list = _hdSEs;
    }
    bestID = _request;
    bestPriority = 0x7fff;
    for (i = 0, list = handles; i < list->_count; i++) {
        candidate = list->get(i);
        candidateAudio = candidate->_audio;
        if (!(kind == 1 && candidateAudio->_adxt == 0) && !(kind == 0 && candidateAudio->_sndf == 0)) {
            if (candidate->_priority <= priority && candidate->_playID < bestID && candidate->_priority <= bestPriority) {
                bestID = candidate->_playID;
                bestPriority = candidate->_priority;
                best = i;
            }
        }
        list = _hdSEs; /* matching construct: hand search — re-read as in the first scan */
    }
    /* the original never sets best to -1: with no handle to take, both lines use an unset value */
    if (best != -1) stopHandle(handles->get(best));
    return best;
}

/* Plays a music (type 1) or ambience (type 2) cue on its stream handle. While the handle's voice still
 * plays, a 10-frame fade-out is armed instead and 0 returned, so beSound retries. Returns the play id,
 * 0 when nothing started. */
long long beCri::playStream(igObjectList *names, beSoundData *cue) {
    beCriHandle *handle;
    beCriAudio *audio;
    beCriVolume *volume;
    const char *name;
    long long playID;
    if (cue->_memoryIdx != -1) return 0;
    handle = 0; audio = 0; volume = 0;
    switch (cue->_type) {
    case 4:
    case 3:
        return 0;
    case 1:
        handle = _hdBGM;
        audio = handle->_audio;
        volume = handle->_volume;
        break;
    case 2:
        handle = _hdENV;
        audio = handle->_audio;
        volume = handle->_volume;
        break;
    }
    if (beCriAudio_GetStatus(audio) == 1) {
        if (volume->_isExec == 0) beCriVolume_StartFade((::beCriVolume *)volume, _baseVolume, 1.0f, 0.0f, 10.0f);
        return 0;
    }
    volume->_max = cue->_volume;
    name = ((igNamedObject *)names->get(cue->_fnameIdx))->getName();
    beCriAudio_Pause(audio, 1);
    beCriAudio_SetVolume(audio, volume->_max + _baseVolume);
    if (beCriAudio_PlayFile(audio, name) & 0xff) {
        if (_pauseOnetime != 0) _pauseOnetime = 0; else beCriAudio_Pause(audio, 0);
        playID = _request + 1;
        _request = playID;
        handle->_playID = playID;
        handle->_type = cue->_type;
        name = cue->getName();
        handle->setName(name);
        return playID;
    }
    return 0;
}

/* Plays an effect cue on an effect handle: memory index -1 streams the named ADX file; otherwise the cue's
 * bank is found by name and plays from memory (ADX banks, data type 0) or through the sound IOP module
 * (sound banks, data type 1, once transferred). Returns the play id, 0 when nothing started, -1 without
 * effect handles. */
long long beCri::playEffect(igObjectList *names, beSoundData *cue) {
    beCriSfpData *memoryBank;
    beCriAudio *memoryAudio;
    unsigned char ok;
    beCriAudio *fileAudio;
    beCriHandle *handle;
    beCriVolume *fileVolume;
    int found;
    long long playID;
    int i;
    beCriVolume *memoryVolume;
    beCriAudio *sfpAudio;
    int index;
    const char *name;
    char *wanted;
    beCriSfpData *bank;
    if (_hdSEs->_count <= 0) return -1;
    switch (cue->_type) {
    case 1: return 0;
    case 2: return 0;
    default: break;
    }
    ok = 0;
    handle = 0;
    if (cue->_memoryIdx == -1) {
        index = acquireVoice(1, cue->_priority);
        if (index < 0 || index >= _hdSEs->_count) return 0;
        handle = _hdSEs->get(index);
        fileAudio = handle->_audio;
        fileVolume = handle->_volume;
        fileVolume->_max = cue->_volume;
        name = ((igNamedObject *)names->get(cue->_fnameIdx))->getName();
        fileAudio->_audioType = 1;
        beCriAudio_Pause(fileAudio, 1);
        beCriAudio_SetVolume(fileAudio, fileVolume->_max + _baseVolume);
        ok = beCriAudio_PlayFile(fileAudio, name);
        if (ok) {
            if (_pauseOnetime) _pauseOnetime = 0; else beCriAudio_Pause(fileAudio, 0);
        }
    } else {
        if (_lsBinObjs->_count <= 0) return 0;
        name = ((igNamedObject *)names->get(cue->_fnameIdx))->getName();
        igSmartPointer<Gap::Core::igStringObj> bankName((Gap::Core::igStringObj *)_system->_globalStrObj, kRetainReference);
        bankName->set(name);
        bankName->removePathFromFileName();
        bankName->toLower();
        found = -1;
        for (i = 0; i < _lsBinObjs->_count; i++) {
            bank = (beCriSfpData *)_lsBinObjs->get(i);
            name = bank->getName();
            if (strcmp(bankName->getBuffer(), name) == 0) { found = i; break; }
        }
        if (found == -1) {
            return 0;
        }
        switch (_dataType) {
        case 0:
            memoryBank = (beCriSfpData *)_lsBinObjs->get(found);
            if (memoryBank->_dataBuffer != 0) {
                index = acquireVoice(1, cue->_priority);
                if (index < 0 || index >= _hdSEs->_count) {
                    return 0;
                }
                handle = _hdSEs->get(index);
                memoryAudio = handle->_audio;
                memoryVolume = handle->_volume;
                memoryVolume->_max = cue->_volume;
                memoryAudio->_audioType = 2;
                beCriAudio_Pause(memoryAudio, 1);
                beCriAudio_SetVolume(memoryAudio, memoryVolume->_max + _baseVolume);
                ok = beCriAudio_PlayMemory(memoryAudio, (void *)memoryBank->_dataBuffer, cue->_memoryIdx);
                if (_pauseOnetime) _pauseOnetime = 0;
                beCriAudio_Pause(memoryAudio, 0);
            } else {
                return 0;
            }
            break;
        case 1:
            if (((beCriSfpData *)_lsBinObjs->get(found))->_isTransfer != 0) {
                index = acquireVoice(0, cue->_priority);
                if (index < 0 || index >= _hdSEs->_count) {
                    return 0;
                }
                handle = _hdSEs->get(index);
                sfpAudio = handle->_audio;
                handle->_volume->_max = cue->_volume;
                ok = beCriAudio_PlaySfp(sfpAudio, index, cue->_memoryIdx);
                if (ok) beCriAudio_SetVolume(sfpAudio, 127);
                if (_pauseOnetime) _pauseOnetime = 0;
            } else {
                return 0;
            }
            break;
        default:
            break;
        }
    }
    if (ok) {
        playID = _request + 1;
        _request = playID;
        handle->_playID = playID;
        handle->_type = cue->_type;
        name = cue->getName();
        handle->setName(name);
        handle->_priority = cue->_priority;
        return playID;
    }
    return 0;
}

/* Stops a handle's voice, silences it and clears the handle. */
void beCri::stopHandle(beCriHandle *handle) {
    beCriAudio *audio;
    beCriVolume *volume;

    audio = handle->_audio;
    volume = handle->_volume;
    handle->_playID = 0;
    handle->_type = 0;
    volume->_isExec = 0;
    volume->_max = 0;
    volume->_current = 0;
    volume->_sta = 0;
    volume->_end = 0;
    if (audio->_audioType == 3) {
        beCriAudio_SetVolume(audio, 0);
    } else {
        beCriAudio_SetVolume(audio, -999);
    }
    beCriAudio_Stop(audio);
    handle->setName(0);
}

/* Stops the handle playing `playID`. */
void beCri::stopByID(long long playID) {
    int i;
    beCriHandle *handle;

    handle = _hdBGM;
    if (playID == handle->_playID) {
        stopHandle(handle);
        return;
    }
    handle = _hdENV;
    if (playID == handle->_playID) {
        stopHandle(handle);
        return;
    }
    for (i = 0; i < _hdSEs->_count; i++) {
        handle = _hdSEs->get(i);
        if (playID == handle->_playID) {
            stopHandle(handle);
        }
    }
}

/* Stops a group of handles: 1 the BGM, 2 the ambience, 3 and 4 the effects, 5 (and any other) all. */
void beCri::stopGroup(int group) {
    int i;
    int j;

    switch (group) {
    case 1:
        stopHandle(_hdBGM);
        break;
    case 2:
        stopHandle(_hdENV);
        break;
    case 3:
    case 4:
        for (i = 0; i < _hdSEs->_count; i++) {
            stopHandle(_hdSEs->get(i));
        }
        break;
    case 5:
    default:
        stopHandle(_hdBGM);
        stopHandle(_hdENV);
        for (j = 0; j < _hdSEs->_count; j++) {
            stopHandle(_hdSEs->get(j));
        }
        break;
    }
}

/* Unpauses the BGM or ambience handle named `name`, else every effect handle of that name. */
void beCri::unpauseByName(const char *name) {
    int i;
    beCriHandle *handle;

    if (strcmp(_hdBGM->getName(), name) == 0) {
        beCriAudio_Pause(_hdBGM->_audio, 0);
    } else {
        if (strcmp(_hdENV->getName(), name) == 0) {
            beCriAudio_Pause(_hdENV->_audio, 0);
        } else {
            for (i = 0; i < _hdSEs->_count; i++) {
                handle = _hdSEs->get(i);
                if (handle->getName() != 0 && strlen(handle->getName()) != 0
                    && strcmp(handle->getName(), name) == 0) {
                    beCriAudio_Pause(handle->_audio, 0);
                }
            }
        }
    }
}

/* Arms a fade on the BGM or ambience handle named `name`, else on every effect handle of that name. */
void beCri::fadeByName(char *name, float from, float to, float frames) {
    int i;
    beCriHandle *handle;
    if (_hdBGM->getName() != 0 && strcmp(_hdBGM->getName(), name) == 0) {
        beCriVolume_StartFade((::beCriVolume *)_hdBGM->_volume.p, _baseVolume, from, to, frames);
    } else if (_hdENV->getName() != 0 && strcmp(_hdENV->getName(), name) == 0) {
        beCriVolume_StartFade((::beCriVolume *)_hdENV->_volume.p, _baseVolume, from, to, frames);
    } else {
        for (i = 0; i < _hdSEs->_count; i++) {
            handle = _hdSEs->get(i);
            if (handle->getName() != 0 && strlen(handle->getName()) != 0
                && strcmp(name, handle->getName()) == 0) {
                beCriVolume_StartFade((::beCriVolume *)handle->_volume.p, _baseVolume, from, to, frames);
            }
        }
    }
}

/* Arms a fade on the handle playing `playID`. */
void beCri::fadeByID(long long playID, float from, float to, float frames) {
    beCriHandle *handle;
    int i;
    handle = _hdBGM;
    if (playID == handle->_playID) {
        beCriVolume_StartFade((::beCriVolume *)handle->_volume.p, _baseVolume, from, to, frames);
        return;
    }
    handle = _hdENV;
    if (playID == handle->_playID) {
        beCriVolume_StartFade((::beCriVolume *)handle->_volume.p, _baseVolume, from, to, frames);
        return;
    }
    for (i = 0; i < _hdSEs->_count; i++) {
        handle = _hdSEs->get(i);
        if (playID == handle->_playID) {
            beCriVolume_StartFade((::beCriVolume *)handle->_volume.p, _baseVolume, from, to, frames);
        }
    }
}

/* beNDMWAfsSetup's partitions: their count and the inside-file list, then each partition's archive. */
void beCri::setupPartitions(int count, int insideFiles) {
    Gap::igAdx::setPartitionCount(count);
    Gap::igAdx::setInsideFiles((Gap::igAdxAfsFileList *)insideFiles);
}

void beCri::loadPartition(int partition, const char *path, int fileCount) {
    if ((partition < 0) || (partition >= g_adxPartitionCount)) {
        return;
    }
    Gap::igAdx::loadPartition(partition, path, 0, fileCount);
}

void beCri::releasePartitions()
{
    Gap::igAdx::addPartitionName(-1, 0);
}
/* Appends an effect handle whose voice has `channels` (-1: a sound-bank voice). */
static inline void appendVoice(beCri *cri, int channels) {
    igSmartPointer<beCriHandle> handle(beCriHandle::_instantiateFromPool(poolFor(cri, kIGMemoryPoolHandleUser0)));
    beCriAudio_Setup(handle->_audio, channels);
    handle->setName(0);
    cri->_hdSEs->append(handle);
}

/* The effect handles: 4 single-channel ADX voices, then 48 sound-bank voices. */
void beCri::createEffectVoices() {
    int i;
    if (_hdSEs->_count > 0) releaseEffectVoices();
    for (i = 0; i < 4; i++) {
        appendVoice(this, 1);
    }
    for (i = 0; i < 48; i++) {
        appendVoice(this, -1);
    }
}

/* Stops the effect handles, releases their voices and empties the list. */
void beCri::releaseEffectVoices() {
    stopGroup(3);
    while (_hdSEs->_count > 0) {
        beCriAudio_Release(_hdSEs->get(0)->_audio);
        _hdSEs->remove(0);
    }
}

/* ONFREEZE and OFFREEZE: playing type 4 effect voices go silent (0) or back to full level (1). */
void beCri::setFreezeAudible(int audible) {
    int i;
    for (i = 0; i < _hdSEs->_count; i++) {
        beCriHandle *handle = _hdSEs->get(i);
        if (handle->_playID != 0 && handle->_type == 4) {
            beCriAudio *audio = handle->_audio;
            if (beCriAudio_GetStatus(audio) == 1) {
                if (audible != 0) {
                    beCriAudio_SetVolume(audio, audio->_audioType == 3 ? 127 : 0);
                } else {
                    beCriAudio_SetVolume(audio, audio->_audioType == 3 ? 0 : -999);
                }
            }
        }
    }
}

/* Starts the transfer of a sound bank to its port: frees what the port held, records the bank's
 * sizes and sends the data. 0 when the module refuses. */
int beCri::transferSfp(beCriSfpData *bank) {
    int port;
    if (bank->_isTransfer != 0) {
        return 1;
    }
    port = bank->_portNo;
    if (g_sfpPortSizes.tblSize[port] != 0 || g_sfpPortSizes.pcmSize[port] != 0) {
        SNDF_FreePort(port);
    }
    g_sfpPortSizes.tblSize[port] = bank->_tblSize;
    g_sfpPortSizes.pcmSize[port] = bank->_pcmSize;
    if (SNDF_SetPortSizes(&g_sfpPortSizes) < 0) {
        return 0;
    }
    if (SNDF_StartTransfer((unsigned int)port, (SndfBank *)bank->_dataBuffer) < 0) {
        return 0;
    }
    g_sfpTransferState[port] = 1;
    return 1;
}

/* MAKEBINLIST: gives each sound bank not yet transferred its port and starts the first transfer; the
 * rest wait (state 1) for beCri_IsTransferDone to chain them, a transferred bank is state 2. */
bool beCri::startSfpTransfers() {
    bool ok = true;
    igObjectList *banks = _lsBinObjs;
    if (_dataType == 1) {
        bool first = true;
        int i;
        for (i = 0; i < banks->_count; i++) {
            beCriSfpData *bank = (beCriSfpData *)banks->get(i);
            if (bank->_isTransfer == 0) {
                bank->_portNo = i;
                if (first) {
                    if (transferSfp(bank) == 0) ok = false;
                    first = false;
                } else {
                    g_sfpTransferState[i] = 1;
                }
            } else {
                g_sfpTransferState[i] = 2;
            }
        }
    }
    return ok;
}

/* FREESFPDATA: frees the ports of the transferred sound banks, the first bank's only when
 * `includeFirst`, and empties the bank list. */
int beCri::freeSfpData(int includeFirst) {
    int i;
    int lowest = -(includeFirst & 0xFF);
    for (i = _lsBinObjs->_count - 1; i > lowest; i--) {
        igMetaObject *acx = beCriAcxData::getClassMeta();
        beCriSfpData *bank = (beCriSfpData *)_lsBinObjs->get(i);
        if (acx != bank->getMeta()) {
            igMetaObject *sfp = beCriSfpData::getClassMeta();
            if (sfp == bank->getMeta() && bank->_isTransfer != 0) {
                int port = bank->_portNo;
                if (g_sfpPortSizes.tblSize[port] != 0 || g_sfpPortSizes.pcmSize[port] != 0) {
                    SNDF_FreePort(port);
                    g_sfpPortSizes.tblSize[port] = 0;
                    g_sfpPortSizes.pcmSize[port] = 0;
                    g_sfpTransferState[port] = 0;
                }
            }
        }
    }
    _lsBinObjs->removeAll();
    _lsBinObjs->setCapacity(0);
    return 1;
}

/* ISDONETRANS: polls the ports whose transfer runs; a finished bank frees its data and starts the
 * next bank's transfer. false while any transfer runs or failed. */
bool beCri::isTransferDone() {
    bool ok = true;
    for (int i = 0; i < _lsBinObjs->_count; i++) {
        if (g_sfpTransferState[i] != 0 && g_sfpTransferState[i] != 2) {
            g_sfpTransferState[i] = SNDF_GetTransferStatus(i);
            switch (g_sfpTransferState[i]) {
            case 1:
                return false;
            case 2: {
                beCriSfpData *bank = (beCriSfpData *)_lsBinObjs->get(i);
                Memory_FreeBuffer((void *)bank->_dataBuffer);
                bank->_dataBuffer = 0;
                bank->_isTransfer = 1;
                if (i < _lsBinObjs->_count - 1) {
                    beCriSfpData *next = (beCriSfpData *)_lsBinObjs->getArray()[i + 1];
                    if (next->_isTransfer == 0) {
                        transferSfp(next);
                    }
                }
                break;
            }
            case 3:
                ok = false;
                break;
            default:
                ok = false;
                break;
            }
        }
    }
    return ok;
}

/* FXCTL: when `name` (NONE when null) names the first beCriFxInfo, its reverb level goes to the sound
 * IOP module, else the full level 127. */
void beCri::setFx(const char *name) {
    igInfoList *infos = _infoList;
    beCriFxInfo *info;
    if (infos->_count > 0) {
        info = (beCriFxInfo *)infos->get(0);
        if (name == 0) {
            name = "NONE";
        }
        if (strcmp(name, info->getName()) == 0) {
            SNDF_SetMasterParam(0xA4000000, info->_reverb);
            return;
        }
        SNDF_SetMasterParam(0xA4000000, 0x7F);
        return;
    }
    SNDF_SetMasterParam(0xA4000000, 0x7F);
}

/* ISREADY: 1 unless the handle named `name` plays an ADX voice not yet in state 3 (playing); ALL tests
 * every playing ADX file voice. */
unsigned char beCri::isReady(const char *name) {
    unsigned char allReady;
    int i;
    unsigned char ready;
    int j;
    beCriHandle *handle;
    beCriHandle *each;
    if (strcmp(name, "ALL") == 0) {
        allReady = 1;
        _hdSEs->append(_hdBGM);
        _hdSEs->append(_hdENV);
        for (i = 0; i < _hdSEs->_count; i++) {
            each = _hdSEs->get(i);
            if (each->_playID != 0 && each->_audio->_audioType == 1 && ((Gap::igAdxAudio *)(each->_audio->_adxt))->getStatus() != 3) {
                allReady = 0;
                break;
            }
        }
        _hdSEs->removeByValue(_hdBGM, 0);
        _hdSEs->removeByValue(_hdENV, 0);
        return allReady;
    }
    ready = 1;
    if (_hdBGM->getName() != 0 && strcmp(_hdBGM->getName(), name) == 0) {
        if (((Gap::igAdxAudio *)(_hdBGM->_audio->_adxt))->getStatus() != 3) ready = 0;
    } else if (_hdENV->getName() != 0 && strcmp(_hdENV->getName(), name) == 0) {
        if (((Gap::igAdxAudio *)(_hdENV->_audio->_adxt))->getStatus() != 3) ready = 0;
    } else {
        for (j = 0; j < _hdSEs->_count; j++) {
            handle = _hdSEs->get(j);
            if (handle->getName() != 0 && strlen(handle->getName()) != 0
                && strcmp(name, handle->getName()) == 0 && handle->_playID != 0
                && ((Gap::igAdxAudio *)(handle->_audio->_adxt))->getStatus() != 3) {
                ready = 0;
                break;
            }
        }
    }
    return ready;
}

/* SNDFVOLUME: the sound-bank master level, set once (1..127, else 127). */
void beCri::setSndfVolume(int volume) {
    if (_sndfVolume == 0) {
        if (volume <= 0 || volume > 127) volume = 127;
        _sndfVolume = volume;
        SNDF_SendControl(0, 0xA0010000, volume);
    }
}
}
}

static inline int AsMemoryRefField(int field) {
    if (field != 0 && ((Gap::Core::igObject *)field)->isOfType(Gap::Core::igMemoryRefMetaField::getClassMeta()) != 0) {
        return field;
    }
    return 0;
}

/* beCriSfpData's registration callback: a sound bank's _dataBuffer is allocated with the 32-byte
 * "sndfBuffer" alignment. */
void beCriSfpData_SetupBufferAlignment(void) {
    int field;

    g_globalContext->addAlignmentPair("sndfBuffer", 0x20);
    field = (int)igMetaObject_FindFieldByName(Gap::Bec::beCriSfpData::getClassMeta(), "_dataBuffer");
    field = AsMemoryRefField(field);
    ((Gap::Core::igMemoryRefMetaField *)field)->setAlignmentType("sndfBuffer");
}

extern "C" igMetaObject *beCri_GetMeta(void) {
    return Gap::Bec::beCri::getClassMeta();
}
