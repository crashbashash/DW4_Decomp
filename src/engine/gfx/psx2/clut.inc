/* Forgets a colour table's igClut and its uploaded image state. */
void igPsx2ClutRecord::reset() {
    Gap::Core::igObject::release(clut);
    clut = 0;
    image = 0;
    state = 0;
}

namespace Gap {
namespace Gfx {

void igPsx2VisualContext::initializeCluts() {
    int clutCount;
    igPsx2ClutPool *pool;
    clutCount = 64;
    igGetRegistryValue_Int(g_objectSystem->configRegistry, 4, "IG_GFX_VC_CLUT_ARRAY_SIZE", &clutCount, 64, 0);
    pool = new ((igMemoryPoolView *)this->getListMemoryPool()) igPsx2ClutPool(clutCount, "IG_GFX_VC_CLUT_ARRAY_SIZE");
    _pClutList = (int)pool;
    _currentCLUT = -1;
}

void igPsx2VisualContext::uninitializeCluts(int keepPool) {
    int handle;
    igPsx2ClutPool *pool;
    handle = ((igPsx2ClutPool *)_pClutList)->capacity - 1;
    for (; handle > -1; handle--) {
        if (((igPsx2ClutPool *)_pClutList)->isIndexAllocated(handle)) {
            deleteClut(handle);
        }
    }
    if (keepPool == 0) {
        pool = (igPsx2ClutPool *)_pClutList;
        delete pool;
        _pClutList = 0;
    }
}

void igPsx2VisualContext::deleteClut(int handle) {
    igPsx2ClutPool *pool;
    igPsx2ClutRecord *record;
    pool = (igPsx2ClutPool *)_pClutList;
    if (pool->isIndexAllocated(handle)) {
        record = pool->elements + handle;
        if (record->image != 0) {
            freeClutImage(handle);
        }
        Gap::Core::igObject::release(record->clut);
        record->clut = 0;
        if (record->palette != 0) {
            Memory_FreeBuffer(record->palette);
        }
        pool = (igPsx2ClutPool *)_pClutList;
        pool->freeElement(handle);
    }
}

/* Makes a colour table of `entryCount` colours (at most 256) in `layout` and returns its handle, or -1. */
int igPsx2VisualContext::createClut(int entryCount, int layout) {
    igPsx2ClutPool *pool;
    igPsx2ClutRecord *record;
    int handle;
    if (entryCount > 256) {
        return -1;
    }
    pool = (igPsx2ClutPool *)_pClutList;
    handle = pool->getFreeElement();
    record = ((igPsx2ClutPool *)_pClutList)->elements + handle;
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
    int *destination;
    int *source;
    int swizzled;
    int index;
    int index2;

    destination = palette;
    source = colors;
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
        index2 = 0;
        do {
            swizzled = (index2 & 0xE7) | (((index2 >> 1) & 8) | ((index2 & 8) * 2));
            index2 += 1;
            *destination = *(source + swizzled);
            destination += 1;
        } while (index2 < 0x100);
        return;
    }
}

/* Gives colour table `handle` the colours of `clut` and refreshes its GS palette. */
void igPsx2VisualContext::setClut(int handle, igClut *clut) {
    igPsx2ClutRecord *record;
    int paletteSize;
    record = &((igPsx2ClutPool *)_pClutList)->elements[handle];
    Gap::Core::igObject::ref(clut);
    Gap::Core::igObject::release(record->clut);
    record->clut = clut;
    record->state = 0;
    paletteSize = 256;
    if (_clutOptimization != 0 && record->entryCount < 17) {
        record->layout = 0;
        paletteSize = 16;
    }
    if (record->palette != 0 && record->image != 0) {
        p2WaitDmaSequence(2, p2GetTextureUploadSequence(p2GetImageTexture((p2Image *)record->image)));
    } else if (record->palette == 0) {
        record->palette = ((igMemoryPoolView *)this->getImageMemoryPool())->mallocAligned(paletteSize * 4, 128);
    }
    if (record->palette != 0) {
        clut->_clutDirty = 1;
        copyClutPalette(record->layout, (int *)record->palette, (int *)clut->_pData);
    }
}

/* Uploads colour table `handle`'s palette to the GS when it changed, and makes sure its texture is resident. */
bool igPsx2VisualContext::uploadClut(int handle) {
    int resident;
    bool uploaded;
    int texture;
    int ignored;
    igPsx2ClutRecord *record;
    Gap::Gfx::igClut *clut;
    record = &((igPsx2ClutPool *)_pClutList)->elements[handle];
    uploaded = true;
    if (record->image == 0 || record->clut->_clutDirty != 0) {
        if (record->image != 0) {
            texture = (int)p2GetImageTexture((p2Image *)record->image);
            p2InvalidateTexture((P2Texture *)texture);
            p2WaitDmaSequence(2, p2GetTextureUploadSequence((P2Texture *)texture));
            clut = record->clut;
            clut->_clutDirty = 1;
            copyClutPalette(record->layout, (int *)record->palette, (int *)clut->_pData);
        } else {
            record->image = (int)p2CreateImage(g_p2PaletteFormats[record->layout], 0, g_p2PaletteLayouts[0], record->palette);
        }
        record->clut->_clutDirty = 0;
    }
    if (record->state != 5) {
        resident = (int)p2GetImageTexture((p2Image *)record->image);
        uploaded = p2BindTexture((P2Texture **)&resident, 0, 0) != 0;
    }
    record->state = 4;
    return uploaded;
}

/* Frees colour table `handle`'s GS image and palette texture. */
void igPsx2VisualContext::freeClutImage(int handle) {
    igPsx2ClutPool *pool;
    int texture;
    igPsx2ClutRecord *record;
    pool = (igPsx2ClutPool *)_pClutList;
    if (pool->isIndexAllocated(handle)) {
        record = pool->elements + handle;
        if (record->image != 0) {
            texture = (int)p2GetImageTexture((p2Image *)record->image);
            p2WaitDmaSequence(2, p2GetTextureUploadSequence((P2Texture *)texture));
            p2FreeTexture((P2Texture *)texture);
            p2FreeImage((p2Image *)record->image);
        }
        record->image = 0;
        _currentCLUT = -1;
    }
}
}
}
