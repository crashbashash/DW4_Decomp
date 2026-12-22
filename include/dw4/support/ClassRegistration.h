#ifndef DW4_SUPPORT_CLASSREGISTRATION_H
#define DW4_SUPPORT_CLASSREGISTRATION_H

/* What registers the classes of a whole library (alchemy-kit_202309 declares one a library, igCore.h's
 * libIGCore_arkRegister). */
namespace Gap {
void libAdxMovie_arkRegister();
void libBec_arkRegister();
void libIGCollision_arkRegister();
void libIGSceneSearch_arkRegister();
void libNdmw_arkRegister();
}
extern "C" void LuaAPI_RegisterClasses(void);

#endif
