#ifndef DW4_GFX_IGTRACKEDELEMENT_H
#define DW4_GFX_IGTRACKEDELEMENT_H

/* One entry of a shader constant's tracking list: which context state feeds it (a CONTEXT_TRACKABLE), and where. */
struct igTrackedElement {
    int which;
    int place;
    int arg0;
};

#endif
