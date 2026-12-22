namespace Gap {
namespace Attrs {

/* The file name at the end of a path, after its last separator. */
static char *getFileName(char *path) {
    if (path == 0) {
        return 0;
    }
    char *name = path + strlen(path);
    for (; path < name; name--) {
        char character = name[-1];
        if (character == '\\' || character == '/') {
            break;
        }
    }
    return name;
}

/* The room for an image's name in a key. */
enum { kMaxKeyName = 8192 };

/* A text that is the same for two textures with the same image name and settings; isKeyForAttr reads it. The name is always
 * taken without its path, whatever stripPath says. The caller frees the text. */
char *igTextureAttr::generateKey(bool stripPath, igMemoryPool *mp)
{
    /* 12 more is too little for the longest name: the eight settings take at least 16 characters */
    char text[kMaxKeyName + 12];

    if (mp == 0) {
        mp = igGetMemoryPool(kIGMemoryPoolHandleDefault);
    }
    igSmartPointer<igImage> image(getImage(0));
    const char *name = "NO_IMAGE";
    if (image != 0) {
        if (image->getName() != 0) {
            name = getFileName((char *)image->getName());
        }
    }
    sprintf(text, "%s %d %d %d %d %d %d %d %d", name, _bColor, getMagnificationFilter(), getMinificationFilter(), getWrapS(), getWrapT(), _mipmapMode, _source, _paging);
    char *key = (char *)mp->malloc(strlen(text) + 1);
    strcpy(key, text);
    return key;
}

bool igTextureAttr::isKeyForAttr(char *key)
{
    char name[kMaxKeyName];

    int bColor;
    int magFilter;
    int minFilter;
    int wrapS;
    int wrapT;
    int mipmapMode;
    int source;
    int paging;
    if (sscanf(key, "%s %d %d %d %d %d %d %d %d", name, &bColor, &magFilter, &minFilter, &wrapS, &wrapT, &mipmapMode, &source, &paging) != 9) {
        return false;
    }
    const char *fileName = "NO_IMAGE";
    const char *imageName = "NO_IMAGE";
    if (getImage(0) != 0) {
        if (getImage(0)->getName() != 0) {
            fileName = getFileName((char *)getImage(0)->getName());
        }
        imageName = fileName;
    }
    if (strcmp(name, imageName) == 0 && bColor == _bColor && magFilter == _magFilter && minFilter == _minFilter && wrapS == _wrapS && wrapT == _wrapT
        && mipmapMode == _mipmapMode && source == _source && paging == _paging) {
        return true;
    }
    return false;
}

void igTextureAttr::synchronizeDefault(igVisualContext *vc)
{
}

void igTextureAttr::postFileRead()
{
    if (_imageCount == 0) {
        _imageCount = 1;
    }
    igVisualAttribute::postFileRead();
}

void igTextureAttr::apply(igVisualContext *vc)
{
    if (_texId < 0) {
        igImage *image;
        switch (_source) {
        case IG_GFX_TEXTURE_SOURCE_IMAGE:
        case IG_GFX_TEXTURE_SOURCE_IMAGE_REF:
        default: {
            image = _image;
            if (image == 0) {
                return;
            }
            _texId = APPLY_TO_VC(vc, createTexture(image->_px, image->_py, image->_pfmt, IG_GFX_TEXTURE_SOURCE_IMAGE, _mipmapMode, _imageCount));
            for (int level = 0; level < _imageCount; level++) {
                igImage *levelImage;
                if (level == 0) {
                    levelImage = _image;
                } else {
                    levelImage = _imageMipMaps->getArray()[level - 1];
                }
                APPLY_TO_VC(vc, setTextureSource(_texId, levelImage, level));
            }
            break;
        }
        case IG_GFX_TEXTURE_SOURCE_VIDEO:
            image = _image;
            if (image == 0) {
                return;
            }
            _texId = APPLY_TO_VC(vc, createTexture(image->_px, image->_py, image->_pfmt, IG_GFX_TEXTURE_SOURCE_VIDEO, 0, 1));
            break;
        case IG_GFX_TEXTURE_SOURCE_BUFFER:
        case IG_GFX_TEXTURE_SOURCE_BUFFER_REF:
            image = _image;
            if (image == 0) {
                return;
            }
            _texId = APPLY_TO_VC(vc, createTexture(image->_px, image->_py, image->_pfmt, IG_GFX_TEXTURE_SOURCE_BUFFER, 0, 1));
            break;
        }
        _vc = vc;
    }
    if (_source == IG_GFX_TEXTURE_SOURCE_VIDEO) {
        APPLY_TO_VC(vc, setTextureSource(_texId, _videoBuffer));
    }
    APPLY_TO_VC(vc, setTextureAddressingMode(_texId, getWrapS(), getWrapT()));
    APPLY_TO_VC(vc, setTextureMinificationFilter(_texId, getMinificationFilter()));
    APPLY_TO_VC(vc, setTextureMagnificationFilter(_texId, getMagnificationFilter()));
}

void igTextureAttr::setImage(igImage *img, int level)
{
    if (level == 0) {
        _image = img;
        return;
    }
    if (_imageMipMaps->getCount() == 0) {
        _imageMipMaps->setCount(_imageCount - 1);
    }
    /* matching construct: _imageMipMaps->set(level - 1, img), written out, as retail keeps level * 4 for both the read
     * of the old image and the store; with the list's set() 57 of 75 words differ */
    igImageMipMapList *list = _imageMipMaps.p;
    igObject::ref(img);
    int offset = level * 4;
    igObject::release(*(igObject **)((char *)list->_data + offset - 4));
    int count = list->_count;
    int index = level - 1;
    if (count != 0 && index >= 0 && index < count) {
        *(igImage **)(offset + (int)list->_data - 4) = img;
    }
}

igImage *igTextureAttr::getImage(int level) const
{
    if (level == 0) {
        return _image;
    }
    /* matching construct: _imageMipMaps->get(level - 1), read through the list's data word; get() is one instruction
     * longer, getArray()[level - 1] has the list and index registers exchanged */
    return ((igImage **)_imageMipMaps->_data)[level - 1];
}

void igTextureAttr::releaseDefaults()
{
    reset();
    igVisualAttribute::releaseDefaults();
}

void igTextureAttr::reset()
{
    if (_texId != -1 && _vc != 0)
        _vc->deleteTexture(_texId);
    _texId = -1;
    _vc = 0;
}
}
}
