#ifndef DW4_IGSTRINGOBJ_H
#define DW4_IGSTRINGOBJ_H

struct igStringObj;
struct igMetaObject;

#ifdef __cplusplus
/* The kit's smart pointer to a string object (alchemy-kit_202309 igCore/igRegistry.h, igStringObj.h). */
template <class T> struct igSmartPointer;
namespace Gap { namespace Core { class igStringObj; } }
typedef igSmartPointer<Gap::Core::igStringObj> igStringObjRef;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* Nonzero when `text` ends in a dot and `extension`, compared without case; `extension` may include
 * the dot. */
/* Frees the text and leaves the string empty. */
/* Parse the text as an integer / a float into *value; nonzero on success. */
/* The text an empty igStringObj reads as (its buffer is null). */
/* Keeps the text from its last dot on, or empties it when a directory separator comes first. */

#ifdef __cplusplus
}
#endif

#endif
