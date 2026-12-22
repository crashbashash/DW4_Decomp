#ifndef DW4_IGINSIGHTCORE_H
#define DW4_IGINSIGHTCORE_H

struct igInsightCore;
struct igMetaObject;
struct igObject;

#ifdef __cplusplus
extern "C" {
#endif


/* The core's manager whose meta object is `kind`, or null. */
void igInsightCore_AddToScheduler(struct igInsightCore *core, struct igObject *object);
void igInsightCore_RemoveFromScheduler(struct igInsightCore *core, struct igObject *object);
/* Makes `second` draw after `first`. */

#ifdef __cplusplus
}
#endif

#endif
