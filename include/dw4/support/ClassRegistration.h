#ifndef DW4_CLASSREGISTRATION_H
#define DW4_CLASSREGISTRATION_H

/* The class-registration entry points: each X_EnsureRegistered registers class X's meta object once,
 * X_RunStaticInit builds a pool class's meta object, and <Library>_RegisterClasses registers a
 * library's classes. Grouped by the library that defines them. */
#ifdef __cplusplus
extern "C" {
#endif

/* Core */
void igDependencyMetaField_EnsureRegistered(void);
void igFloatListList_EnsureRegistered(void);
void igMemoryDescriptorMetaField_EnsureRegistered(void);
void igNamedObjectInfo_EnsureRegistered(void);
void igNamedObjectList_EnsureRegistered(void);
void igObjectStringMap_EnsureRegistered(void);
void igPointerListList_EnsureRegistered(void);

/* Maths */

/* Gfx */
void igParticleFormat_EnsureRegistered(void);
void igTrackedElementMetaField_EnsureRegistered(void);

/* Attrs */
void igParticleAttr_EnsureRegistered(void);

/* SceneGraph */

/* Libraries */
void AdxMovieLibrary_RegisterClasses(void);
void BecLibrary_RegisterClasses(void);
void CollisionLibrary_RegisterClasses(void);
void LuaAPI_RegisterClasses(void);
void NdmwLibrary_RegisterClasses(void);
void SceneSearchLibrary_RegisterClasses(void);

#ifdef __cplusplus
}
#endif

#endif
