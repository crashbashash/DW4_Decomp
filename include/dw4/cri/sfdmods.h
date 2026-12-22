/* The entry tables of the SFD stream modules besides ADX audio (sfd.h): supply, system, video, video
 * output, audio output and user output. */
#ifndef DW4_CRI_SFDMODS_H
#define DW4_CRI_SFDMODS_H

#include "dw4/cri/sfd.h"

extern const SfdTrnFn sfsup_handler[];
extern const SfdTrnFn sfmps_handler[];
extern const SfdTrnFn sfmpv_handler[];
extern const SfdTrnFn sfvom_handler[];
extern const SfdTrnFn sfaoap_handler[];
extern const SfdTrnFn sfuo_handler[];

#endif
