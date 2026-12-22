#ifndef DW4_BENDMWLOADCTRL2_H
#define DW4_BENDMWLOADCTRL2_H

#include "dw4/support/gap_classes.h"

/* One row of the player-model table: the model name and the open and face sequences its face
 * window plays. */
struct PlayerModelRow {
    const char *model;
    const char *openSequence;
    const char *faceSequence;
};

extern "C" {
extern PlayerModelRow g_playerModelRow[17];
}

#endif
