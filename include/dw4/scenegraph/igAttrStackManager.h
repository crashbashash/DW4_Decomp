#ifndef DW4_IGATTRSTACKMANAGER_H
#define DW4_IGATTRSTACKMANAGER_H

struct igAttrStack;
struct igAttrStackManager;

#ifdef __cplusplus
extern "C" {
#endif

void igAttrStackManager_MarkStackChanged(struct igAttrStackManager *manager, struct igAttrStack *stack, int index);

#ifdef __cplusplus
}
#endif

#endif
