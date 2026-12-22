#ifndef DW4_MOVIE_IGCRIMOVIEDATA_H
#define DW4_MOVIE_IGCRIMOVIEDATA_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

struct AdxtObj;
struct MwsfdPly;

namespace Gap {
/* The player and the buffers of one Sofdec movie. 28 bytes. */
class igCriMovieData : public igObject {
public:
    typedef bool (*igMacroFunction)(igMovieInfo *mi, const unsigned int *image);
    struct MwsfdPly *_mwply;                       /* +8 */
    void *_cprmbuf;                                /* +12 */
    struct AdxtObj *_adxt;                         /* +16 */
    void *_adxwork;                                /* +20 */
    igMacroFunction _macroFunction;                /* +24 */
    IG_OBJECT_DEFINE(igCriMovieData)
private:
    static igMetaField *k_mwply;
public:
    static igMetaField *k_cprmbuf;
    static igMetaField *k_adxt;
    static igMetaField *k_adxwork;
    static igMetaField *k_macroFunction;
    virtual void userResetFields(bool resetPersistent);
};
}

#endif
