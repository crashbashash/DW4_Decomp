#ifndef DW4_GFX_REMOVED_H
#define DW4_GFX_REMOVED_H

#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igTDataList.h"
#include "dw4/gfx/igParticleArray.h"
#include "dw4/maths/igMatrix44f.h"

/* Classes the original library has and the game does not use, so that the original's linker left them out: no byte of them is
 * in the game. They are known from the trace they leave: the compiler writes a string that several files share where the library
 * first needs it, and the original has three such strings in places where nothing that is left needs them.
 *
 * The game's Xbox version, whose linker removed other classes, registers all three with the base and the field given here. Two
 * stand there beside the same neighbours, and are in the engine's later kit as well (alchemy-kit_202309, igVisualContext.h and
 * igImageRefResolver.h). Each has here only what leaves the trace, and what that needs. More were left out than are written
 * down: those that leave no trace. */

/* Three enums' descriptions, which left their names. */
extern "C" igMetaEnum *IG_GFX_CAPABILITY_GetMetaEnum(void);
extern "C" igMetaEnum *TEXTURE_FUNCTION_GetMetaEnum(void);
extern "C" igMetaEnum *IG_GFX_INTERNAL_STRUCT_PSX2_GetMetaEnum(void);

namespace Gap {
namespace Utils {

/* The base of igImageRefResolver, in another library. */
class igObjectRefResolver : public igNamedObject {
public:
    igObjectStringMap *_loadedSymbols;             /* +12 */
    igSmartPointer<igObject> _resolvedObject;      /* +16 */
    IG_OBJECT_DEFINE(igObjectRefResolver)
};
}

namespace Gfx {

/* Trace: "_data", between the fields of igVisualContext and igVertexArray2Helper's name. */
class igMatrix44fPointerList : public Core::igTDataList<igMatrix44f *> {
public:
    IG_OBJECT_DEFINE(igMatrix44fPointerList)
private:
    static igMetaField *k_data;
};

/* Trace: "_particleArray", between the fields of igPointSpriteExt and the enums of igParticleArray. */
class igParticleArrayHelper : public igObject {
public:
    igSmartPointer<igParticleArray> _particleArray; /* +8 */
    IG_OBJECT_DEFINE(igParticleArrayHelper)
private:
    static igMetaField *k_particleArray;
};

/* Trace: "", what its file name is without one, between the names of igImageUtils and igMemoryImage. */
class igImageRefResolver : public Utils::igObjectRefResolver {
public:
    igStringRef _filename;                         /* +20 */
    IG_OBJECT_DEFINE(igImageRefResolver)
private:
    static igMetaField *k_filename;
};
}
}

#endif
