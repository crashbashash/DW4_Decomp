#ifndef DW4_IGACTOR_H
#define DW4_IGACTOR_H

struct igActor;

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
