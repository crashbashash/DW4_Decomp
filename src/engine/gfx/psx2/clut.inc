/* Forgets a colour table's igClut and its uploaded image state. */
void igPsx2ClutRecord::reset() {
    igObject::release(clut);
    clut = 0;
    image = 0;
    state = 0;
}

namespace Gap {
namespace Gfx {

void igPsx2VisualContext::initializeCluts() {
    int clutCount = 64;
    igGetRegistryValue(ArkCore->getRegistry(), 4, "IG_GFX_VC_CLUT_ARRAY_SIZE", clutCount, 64);
    igPsx2ClutPool *pool = new (this->getListMemoryPool()) igPsx2ClutPool(clutCount, "IG_GFX_VC_CLUT_ARRAY_SIZE");
    _pClutList = pool;
    _currentCLUT = -1;
}

void igPsx2VisualContext::uninitializeCluts(int keepPool) {
    int handle = _pClutList->capacity - 1;
    for (; handle > -1; handle--) {
        if (_pClutList->isIndexAllocated(handle)) {
            deleteClut(handle);
        }
    }
    if (keepPool == 0) {
        igPsx2ClutPool *pool = _pClutList;
        delete pool;
        _pClutList = 0;
    }
}

void igPsx2VisualContext::deleteClut(int handle) {
    igPsx2ClutPool *pool = _pClutList;
    if (pool->isIndexAllocated(handle)) {
        igPsx2ClutRecord *record = pool->elements + handle;
        if (record->image != 0) {
            freeClutImage(handle);
        }
        igObject::release(record->clut);
        record->clut = 0;
        if (record->palette != 0) {
            Gap::Core::igMemory::igFree((Gap::igMemoryRef)record->palette);
        }
        pool = _pClutList;
        pool->freeElement(handle);
    }
}

/* Makes a colour table of `entryCount` colours (at most 256) in `layout` and returns its handle, or -1. */
int igPsx2VisualContext::createClut(int entryCount, int layout) {
    if (entryCount > 256) {
        return -1;
    }
    igPsx2ClutPool *pool = _pClutList;
    int handle = pool->getFreeElement();
    igPsx2ClutRecord *record = _pClutList->elements + handle;
    record->reset();
    record->state = 0;
    record->layout = layout;
    record->entryCount = entryCount;
    record->palette = 0;
    return handle;
}

/* Copies colours into a GS palette: 16 colours as they are (layout 0), or 256 with bits 3 and 4 of the index
 * exchanged (layout 1). */
void igPsx2VisualContext::copyClutPalette(int layout, int *palette, int *colors) {
    int index;
    int entry;

    int *destination = palette;
    int *source = colors;
    switch (layout) {
    case 0:
        index = 0;
        do {
            index += 1;
            *destination = *source;
            source += 1;
            destination += 1;
        } while (index < 0x10);
        return;
    case 1:
        entry = 0;
        do {
            int swizzled = (entry & 0xE7) | (((entry >> 1) & 8) | ((entry & 8) * 2));
            entry += 1;
            *destination = *(source + swizzled);
            destination += 1;
        } while (entry < 0x100);
        return;
    }
}

/* Gives colour table `handle` the colours of `clut` and refreshes its GS palette. */
void igPsx2VisualContext::setClut(int handle, igClut *clut) {
    igPsx2ClutRecord *record = &_pClutList->elements[handle];
    igObject::ref(clut);
    igObject::release(record->clut);
    record->clut = clut;
    record->state = 0;
    int paletteSize = 256;
    if (_clutOptimization != 0 && record->entryCount < 17) {
        record->layout = 0;
        paletteSize = 16;
    }
    if (record->palette != 0 && record->image != 0) {
        p2WaitDmaSequence(2, p2GetTextureUploadSequence(p2GetImageTexture(record->image)));
    } else if (record->palette == 0) {
        record->palette = this->getImageMemoryPool()->mallocAligned(paletteSize * 4, 128);
    }
    if (record->palette != 0) {
        clut->_clutDirty = 1;
        copyClutPalette(record->layout, (int *)record->palette, (int *)clut->_pData);
    }
}

/* Uploads colour table `handle`'s palette to the GS when it changed, and makes sure its texture is resident. */
bool igPsx2VisualContext::uploadClut(int handle) {
    bool uploaded;
    igPsx2ClutRecord *record = &_pClutList->elements[handle];
    uploaded = true;
    if (record->image == 0 || record->clut->_clutDirty != 0) {
        if (record->image != 0) {
            P2Texture *texture = p2GetImageTexture(record->image);
            p2InvalidateTexture(texture);
            p2WaitDmaSequence(2, p2GetTextureUploadSequence(texture));
            igClut *clut = record->clut;
            clut->_clutDirty = 1;
            copyClutPalette(record->layout, (int *)record->palette, (int *)clut->_pData);
        } else {
            record->image = p2CreateImage(g_p2PaletteFormats[record->layout], 0, g_p2PaletteFormats[3], record->palette);
        }
        record->clut->_clutDirty = 0;
    }
    if (record->state != 5) {
        P2Texture *resident = p2GetImageTexture(record->image);
        uploaded = p2BindTexture(&resident, 0, 0) != 0;
    }
    record->state = 4;
    return uploaded;
}

/* Frees colour table `handle`'s GS image and palette texture. */
void igPsx2VisualContext::freeClutImage(int handle) {
    P2Texture *texture;
    igPsx2ClutPool *pool = _pClutList;
    if (pool->isIndexAllocated(handle)) {
        igPsx2ClutRecord *record = pool->elements + handle;
        if (record->image != 0) {
            texture = p2GetImageTexture(record->image);
            p2WaitDmaSequence(2, p2GetTextureUploadSequence(texture));
            p2FreeTexture(texture);
            p2FreeImage(record->image);
        }
        record->image = 0;
        _currentCLUT = -1;
    }
}
}
}
