#ifndef DW4_IGACTOR_H
#define DW4_IGACTOR_H

#include "dw4/support/gap_classes.h"

#ifdef __cplusplus
namespace Gap {
namespace Sg {
class igActor;
class igAnimationSystem;
}
/* The scene search library's: gives the actor another animation system. */
void setAnimationSystem(Sg::igActor *actor, Sg::igAnimationSystem *animationSystem);
}
#endif

#endif
